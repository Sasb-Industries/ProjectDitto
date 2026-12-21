#!/usr/bin/env python3
"""Run Project Ditto's in-game tests in a headless emulator.

    python3 tools/ditto/test/run.py              # every test in tools/ditto/test/tests
    python3 tools/ditto/test/run.py storm dig    # tests whose file name contains a word
    python3 tools/ditto/test/run.py -v           # print every log line, not only failures
    python3 tools/ditto/test/run.py --out DIR    # where screenshots go (default: build/ditto-test)

Needs pokeemerald_modern.gba built with DITTO_TEST_HOOKS (include/config.h) and an
mgba-headless binary with Lua scripting; see README.md beside this file. The path to
it comes from $DITTO_MGBA, else ../.ditto-tools/mgba/build/mgba-headless.
"""
import argparse, os, re, subprocess, sys, tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
ROM = REPO / "pokeemerald_modern.gba"
ELF = REPO / "pokeemerald_modern.elf"
NM = Path(os.environ.get("DEVKITARM", "/opt/devkitpro/devkitARM")) / "bin/arm-none-eabi-nm"
MGBA = Path(os.environ.get("DITTO_MGBA", REPO.parent / ".ditto-tools/mgba/build/mgba-headless"))
SYMBOLS = ["gDittoTest", "gSaveBlock1Ptr", "gSaveBlock2Ptr", "gMain", "gPlayerPartyCount", "gBackupMapLayout", "gPlayerAvatar"]
HEADERS = ["constants/flags.h", "constants/vars.h", "constants/items.h", "constants/moves.h",
           "constants/species.h", "constants/map_groups.h", "constants/maps.h", "constants/songs.h",
           "constants/opponents.h"]


def symbols():
    out = subprocess.run([NM, ELF], capture_output=True, text=True, check=True).stdout
    table = {name: int(addr, 16) for addr, _, name in (l.split() for l in out.splitlines() if len(l.split()) == 3)}
    missing = [s for s in SYMBOLS if s not in table]
    if missing:
        sys.exit(f"symbols missing from the ROM (is DITTO_TEST_HOOKS defined?): {missing}")
    return {s: table[s] for s in SYMBOLS}


def constants(names):
    """Evaluate C constants with the host compiler, so tests can use the game's own names."""
    if not names:
        return {}
    src = "#include <stdio.h>\n#define u8 unsigned char\n#define u16 unsigned short\n#define TRUE 1\n#define FALSE 0\n"
    src += "".join(f'#include "{h}"\n' for h in HEADERS)
    src += "int main(void){\n" + "".join(f'printf("{n}=%d\\n",(int)({n}));\n' for n in sorted(names)) + "return 0;}\n"
    with tempfile.TemporaryDirectory() as d:
        c, exe = Path(d) / "c.c", Path(d) / "c"
        c.write_text(src)
        r = subprocess.run(["cc", "-w", f"-I{REPO / 'include'}", "-o", exe, c], capture_output=True, text=True)
        if r.returncode:
            sys.exit("could not resolve constants:\n" + r.stderr[-2000:])
        out = subprocess.run([exe], capture_output=True, text=True, check=True).stdout
    return dict(l.split("=") for l in out.splitlines())


def run(test, outdir):
    text = test.read_text()
    helper_text = "".join(h.read_text() for h in (HERE / "helpers").glob("*.lua"))
    consts = constants(set(re.findall(r"\bC\.([A-Z][A-Z0-9_]+)", text + helper_text)))
    pre = "SYM = {" + ", ".join(f"{k}={v:#x}" for k, v in symbols().items()) + "}\n"
    pre += "C = {" + ", ".join(f"{k}={v}" for k, v in consts.items()) + "}\n"
    pre += f'OUT = "{outdir}"\n'
    with tempfile.TemporaryDirectory() as d:
        script = Path(d) / "test.lua"
        helpers = "".join(h.read_text() + "\n" for h in sorted((HERE / "helpers").glob("*.lua")))
        script.write_text(pre + (HERE / "lib.lua").read_text() + "\n" + helpers + text)
        try:
            r = subprocess.run([MGBA, "--script", script, ROM], capture_output=True, text=True, timeout=2400)
            output = r.stdout + r.stderr
        except subprocess.TimeoutExpired as e:
            output = (e.stdout or b"").decode(errors="replace") + "\n[ditto] FAIL emulator timed out"
    lines = [l.split("[ditto] ", 1)[1] for l in output.splitlines() if "[ditto] " in l]
    ok = any(l == "DONE failures=0" for l in lines)
    return ok, lines


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("words", nargs="*")
    ap.add_argument("-v", "--verbose", action="store_true", help="print every log line, not only failures")
    ap.add_argument("--out", default=str(REPO / "build/ditto-test"))
    args = ap.parse_args()
    for need in (ROM, ELF, MGBA):
        if not Path(need).exists():
            sys.exit(f"missing {need}")
    outdir = Path(args.out); outdir.mkdir(parents=True, exist_ok=True)
    tests = sorted(t for t in (HERE / "tests").glob("*.lua") if not args.words or any(w in t.name for w in args.words))
    failed = 0
    for t in tests:
        ok, lines = run(t, outdir)
        print(("ok   " if ok else "FAIL ") + t.name)
        for l in lines:
            if args.verbose or not ok or l.startswith("FAIL"):
                print("       " + l)
        failed += not ok
    print(f"{len(tests) - failed}/{len(tests)} passed; screenshots in {outdir}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
