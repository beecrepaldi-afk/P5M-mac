#!/usr/bin/env python3
"""Resume um log de sessão do P5M (linhas de 10 s): pacing, rede, bitrate, decode.

Uso: tools/bench/resumir_log.py log1.log [log2.log ...]
Descarta a primeira janela de cada log (início da sessão).
"""
import re
import sys
from statistics import mean, median


def nums(pattern, text, cast=float):
    return [cast(m) for m in re.findall(pattern, text)]


def resume(path):
    t = open(path, errors="replace").read()
    lines = t.splitlines()

    def per(tag):
        return [l for l in lines if tag in l][1:]

    pacing = "\n".join(per("[pacing] 10s"))
    pres = "\n".join(per("[presentation] 10s"))
    frames = "\n".join(per("[frames] 10s"))
    packets = "\n".join(per("[packets] 10s"))
    v20 = "\n".join(per("[takion-v20] 10s"))
    br = "\n".join(per("P5M: bitrate 10s"))
    dec = "\n".join(per("[decode] 10s"))
    out = {}

    def put(name, vals, fn=mean, fmt="%.1f"):
        if vals:
            out[name] = fmt % fn(vals)

    put("fps_app", nums(r"\[pacing\] 10s: \d+ frames \(([\d.]+) fps\)", pacing))
    put("fps_shown", nums(r"unique frames \d+ \(([\d.]+) fps\)", pres))
    put("frame_to_screen_ms", nums(r"frame->screen avg ([\d.]+)", pacing))
    put("frame_to_screen_max_ms", nums(r"frame->screen avg [\d.]+ max ([\d.]+)", pacing), max)
    put("submit_to_screen_ms", nums(r"submit->screen avg ([\d.]+)", pacing))
    put("gaps_gt25_per10s", nums(r"gaps >25ms (\d+)", pacing))
    put("gaps_gt50_per10s", nums(r">50ms (\d+)", pacing))
    put("held_per10s", nums(r"refresh slots held (\d+)", pacing))
    put("repeated_per10s", nums(r"repeated (\d+) dropped", pacing))
    put("dropped_per10s", nums(r"repeated \d+ dropped (\d+)", pacing))
    put("not_shown_per10s", nums(r"not shown (\d+)", pacing))
    b = re.findall(r"gap buckets <0.75T/1T/2T/3T/4T\+ \[(\d+) (\d+) (\d+) (\d+) (\d+)\]", pres)
    if b:
        tot = [sum(int(x[i]) for x in b) for i in range(5)]
        out["shown_interval_buckets_<.75T/1T/2T/3T/4T+"] = tot
    put("gpu_ms", nums(r"gpu avg ([\d.]+) max", pacing))
    put("decode_ms", nums(r"avg ([\d.]+) ms, max", dec), fmt="%.2f")
    put("net_frame_span_ms", nums(r"span avg ([\d.]+)", packets), fmt="%.2f")
    put("net_between_frames_max_ms", nums(r"between frames avg [\d.]+ max ([\d.]+)", packets), max)
    put("one_way_delay_var_us", nums(r"one-way delay variation avg (\d+)", v20))
    put("one_way_delay_var_max_us", nums(r"one-way delay variation avg \d+ us, max (\d+)", v20), max)
    put("fec_used_per10s", nums(r"FEC used (\d+)", frames))
    put("fec_failed_per10s", nums(r"failed (\d+)", frames))
    put("bitrate_asked_kbps", nums(r"asked (\d+) kbps", br), fmt="%.0f")
    put("console_target_mbps", [x / 1e6 for x in nums(r"\(last (\d+),", br)])
    put("received_mbps_avg", nums(r"received ([\d.]+) Mbps avg", br))
    put("received_mbps_max", nums(r"Mbps avg, ([\d.]+) max", br), max)
    put("rtt_max_ms", nums(r"rtt max ([\d.]+)", br), max)
    return out


for p in sys.argv[1:]:
    print(p.split("/")[-1], resume(p))
