#!/usr/bin/env python3
"""Print Crystal texts as Emerald .string blocks, converted and re-flowed exactly as
import_crystal_events.py does it (for hand-scripting Johto maps).

  python3 tools/ditto/crystal_text.py <pokecrystal checkout> <CrystalMapFile> [Label ...]
  python3 tools/ditto/crystal_text.py <checkout> Route36 --all

Labels are Crystal's own text labels (as in maps/<Map>.asm). Output labels are
<CrystalMapFile>_Text_<CrystalLabel>; rename them as you like. Texts with number buffers or
text_ram show "…" where the value goes: write those by hand.
"""
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import import_crystal_events as ice  # noqa: E402


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    root, mapfile, *labels = sys.argv[1:]
    ice.load_words(root)
    cf = ice.CrystalFile(Path(root) / "maps" / f"{mapfile}.asm")
    cm = ice.Charmap()
    problems = Counter()
    if labels == ["--all"]:
        labels = [n for n in cf.labels if cf.is_text(n)]
    for name in labels:
        lab = cf.labels.get(name)
        if lab is None or not cf.is_text(name):
            print(f"@ {name}: not a text label", file=sys.stderr)
            continue
        t = ice.Text(lab, cm, problems, "Sign" in name)
        note = "  @ has a buffered value: write by hand" if t.buffered else ""
        print(f"{mapfile}_Text_{name}:{note}")
        print("\n".join(t.flowed()))
        print()
    for k, v in problems.items():
        print(f"@ problem: {k} x{v}", file=sys.stderr)


if __name__ == "__main__":
    main()
