"""Original Space Janitors procedural SFX; Python 3, standard library only.

Run:
    python3 Audio/Tools/generate_sfx.py --out /tmp/sj-sfx

Writes mono 48 kHz 16-bit PCM WAV files and a validation manifest.
The generator makes no network calls and uses no external assets.
"""
import argparse
import array
import hashlib
import json
import math
from pathlib import Path
import random
import sys
import wave

RATE = 48_000
TAU = 2 * math.pi
REFERENCE_PEAK = 0.73


def sine(phase):
    return math.sin(TAU * phase)


def smooth(x):
    x = min(1.0, max(0.0, x))
    return x * x * (3.0 - 2.0 * x)


def fade(t, duration, attack=0.012, release=0.045):
    return smooth(t / attack) * smooth((duration - t) / release)


def chirp(t, f0, f1, duration):
    return sine(f0 * t + (f1 - f0) * t * t / (2.0 * duration))


def burst(t, onset, duration, f0, f1, edge=0.009):
    age = t - onset
    if age < 0 or age > duration:
        return 0.0
    return fade(age, duration, edge, min(0.04, duration / 3)) * chirp(age, f0, f1, duration)


def motor(phase, t):
    # A rounded low mechanical hum with partials. Phase modulation is coherent.
    mod = 0.16 * sine(3 * t)
    return 0.63 * sine(phase) + 0.21 * sine(2 * phase + mod) + 0.10 * sine(3 * phase + 0.1)


def generate(name, duration, seed, synth, *, loop=False):
    rng = random.Random(seed)
    n = int(round(duration * RATE))
    raw = []
    low = 0.0
    for i in range(n):
        t = i / RATE
        noise = rng.uniform(-1, 1)
        low += 0.075 * (noise - low)
        x = synth(t, duration, noise, low)
        # Non-loop assets fade exactly to zero at their first and last sample.
        if not loop:
            x *= fade(t, (n - 1) / RATE, 0.008, 0.026)
        raw.append(x)
    if not all(math.isfinite(x) for x in raw):
        raise ValueError(name + ": non-finite sample")
    peak = max(abs(x) for x in raw)
    if peak < 1e-6:
        raise ValueError(name + ": silent asset")
    scale = REFERENCE_PEAK / peak
    samples = array.array("h", (int(round(x * 32767 * scale)) for x in raw))
    if sys.byteorder != "little":
        samples.byteswap()
    return samples.tobytes()


def vacuum_start(t, d, noise, low):
    speed_phase = 34 * t + (112 - 34) * t * t / (2 * d)
    return (motor(speed_phase, t) + 0.22 * (noise - low)) * (0.25 + 0.75 * smooth(t / 0.42))


def vacuum_loop(t, d, noise, low):
    # Every frequency is an integer count of cycles over the 2 s loop.
    # Deterministic high partials imitate moving air without discontinuous noise;
    # continuous periodic waveform and gradient at the seam.
    fan = sum(sine(f * t + (i * 0.173) % 1) for i, f in enumerate((227, 331, 419, 557, 713, 877, 1129))) / 7
    return motor(112 * t, t) + 0.18 * fan * (0.75 + 0.25 * sine(4 * t))


def vacuum_stop(t, d, noise, low):
    phase = 112 * t + (24 - 112) * t * t / (2 * d)
    tail = (1 - smooth(t / d)) ** 1.5
    return (motor(phase, t) + 0.22 * (noise - low)) * tail


def deposit(t, d, noise, low):
    body = 0.57 * chirp(t, 168, 56, d) * math.exp(-14 * t)
    steel = 0.22 * sine(620 * t) * math.exp(-22 * t)
    latch = burst(t, 0.10, 0.10, 480, 320)
    return body + steel + 0.32 * noise * math.exp(-31 * t) + 0.29 * latch


def sale(t, d, noise, low):
    # Short mechanical receipt: two frequency sweeps, not a musical melody.
    scan = 0.58 * burst(t, 0.018, 0.14, 510, 940)
    receipt = 0.35 * burst(t, 0.18, 0.15, 1030, 720)
    click = 0.22 * (noise - low) * math.exp(-45 * t)
    return scan + receipt + click


def launch(t, d, noise, low):
    shove = 0.68 * chirp(t, 165, 36, d) * math.exp(-8 * t)
    air = 0.42 * (noise - low) * math.exp(-10 * t)
    charge = 0.14 * chirp(t, 860, 260, d) * math.exp(-13 * t)
    return shove + air + charge


def impact(t, d, noise, low):
    thud = 0.68 * chirp(t, 133, 52, d) * math.exp(-17 * t)
    crack = 0.46 * (noise - low) * math.exp(-64 * t)
    ring = math.exp(-25 * t) * (0.17 * sine(735 * t) + 0.12 * sine(1141 * t))
    return thud + crack + ring


def drone_telegraph(t, d, noise, low):
    # Two pulsing warning sweeps occupy less than the 0.75 s windup.
    alarm1 = burst(t, 0.035, 0.24, 390, 735)
    alarm2 = burst(t, 0.355, 0.25, 470, 885)
    texture = 0.12 * sine(81 * t) * (0.5 + 0.5 * sine(8 * t))
    return 0.68 * (alarm1 + alarm2) + texture


def rescue(t, d, noise, low):
    contact = 0.2 * noise * math.exp(-30 * t)
    charge = 0.57 * burst(t, 0.035, 0.37, 230, 780)
    seal = 0.38 * burst(t, 0.42, 0.25, 710, 430)
    relay = 0.18 * chirp(t, 98, 60, d) * math.exp(-8 * t)
    return contact + charge + seal + relay


ASSETS = [
    ("SJ_Vacuum_Start", 0.52, vacuum_start, False),
    ("SJ_Vacuum_Loop", 2.0, vacuum_loop, True),
    ("SJ_Vacuum_Stop", 0.46, vacuum_stop, False),
    ("SJ_Cargo_Deposit", 0.24, deposit, False),
    ("SJ_Cargo_Sale", 0.38, sale, False),
    ("SJ_Scrap_Launch", 0.34, launch, False),
    ("SJ_Scrap_Impact", 0.24, impact, False),
    ("SJ_Drone_Telegraph", 0.65, drone_telegraph, False),
    ("SJ_Suit_Rescue", 0.72, rescue, False),
]


def write_wav(path, pcm):
    with wave.open(str(path), "wb") as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(RATE)
        out.writeframes(pcm)


def verify(path, duration, loop):
    with wave.open(str(path), "rb") as source:
        params = source.getparams()
        expected = (1, 2, RATE, int(round(duration * RATE)), "NONE")
        if (params.nchannels, params.sampwidth, params.framerate, params.nframes, params.comptype) != expected:
            raise ValueError(str(path) + ": bad WAV metadata")
        pcm = source.readframes(params.nframes)
    vals = array.array("h")
    vals.frombytes(pcm)
    if sys.byteorder != "little":
        vals.byteswap()
    peak = max(abs(x) for x in vals)
    if not 0 < peak <= int(0.75 * 32767):
        raise ValueError(str(path) + ": silence or excessive peak")
    seam = vals[0] - vals[-1]
    slope_change = abs((vals[1] - vals[0]) - seam)
    if loop:
        # The boundary occupies one ordinary sample step; no added click/pop.
        if abs(seam) > 1200 or slope_change > 180:
            raise ValueError(f"{path}: loop discontinuity {seam}, slope {slope_change}")
    elif vals[0] != 0 or vals[-1] != 0:
        raise ValueError(str(path) + ": nonzero endpoint")
    return {
        "file": path.name,
        "duration_seconds": params.nframes / RATE,
        "frames": params.nframes,
        "channels": params.nchannels,
        "sample_rate": params.framerate,
        "sample_width_bytes": params.sampwidth,
        "peak_dbfs": round(20 * math.log10(peak / 32767), 2),
        "loop": loop,
        "seam_delta_pcm": seam,
        "seam_slope_change_pcm": slope_change if loop else None,
        "sha256_pcm": hashlib.sha256(pcm).hexdigest(),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", required=True, type=Path)
    parser.add_argument("--force", action="store_true", help="overwrite existing generated files")
    args = parser.parse_args()
    args.out.mkdir(parents=True, exist_ok=True)
    paths = [args.out / (name + ".wav") for name, *_ in ASSETS]
    manifest = args.out / "manifest.json"
    if not args.force and any(path.exists() for path in [*paths, manifest]):
        parser.error("output already contains generated files; use another path or --force")
    report = []
    for index, ((name, duration, synth, loop), path) in enumerate(zip(ASSETS, paths)):
        pcm = generate(name, duration, 20261217 + index, synth, loop=loop)
        write_wav(path, pcm)
        result = verify(path, duration, loop)
        report.append(result)
        print(f"{name}: {result['duration_seconds']:.2f}s, {result['peak_dbfs']:.2f} dBFS"
              + (f", loop seam {result['seam_delta_pcm']} PCM units" if loop else ""))
    manifest.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(f"Verified {len(report)} original assets; manifest: {manifest}")


if __name__ == "__main__":
    main()
