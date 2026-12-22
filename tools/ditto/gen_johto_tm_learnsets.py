#!/usr/bin/env python3
"""Adds the Johto TMs (TM51-TM56), TM57 Nightmare and TM58-TM61 (Curse, Zap Cannon, Sweet Scent, Detect) to src/data/pokemon/tmhm_learnsets.h.

    python3 tools/ditto/gen_johto_tm_learnsets.py <pokecrystal checkout>

Rule per move (a first draft for Sasha to check, like the Rock Climb list):
  Mud-Slap, Fury Cutter, DynamicPunch, Icy Wind
      exactly Emerald's move-tutor compatibility (src/data/pokemon/tutor_learnsets.h), all 386 species.
  Headbutt, DragonBreath, Nightmare, Curse, Zap Cannon, Sweet Scent, Detect
      Gen 1-2 species (ids 1-251): Crystal's TM compatibility (data/pokemon/base_stats/*.asm).
      Gen 3 species (ids 277-411): species that learn the move by level-up or as an egg move in
      this repo's learnsets, plus every evolution of a species that can (an evolution inherits
      from its pre-evolution; a pre-evolution does not inherit from its evolution).
Each species block gets these fields at its end. The script first removes any it wrote earlier,
so running it twice leaves the file unchanged. Old Unown placeholder ids (252-276) are skipped.
"""
import re, sys, os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TMHM = os.path.join(ROOT, "src/data/pokemon/tmhm_learnsets.h")
TUTOR = os.path.join(ROOT, "src/data/pokemon/tutor_learnsets.h")
EGG = os.path.join(ROOT, "src/data/pokemon/egg_moves.h")
LVL = os.path.join(ROOT, "src/data/pokemon/level_up_learnsets.h")
LVLP = os.path.join(ROOT, "src/data/pokemon/level_up_learnset_pointers.h")
EVO = os.path.join(ROOT, "src/data/pokemon/evolution.h")
SPECIES = os.path.join(ROOT, "include/constants/species.h")

# field name -> (move constant, Crystal tmhm name or None, tutor move or None)
MOVES = [
    ("MUD_SLAP", "MOVE_MUD_SLAP", None, True),
    ("FURY_CUTTER", "MOVE_FURY_CUTTER", None, True),
    ("DYNAMIC_PUNCH", "MOVE_DYNAMIC_PUNCH", None, True),
    ("ICY_WIND", "MOVE_ICY_WIND", None, True),
    ("DRAGON_BREATH", "MOVE_DRAGON_BREATH", "DRAGONBREATH", False),
    ("HEADBUTT", "MOVE_HEADBUTT", "HEADBUTT", False),
    ("NIGHTMARE", "MOVE_NIGHTMARE", "NIGHTMARE", False),
    ("CURSE", "MOVE_CURSE", "CURSE", False),
    ("ZAP_CANNON", "MOVE_ZAP_CANNON", "ZAP_CANNON", False),
    ("SWEET_SCENT", "MOVE_SWEET_SCENT", "SWEET_SCENT", False),
    ("DETECT", "MOVE_DETECT", "DETECT", False),
]
FIELDS = [m[0] for m in MOVES]


def norm(s):
    return re.sub(r"[^A-Z0-9]", "", s.upper())


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    crystal = sys.argv[1]
    sp_ids = {}
    for m in re.finditer(r"#define SPECIES_(\w+) (\d+)", open(SPECIES).read()):
        sp_ids[m.group(1)] = int(m.group(2))
    # --- tutors
    tut = {}
    txt = open(TUTOR).read()
    body = txt[txt.index("sTutorLearnsets"):]
    for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\((.*?)\),\n", body, re.S):
        tut[m.group(1)] = set(re.findall(r"TUTOR\((MOVE_\w+)\)", m.group(2)))
    # --- Crystal TM compatibility for Gen 1-2
    crys = {}
    bdir = os.path.join(crystal, "data/pokemon/base_stats")
    for fn in os.listdir(bdir):
        if not fn.endswith(".asm"):
            continue
        t = open(os.path.join(bdir, fn)).read()
        m = re.search(r"^\s*tmhm\s+(.*)$", t, re.M)
        crys[norm(fn[:-4])] = set(x.strip() for x in m.group(1).split(",")) if m else set()
    # --- Gen 3 level-up and egg moves
    ptr = dict((m.group(1), m.group(2)) for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*(\w+),", open(LVLP).read()))
    lv = {}
    for m in re.finditer(r"static const u16 (\w+)\[\] = \{(.*?)LEVEL_UP_END", open(LVL).read(), re.S):
        lv[m.group(1)] = set(re.findall(r"(MOVE_\w+)\)", m.group(2)))
    egg = {}
    eggs = open(EGG).read()
    for m in re.finditer(r"egg_moves\((\w+),(.*?)\),?\s*(?=egg_moves\(|EGG_MOVES_TERMINATOR)", eggs[eggs.index("gEggMoves[]"):], re.S):
        egg[m.group(1)] = set(re.findall(r"MOVE_\w+", m.group(2)))
    # --- evolutions: pre-evo -> targets
    evo = {}
    for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\{(.*?)\},\n", open(EVO).read()):
        evo[m.group(1)] = set(re.findall(r"SPECIES_(\w+)\}", m.group(2)))

    def can(species, field, move, crystal_name, tutor):
        sid = sp_ids[species]
        if tutor:
            return move in tut.get(species, set())
        if sid <= 251:
            return crystal_name in crys.get(norm(species), set())
        return move in lv.get(ptr.get(species), set()) or move in egg.get(species, set())

    # Gen 3 inheritance along evolutions (fixed point)
    result = {}
    for field, move, cname, tutor in MOVES:
        have = set(s for s in sp_ids if sp_ids[s] and (277 <= sp_ids[s] or sp_ids[s] <= 251) and can(s, field, move, cname, tutor))
        if not tutor:
            changed = True
            while changed:
                changed = False
                for pre in list(have):
                    for tgt in evo.get(pre, ()):
                        if sp_ids.get(tgt, 0) >= 277 and tgt not in have:
                            have.add(tgt)
                            changed = True
        result[field] = have

    src = open(TMHM).read()
    out = []
    counts = dict((f, 0) for f in FIELDS)
    pos = 0
    for m in re.finditer(r"(\[SPECIES_(\w+)\] = \{ \.learnset = \{\n)(.*?)(    \} \},)", src, re.S):
        out.append(src[pos:m.start()])
        species = m.group(2)
        lines = [l for l in m.group(3).split("\n") if not any(l.strip().startswith("." + f + " ") for f in FIELDS)]
        body = "\n".join(lines)
        add = ""
        sid = sp_ids.get(species, 0)
        if 1 <= sid <= 251 or sid >= 277:
            for f in FIELDS:
                if species in result[f]:
                    add += "        .%s = TRUE,\n" % f
                    counts[f] += 1
        out.append(m.group(1) + body + add + m.group(4))
        pos = m.end()
    out.append(src[pos:])
    new = "".join(out)
    if new != src:
        open(TMHM, "w").write(new)
    print("species per TM:", ", ".join("%s %d" % (f, counts[f]) for f in FIELDS))


main()
