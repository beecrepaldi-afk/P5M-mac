# P5M: first experiment for a learned frame predictor (motion smoothing for
# 30 fps games). From the two last real pictures (f0, f1) a small U-Net
# predicts a motion field; the predicted picture is f1 warped by it. That is
# exactly what the app's block matcher does today, so a gain here is a gain
# of the motion estimate. Luma only, 960x540, trained with MLX on the GPU.
#
#   python treinar.py --data bench-data/ml --test gta-fg2 --steps 3000
import argparse, glob, os, time, math
import numpy as np
import mlx.core as mx
import mlx.nn as nn
import mlx.optimizers as optim

ap = argparse.ArgumentParser()
ap.add_argument("--data", default="bench-data/ml")
ap.add_argument("--test", default="gta-fg2")
ap.add_argument("--steps", type=int, default=3000)
ap.add_argument("--batch", type=int, default=12)
ap.add_argument("--crop", type=int, default=256)
ap.add_argument("--width", type=int, default=24)
ap.add_argument("--lr", type=float, default=1e-3)
ap.add_argument("--out", default="bench-data/ml/modelo.npz")
ap.add_argument("--load", default="")
ap.add_argument("--all-pairs", action="store_true", help="score every consecutive real pair, as p5m-fgcheck --dedup does")
a = ap.parse_args()


def triplets(name):
    v = np.load(os.path.join(a.data, name + ".npy"), mmap_mode="r")
    i = np.load(os.path.join(a.data, name + "-idx.npy"))
    d = np.diff(i)
    ok = np.nonzero((d[:-1] == 2) & (d[1:] == 2))[0]
    return v, ok


names = sorted(os.path.basename(f)[:-4] for f in glob.glob(os.path.join(a.data, "*.npy")) if not f.endswith("-idx.npy"))
train = [triplets(n) for n in names if n != a.test]
test_v, test_ok = triplets(a.test)
print("train", sum(len(o) for _, o in train), "test", len(test_ok))


def warp(img, flow):
    # img (B,H,W,1), flow (B,H,W,2) in pixels: out(p) = img(p - flow(p)), bilinear.
    B, H, W, _ = img.shape
    gy, gx = mx.meshgrid(mx.arange(H, dtype=mx.float32), mx.arange(W, dtype=mx.float32), indexing="ij")
    x = mx.clip(gx[None] - flow[..., 0], 0, W - 1.001)
    y = mx.clip(gy[None] - flow[..., 1], 0, H - 1.001)
    x0 = mx.floor(x); y0 = mx.floor(y)
    wx = (x - x0)[..., None]; wy = (y - y0)[..., None]
    x0 = mx.stop_gradient(x0).astype(mx.int32); y0 = mx.stop_gradient(y0).astype(mx.int32)
    flat = img.reshape(B, H * W, 1)

    def g(yy, xx):
        idx = (yy * W + xx).reshape(B, H * W, 1)
        return mx.take_along_axis(flat, idx, axis=1).reshape(B, H, W, 1)

    a00 = g(y0, x0); a01 = g(y0, x0 + 1); a10 = g(y0 + 1, x0); a11 = g(y0 + 1, x0 + 1)
    return (a00 * (1 - wx) + a01 * wx) * (1 - wy) + (a10 * (1 - wx) + a11 * wx) * wy


def block(cin, cout, stride=1):
    return nn.Sequential(nn.Conv2d(cin, cout, 3, stride=stride, padding=1), nn.LeakyReLU(0.1),
                         nn.Conv2d(cout, cout, 3, padding=1), nn.LeakyReLU(0.1))


class Net(nn.Module):
    # Input at 1/2 res of the 960x540 picture; flow out at 1/2 res, upsampled.
    def __init__(self, w):
        super().__init__()
        self.e1 = block(2, w, 2)        # 1/4
        self.e2 = block(w, w * 2, 2)    # 1/8
        self.e3 = block(w * 2, w * 3, 2)  # 1/16
        self.e4 = block(w * 3, w * 4, 2)  # 1/32
        self.d3 = block(w * 4 + w * 3, w * 3)
        self.d2 = block(w * 3 + w * 2, w * 2)
        self.d1 = block(w * 2 + w, w)
        self.head = nn.Conv2d(w, 2, 3, padding=1)
        self.head.weight = mx.zeros_like(self.head.weight)
        self.head.bias = mx.zeros_like(self.head.bias)

    def __call__(self, f0, f1):
        x = mx.concatenate([f0, f1], axis=-1)
        x = nn.AvgPool2d(2)(x)  # 1/2
        e1 = self.e1(x); e2 = self.e2(e1); e3 = self.e3(e2); e4 = self.e4(e3)
        up = lambda t, ref: nn.Upsample(scale_factor=(ref.shape[1] / t.shape[1], ref.shape[2] / t.shape[2]), mode="linear")(t)
        d = self.d3(mx.concatenate([up(e4, e3), e3], -1))
        d = self.d2(mx.concatenate([up(d, e2), e2], -1))
        d = self.d1(mx.concatenate([up(d, e1), e1], -1))
        flow = self.head(d) * 32.0  # pixels at full 960x540 scale
        return up(flow, f1)


def batch(rng):
    c = a.crop
    f0s, f1s, f2s = [], [], []
    for _ in range(a.batch):
        v, ok = train[rng.integers(len(train))]
        k = ok[rng.integers(len(ok))]
        H, W = v.shape[1:]
        y = rng.integers(0, H - c + 1); x = rng.integers(0, W - c + 1)
        t = np.asarray(v[k:k + 3, y:y + c, x:x + c], np.float32) / 255.0
        if rng.random() < 0.5: t = t[:, :, ::-1]
        f0s.append(t[0]); f1s.append(t[1]); f2s.append(t[2])
    s = lambda l: mx.array(np.stack(l)[..., None])
    return s(f0s), s(f1s), s(f2s)


net = Net(a.width)
if a.load: net.load_weights(a.load)
mx.eval(net.parameters())
nparams = sum(p.size for _, p in nn.utils.tree_flatten(net.parameters()))
print(f"params {nparams} ({nparams * 2 / 1024:.0f} KB in fp16)")


def loss_fn(net, f0, f1, f2):
    pred = warp(f1, net(f0, f1))
    return mx.mean(mx.sqrt((pred - f2) ** 2 + 1e-6))


opt = optim.Adam(learning_rate=a.lr)
step = nn.value_and_grad(net, loss_fn)
rng = np.random.default_rng(1)
t0 = time.time()
for it in range(1, a.steps + 1):
    opt.learning_rate = a.lr * 0.5 * (1 + math.cos(math.pi * it / a.steps))
    f0, f1, f2 = batch(rng)
    l, g = step(net, f0, f1, f2)
    opt.update(net, g)
    mx.eval(net.parameters(), opt.state, l)
    if it % 250 == 0 or it <= 5 or it % 50 == 0:
        print(f"step {it} loss {l.item():.4f} {time.time() - t0:.0f}s", flush=True)

if a.steps: net.save_weights(a.out)


def psnr(p, t):
    m = float(mx.mean((p - t) ** 2).item())
    return 10 * math.log10(1 / max(m, 1e-12))


rep, pre = [], []
for k in (range(len(test_v) - 2) if a.all_pairs else test_ok[::4]):
    t = mx.array(np.asarray(test_v[k:k + 3], np.float32)[..., None] / 255.0)
    f0, f1, f2 = t[0:1], t[1:2], t[2:3]
    p = mx.clip(warp(f1, net(f0, f1)), 0, 1)
    rep.append(psnr(f1, f2)); pre.append(psnr(p, f2))
print(f"test {len(rep)} pictures: repeat {np.mean(rep):.2f} dB, predicted {np.mean(pre):.2f} dB, "
      f"gain {np.mean(pre) - np.mean(rep):+.2f} dB; worse than repeat in {np.mean(np.array(pre) < np.array(rep)) * 100:.0f}%")

f0 = mx.zeros((1, 540, 960, 1)); f1 = mx.zeros((1, 540, 960, 1))
for _ in range(3): mx.eval(net(f0, f1))
t1 = time.time()
for _ in range(20): mx.eval(warp(f1, net(f0, f1)))
print(f"inference 960x540: {(time.time() - t1) / 20 * 1000:.1f} ms per picture (MLX, unoptimized)")
