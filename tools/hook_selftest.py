#!/usr/bin/env python3
"""Offline end-to-end test of the real h2hook.dll against the real bytes of the pristine exe (the game is NOT started).

fnlab_host.exe maps game/hitman2.exe at 0x400000; tests/hook_test.cpp (hooktest.dll) then loads h2hook.dll into that process and drives it:
  decomp  the [decomp] switch: single functions, address keys, groups, vetoes, All=1 (every function really hooked and unhooked again),
          typos, 12 flips under load while a thread calls a hooked function, and the FPU probe noticing 24/64-bit precision switches
  trace   the runtime tracer on all verified functions: which ones MinHook rejects, the "owned by the tracer" refusal in the switch,
          call counts and the x87 precision recorded per function (pc=)
  gsfail  a hooked reimplementation whose buffer a (mock) callee overruns: the process must die with 0xC0000409 AND h2re.log must name the function
          (diag.cpp's __security_check_cookie); not part of the default run's exit code logic except that it must behave as described

  pumpgun the pump-action shotgun mod (src/weapons/PumpShotgun.cpp) against fake objects; only runs when named

  python -I tools/hook_selftest.py [decomp] [trace] [pumpgun] [--no-build]       default: both phases
Scratch directories: build/hooktest/<phase>/ (h2re.log, h2re_decomp.txt, h2trace_summary.txt are left there for inspection).
"""
import os
import shutil
import subprocess
import sys
from pathlib import Path

# Needs a build configured with -DH2_BUILD_TESTS=ON and the unpacked exe at game/hitman2.exe.
ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / os.environ.get("H2_BUILD", "build")      # H2_BUILD=build_lab_gx: test a private build directory instead of the main one
BIN = BUILD / "bin" / "Release"
EXE = ROOT / "game" / "hitman2.exe"


def run(cmd, **kw):
    return subprocess.run(cmd, **kw)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    phases = args or ["decomp", "trace", "gsfail"]
    if "--no-build" not in sys.argv:
        r = run(["cmake", "--build", str(BUILD), "--config", "Release", "--target", "fnlab_host", "hooktest", "h2hook"],
                capture_output=True, text=True)
        if r.returncode:
            print(r.stdout[-3000:], r.stderr[-2000:])
            return 1
    worst = 0
    for phase in phases:
        work = BUILD / "hooktest" / phase
        shutil.rmtree(work, ignore_errors=True)
        work.mkdir(parents=True)
        if phase == "trace":
            r = run([sys.executable, "-I", str(ROOT / "tools" / "make_decomp_table.py"), "--trace-list", str(work / "h2trace.txt")],
                    capture_output=True, text=True)
            print(r.stdout.strip())
            if r.returncode:
                return 1
        env = dict(os.environ, HOOKTEST_DIR=str(work), HOOKTEST_PHASE=phase)
        print(f"=== {phase} ===", flush=True)
        try:
            r = run([str(BIN / "fnlab_host.exe"), str(EXE), "hooktest.dll"], cwd=BIN, env=env, capture_output=True, text=True, timeout=300)
        except subprocess.TimeoutExpired as ex:
            print((ex.stdout or b"").decode(errors="replace")[-3000:] if isinstance(ex.stdout, bytes) else ex.stdout)
            print(f"{phase}: TIMEOUT")
            worst = 1
            continue
        print(r.stdout.strip())
        if r.stderr.strip():
            print(r.stderr.strip())
        print(f"{phase}: exit code {r.returncode}")
        if phase == "gsfail":
            log = (work / "h2re.log").read_text(errors="replace") if (work / "h2re.log").exists() else ""
            died = (r.returncode & 0xFFFFFFFF) == 0xC0000409
            named = "STACK COOKIE CHECK FAILED" in log and "ZWaypointCover_vf129" in log
            print(f"  process died with 0xC0000409: {'yes' if died else 'NO'};  log names the function: {'yes' if named else 'NO'}")
            for line in log.splitlines():
                if "STACK COOKIE" in line:
                    print("  " + line)
            worst = max(worst, 0 if died and named else 1)
            continue
        worst = max(worst, r.returncode)
    print("HOOK SELFTEST:", "PASS" if worst == 0 else "FAIL")
    return worst


if __name__ == "__main__":
    sys.exit(main())
