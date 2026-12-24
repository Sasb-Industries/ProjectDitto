#!/usr/bin/env python3
"""Boots the player's ROM (`make release`) in the headless emulator, with no test hooks.

    make release -j4
    python3 tools/ditto/test/release/run_release.py            # all scenarios
    python3 tools/ditto/test/release/run_release.py boot       # or: lowbatt

boot: title, new game, naming, truck, clock, Route 101's first battle, save, soft reset,
continue, then the real clock crossing midnight (takes about a minute of real time).
mysave: continues a real save (--save FILE, .sav or .srm; only a copy is touched), prints what it
holds, saves and continues again. Run it before giving the player a newer ROM; with `--rom FILE`
(its .elf beside it) on the ROM the save was made with, the printed lines can be compared.
lowbatt: the clock reports a power failure (written into memory, the one thing not done by input).
Screenshots go to build/ditto-test-release/. Setup is as for run.py (README.md).
"""
import shutil, subprocess, sys, tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE.parents[1]))
import run  # noqa: E402  (run.py: constants(), MGBA, NM)
import check_save_layout  # noqa: E402

REPO = run.REPO
ROM = REPO / "pokeemerald_release.gba"
SYMBOLS = ["gSaveBlock1Ptr", "gSaveBlock2Ptr", "gMain", "gPlayerPartyCount", "gBackupMapLayout", "gPlayerAvatar",
           "gObjectEvents", "gPlayerParty", "gPokemonStoragePtr", "sLockFieldControls", "sGlobalScriptContextStatus", "sErrorStatus",
           "gPaletteFade", "gTasks", "gLocalTime", "gSaveFileStatus", "gFlashMemoryPresent", "gBattleOutcome"]
CALLBACKS = ["CB2_Overworld", "CB2_MainMenu", "BattleMainCB2", "CB2_WallClock", "CB2_StartWallClock",
             "CB2_NamingScreen", "CB2_Intro", "CB2_ContinueSavedGame"]


def option(args, name):
    """Takes `name VALUE` out of args."""
    if name not in args:
        return None
    i = args.index(name)
    value = args[i + 1]
    del args[i:i + 2]
    return Path(value).resolve()


def main():
    args = sys.argv[1:]
    save, ROM = option(args, "--save"), option(args, "--rom") or globals()["ROM"]
    ELF = ROM.with_suffix(".elf")
    if save and not args:
        args = ["mysave"]
    if "mysave" in args and not save:
        sys.exit("mysave needs --save FILE")
    for need in (ROM, ELF, run.MGBA):
        if not Path(need).exists():
            sys.exit(f"missing {need} (build with `make release`)")
    table = {}
    for line in subprocess.run([run.NM, ELF], capture_output=True, text=True, check=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3:
            table[p[2]] = int(p[0], 16)
    if "gDittoTest" in table:
        sys.exit("this ROM has the test hooks compiled in: it is not a release build")
    syms = {s: table[s] for s in SYMBOLS}
    syms.update({f"cb_{s}": table[s] for s in CALLBACKS if s in table})
    members = check_save_layout.snapshot()["structs"]
    off = {f"{s}_{k.split('.', 1)[1].replace('.', '_')}": v[0] // 8
           for s in ("SaveBlock1", "SaveBlock2") for k, v in members[s]["members"].items() if "[" not in k}

    outdir = REPO / "build/ditto-test-release"
    outdir.mkdir(parents=True, exist_ok=True)
    lib = (HERE.parent / "lib.lua").read_text()
    failed = 0
    for name in args or ["boot", "lowbatt"]:
        body = (HERE / f"{name.lower()}.lua").read_text()
        common = (HERE / "common.lua").read_text()
        consts = run.constants(set(run.re.findall(r"\bC\.([A-Z][A-Z0-9_]+)", body + common + lib)))
        pre = "".join(f"{t} = {{" + ", ".join(f"{k}={v}" for k, v in d.items()) + "}\n"
                      for t, d in (("SYM", syms), ("C", consts), ("OFF", off)))
        pre += f'OUT = "{outdir}"\nMAX_FRAMES = 60 * 60 * 60\n'
        with tempfile.TemporaryDirectory() as d:
            rom = Path(d) / ROM.name
            data = ROM.read_bytes()
            rom.write_bytes(data)
            if save and name == "mysave":
                rom.with_suffix(".sav").write_bytes(save.read_bytes())
            script = Path(d) / "s.lua"
            script.write_text(pre + f'SAVE = "{rom.with_suffix(".sav")}"\n' + lib + "\n" + common + body)
            try:
                r = subprocess.run([run.MGBA, "--script", script, rom], capture_output=True, text=True, timeout=900)
                output = r.stdout + r.stderr
            except subprocess.TimeoutExpired as e:
                output = (e.stdout or b"").decode(errors="replace") + "\n[ditto] FAIL emulator timed out"
        lines = [l.split("[ditto] ", 1)[1] for l in output.splitlines() if "[ditto] " in l]
        ok = "DONE failures=0" in lines
        failed += not ok
        print(("ok   " if ok else "FAIL ") + name)
        for l in lines:
            print("       " + l)
    print(f"screenshots in {outdir}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
