"""FROZEN — DO NOT MODIFY. T-META-005 (D-019, D-031): mxg_render renders every demo event file under demos/
deterministically (two runs give identical bytes), each WAV is 48 kHz mono 32-bit float, non-silent, finite, and
its peak is at most 1.0. Usage: python tests/meta/check_render.py <path-to-mxg_render>"""
import hashlib, pathlib, struct, subprocess, sys, tempfile
root = pathlib.Path(__file__).resolve().parents[2]
exe = sys.argv[1]
demos = sorted((root / "demos").glob("*.events"))
bad = []
if len(demos) < 12:
    bad.append(f"expected at least 12 demo event files, found {len(demos)}")
def read_wav(p):
    b = p.read_bytes()
    if b[:4] != b"RIFF" or b[8:12] != b"WAVE":
        raise ValueError("not RIFF/WAVE")
    i, fmt, data = 12, None, None
    while i + 8 <= len(b):
        cid, sz = b[i:i + 4], struct.unpack("<I", b[i + 4:i + 8])[0]
        if cid == b"fmt ":
            fmt = struct.unpack("<HHIIHH", b[i + 8:i + 24])
        elif cid == b"data":
            data = b[i + 8:i + 8 + sz]
        i += 8 + sz + (sz & 1)
    return fmt, data
with tempfile.TemporaryDirectory() as d:
    for ev in demos:
        outs = []
        for k in (0, 1):
            o = pathlib.Path(d) / f"{ev.stem}-{k}.wav"
            r = subprocess.run([exe, str(ev), str(o)])
            if r.returncode != 0 or not o.is_file():
                bad.append(f"{ev.name}: render failed (exit {r.returncode})"); break
            outs.append(o)
        if len(outs) != 2:
            continue
        if hashlib.sha256(outs[0].read_bytes()).digest() != hashlib.sha256(outs[1].read_bytes()).digest():
            bad.append(f"{ev.name}: two renders differ")
        fmt, data = read_wav(outs[0])
        if fmt is None or data is None or fmt[0] != 3 or fmt[1] != 1 or fmt[2] != 48000 or fmt[5] != 32:
            bad.append(f"{ev.name}: not 48 kHz mono float32 ({fmt})"); continue
        xs = struct.unpack(f"<{len(data) // 4}f", data)
        if not xs or any(x != x or abs(x) == float("inf") for x in xs):
            bad.append(f"{ev.name}: empty or non-finite")
        elif max(abs(x) for x in xs) > 1.0:
            bad.append(f"{ev.name}: peak {max(abs(x) for x in xs)} > 1.0")
        elif max(abs(x) for x in xs) < 1e-3:
            bad.append(f"{ev.name}: silent")
print("\n".join(bad) or f"{len(demos)} demos render deterministically within [-1, 1]")
sys.exit(1 if bad else 0)
