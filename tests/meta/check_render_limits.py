"""FROZEN — DO NOT MODIFY. T-META-006 (amendment D-050; F-006 and A-008 of the reviews): mxg_render refuses event files whose
values would make it run for hours, allocate gigabytes or write a huge file. Each hostile file below must end with exit code
2 (documented in tools/render/main.cpp: 2 = invalid input) and must leave no output file behind. The limits are
kMaxSeconds = 600 and kMaxArgument = 1e6 in tools/render/main.cpp. A valid file is rendered in the same run, so the check
fails if mxg_render refuses everything (it can fail both ways).
Usage: python tests/meta/check_render_limits.py <path-to-mxg_render>"""
import pathlib, subprocess, sys, tempfile

exe = sys.argv[1]
bad = []
hostile = {
    "end time 1e12": "1e12 end\n",
    "argument 1e30": "0 on 1e30 1\n",
    "parameter 1e300": "0 param drive 1e300\n",
}
with tempfile.TemporaryDirectory() as d:
    d = pathlib.Path(d)
    for name, text in hostile.items():
        ev, out = d / "h.events", d / "h.wav"
        out.unlink(missing_ok=True)
        ev.write_text(text)
        r = subprocess.run([exe, str(ev), str(out)], capture_output=True, timeout=60)
        if r.returncode != 2:
            bad.append(f"{name}: exit {r.returncode}, expected 2")
        if out.exists():
            bad.append(f"{name}: an output file was written")
    ev, out = d / "ok.events", d / "ok.wav"
    ev.write_text("0 on 45 1\n0.5 off 45\n1 end\n")
    r = subprocess.run([exe, str(ev), str(out)], capture_output=True, timeout=60)
    if r.returncode != 0 or not out.is_file():
        bad.append(f"valid file: exit {r.returncode}, output present: {out.is_file()}")
print("\n".join(bad) or "mxg_render limits OK")
sys.exit(1 if bad else 0)
