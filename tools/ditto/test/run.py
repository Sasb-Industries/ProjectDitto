#!/usr/bin/env python3
"""Run Project Ditto's in-game tests in a headless emulator.

    python3 tools/ditto/test/run.py              # every test in tools/ditto/test/tests
    python3 tools/ditto/test/run.py storm dig    # tests whose file name contains a word
    python3 tools/ditto/test/run.py -v           # print every log line, not only failures
    python3 tools/ditto/test/run.py --out DIR    # where screenshots go (default: build/ditto-test)
    python3 tools/ditto/test/run.py -j 4         # run 4 tests at a time (default 1)

A BADSTEP line names a scripted step that put somebody in a wall, on water or on top of
somebody else. It does not fail the test: some are meant (boarding a boat), most are not.

Every test runs on its own copy of the ROM, so in-game saves never meet. The chained
playthroughs (CHAINS) load the state the part before them saved: each chain runs in order.

Needs pokeemerald_modern.gba built with DITTO_TEST_HOOKS (include/config.h) and an
mgba-headless binary with Lua scripting; see README.md beside this file. The path to
it comes from $DITTO_MGBA, else ../.ditto-tools/mgba/build/mgba-headless.
"""
import argparse, functools, os, re, shutil, subprocess, sys, tempfile, threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
ROM = REPO / "pokeemerald_modern.gba"
ELF = REPO / "pokeemerald_modern.elf"
NM = Path(os.environ.get("DEVKITARM", "/opt/devkitpro/devkitARM")) / "bin/arm-none-eabi-nm"
MGBA = Path(os.environ.get("DITTO_MGBA", REPO.parent / ".ditto-tools/mgba/build/mgba-headless"))
SYMBOLS = ["gDittoTest", "gSaveBlock1Ptr", "gSaveBlock2Ptr", "gMain", "gPlayerPartyCount", "gBackupMapLayout", "gPlayerAvatar", "gObjectEvents", "gPlayerParty", "gStringVar4", "gDittoBadSteps", "gDittoBadStepCount"]
HEADERS = ["constants/flags.h", "constants/vars.h", "constants/items.h", "constants/moves.h",
           "constants/species.h", "constants/map_groups.h", "constants/maps.h", "constants/songs.h",
           "constants/opponents.h", "constants/abilities.h",
           "constants/ditto_johto_metatiles.h"]


CHAINS = ("ke2e_", "je2e_", "he2e_")  # files with these prefixes run one after another, in name order


@functools.lru_cache(maxsize=None)
def symbols():
    out = subprocess.run([NM, ELF], capture_output=True, text=True, check=True).stdout
    table = {name: int(addr, 16) for addr, _, name in (l.split() for l in out.splitlines() if len(l.split()) == 3)}
    missing = [s for s in SYMBOLS if s not in table]
    if missing:
        sys.exit(f"symbols missing from the ROM (is DITTO_TEST_HOOKS defined?): {missing}")
    return {s: table[s] for s in SYMBOLS}

TIME_LIMIT = 2400  # seconds one test may take
LINE_LIMIT = 20000  # lines of its own one test may print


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


def emulate(cmd):
    """Runs the emulator and returns the test's own lines ("[ditto] ..."). The emulator also prints a line
    for every DMA and odd memory read, which is thrown away as it comes: kept, it once filled 78 GB."""
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    late = threading.Event()
    timer = threading.Timer(TIME_LIMIT, lambda: (late.set(), p.kill()))
    timer.start()
    lines = []
    try:
        while raw := p.stdout.readline(65536):
            if b"[ditto] " in raw:
                lines.append(raw.decode(errors="replace").split("[ditto] ", 1)[1].rstrip("\n"))
                if len(lines) > LINE_LIMIT:
                    lines.append("FAIL stopped: the test printed too many lines")
                    break
    finally:
        timer.cancel()
        p.kill()
        p.wait()
        p.stdout.close()
    if late.is_set():
        lines.append("FAIL emulator timed out")
    return lines


def run(test, outdir, rom):
    text = test.read_text()
    helper_text = "".join(h.read_text() for h in (HERE / "helpers").glob("*.lua"))
    consts = constants(set(re.findall(r"\bC\.([A-Z][A-Za-z0-9_]+)", text + helper_text)))
    pre = "SYM = {" + ", ".join(f"{k}={v:#x}" for k, v in symbols().items()) + "}\n"
    pre += "C = {" + ", ".join(f"{k}={v}" for k, v in consts.items()) + "}\n"
    pre += f'OUT = "{outdir}"\n'
    with tempfile.TemporaryDirectory() as d:
        script = Path(d) / "test.lua"
        helpers = "".join(h.read_text() + "\n" for h in sorted((HERE / "helpers").glob("*.lua")))
        script.write_text(pre + (HERE / "lib.lua").read_text() + "\n" + helpers + text)
        lines = emulate([MGBA, "--script", str(script), str(rom)])
    ok = any(l == "DONE failures=0" for l in lines)
    return ok, lines


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("words", nargs="*")
    ap.add_argument("-v", "--verbose", action="store_true", help="print every log line, not only failures")
    ap.add_argument("-j", "--jobs", type=int, default=1, help="tests to run at the same time")
    ap.add_argument("--out", default=str(REPO / "build/ditto-test"))
    args = ap.parse_args()
    for need in (ROM, ELF, MGBA):
        if not Path(need).exists():
            sys.exit(f"missing {need}")
    outdir = Path(args.out); outdir.mkdir(parents=True, exist_ok=True)
    tests = sorted(t for t in (HERE / "tests").glob("*.lua") if not args.words or any(w in t.name for w in args.words))
    groups = {}  # chain prefix or file name -> its tests, in order
    for t in tests:
        groups.setdefault(next((c for c in CHAINS if t.name.startswith(c)), t.name), []).append(t)
    symbols()
    failed = 0

    def run_group(group):
        """One chain (or one test) on its own ROM copy; prints each result as it comes."""
        bad = 0
        with tempfile.TemporaryDirectory() as d:
            rom = Path(d) / ROM.name
            shutil.copyfile(master, rom)
            for t in group:
                try:
                    ok, lines = run(t, outdir, rom)
                except BaseException as e:  # a broken test must count as a failure, not vanish
                    ok, lines = False, [f"FAIL the runner stopped: {e!r}"]
                out = [("ok   " if ok else "FAIL ") + t.name]
                out += ["       " + l for l in lines if args.verbose or not ok or l.startswith(("FAIL", "BADSTEP"))]
                print("\n".join(out) + "\n", end="", flush=True)
                bad += not ok
        return bad

    with tempfile.TemporaryDirectory() as d:
        master = Path(d) / ROM.name  # a rebuild during the run must not change the ROM under test
        shutil.copyfile(ROM, master)
        # Longest first, so a chain does not start last and run alone.
        order = sorted(groups.values(), key=lambda g: -len(g))
        with ThreadPoolExecutor(max(1, args.jobs)) as pool:
            failed = sum(pool.map(run_group, order))
    print(f"{len(tests) - failed}/{len(tests)} passed; screenshots in {outdir}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
