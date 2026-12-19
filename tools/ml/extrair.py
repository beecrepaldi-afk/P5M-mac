# P5M: pull the real (new) pictures out of a 30 fps game recording.
# The PS5 streams 60 fps and repeats every other picture; a picture counts
# as new when its luma PSNR to the last kept one is under --dedup dB.
# Output: <out>.npy, uint8 luma, shape (N, H, W), and <out>-idx.npy with
# each picture's position in the stream.
import argparse, subprocess, numpy as np
ap = argparse.ArgumentParser()
ap.add_argument("input"); ap.add_argument("out")
ap.add_argument("--w", type=int, default=960); ap.add_argument("--h", type=int, default=540)
ap.add_argument("--dedup", type=float, default=34.0)
a = ap.parse_args()
cmd = ["ffmpeg", "-v", "error", "-i", a.input, "-vf", f"scale={a.w}:{a.h}:flags=area,format=gray", "-f", "rawvideo", "-"]
p = subprocess.Popen(cmd, stdout=subprocess.PIPE)
n = a.w * a.h; kept = []; idx = []; total = 0; last = None
while True:
    b = p.stdout.read(n)
    if len(b) < n: break
    total += 1
    y = np.frombuffer(b, np.uint8).reshape(a.h, a.w)
    if last is not None:
        mse = np.mean((y.astype(np.float32) - last.astype(np.float32)) ** 2)
        if mse == 0 or 10 * np.log10(255 * 255 / mse) >= a.dedup: continue
    kept.append(y); idx.append(total - 1); last = y
np.save(a.out, np.stack(kept)); np.save(a.out + "-idx", np.array(idx, np.int32))
print(f"{a.input}: {total} pictures, {len(kept)} new")
