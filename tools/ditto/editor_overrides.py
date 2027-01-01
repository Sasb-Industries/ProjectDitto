"""Edits made in Decomp Studio (its own repository) to data that one of our tools generates.

Kanto's and Johto's trainers, late Hoenn's teams and the scripts between "@ BEGIN ditto:" and
"@ END ditto:" are rewritten whenever their tool runs. The editor therefore records each such edit in
editor_overrides.json ("generated" in decomp-studio.json says what), and the tools put them back at the end of a run:

    import_frlg_trainers.py, import_crystal_trainers.py   apply_trainers("kanto" / "johto")
    hoenn_levels.py                                       restore_trainers("hoenn"), then apply_trainers("hoenn")
    import_frlg_events.py, import_crystal_events.py       apply_texts(text of a scripts.inc)

An edited trainer is kept whole (its entry and its party), so a later change to its levels or team in
the importer's tables does not reach it. `base` is what the tool last generated: the editor's "Back to
original" writes that and forgets the edit.

    python3 tools/ditto/editor_overrides.py            # list the edits
    python3 tools/ditto/editor_overrides.py --check    # each edit is in the game's files
"""
import json
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
STORE = Path(__file__).resolve().parent / "editor_overrides.json"
SUFFIX = {"hoenn": "", "kanto": "_kanto", "johto": "_johto"}

TRAINER_RE = r"    \[%s\] =\n    \{\n.*?\n    \},"
PARTY_RE = r"static const struct \w+ %s\[\] = \{\n.*?\n\};"
TEXT_RE = r"(?m)(^%s::?[^\n]*\n)((?:[ \t]*\.string[ \t][^\n]*\n)+)"
BLOCK_RE = re.compile(r"@ BEGIN ditto:.*?@ END ditto:[^\n]*", re.S)


def load():
    data = json.loads(STORE.read_text(encoding="utf-8")) if STORE.exists() else {}
    return {"trainers": data.get("trainers", {}), "texts": data.get("texts", {})}


def save(store):
    STORE.write_text(json.dumps(store, indent=1, sort_keys=True, ensure_ascii=False) + "\n", encoding="utf-8")


def region_of(trainer):
    for region in ("kanto", "johto"):
        if trainer.startswith(f"TRAINER_{region.upper()}_"):
            return region
    return "hoenn"


def files_of(region):
    return (REPO / f"src/data/trainers{SUFFIX[region]}.h", REPO / f"src/data/trainer_parties{SUFFIX[region]}.h")


def find(text, pattern, name):
    m = re.search(pattern % re.escape(name), text, re.S)
    return m[0] if m else None


def party_symbol(entry):
    return re.search(r"\bsParty_\w+", entry)[0]


def _swap_all(region, pick):
    """Put pick(edit, current entry, current party) in place of each of a region's edited trainers."""
    store = load()
    tpath, ppath = files_of(region)
    trainers, parties = tpath.read_text(encoding="utf-8"), ppath.read_text(encoding="utf-8")
    done = []
    for name, edit in store["trainers"].items():
        if region_of(name) != region:
            continue
        entry = find(trainers, TRAINER_RE, name)
        party = entry and find(parties, PARTY_RE, party_symbol(entry))
        if not party:
            print(f"editor_overrides: WARNING: {name} is gone; its edit is kept in {STORE.name} but not used")
            continue
        new_entry, new_party = pick(edit, entry, party)
        trainers = trainers.replace(entry, new_entry, 1)
        parties = parties.replace(party, new_party, 1)
        done.append(name)
    for path, text in ((tpath, trainers), (ppath, parties)):
        if path.read_text(encoding="utf-8") != text:
            path.write_text(text, encoding="utf-8")
    return store, done


def apply_trainers(region):
    """Put the editor's trainers back after a tool rewrote a region's trainer files."""
    def pick(edit, entry, party):
        mine = "\n".join(edit["entry"]), "\n".join(edit["party"])
        if (entry, party) != mine:      # freshly generated: this is the new original
            edit["base"] = {"entry": entry.split("\n"), "party": party.split("\n")}
        # the tool may have renamed the party
        old, new = party_symbol(mine[0]), party_symbol(entry)
        return tuple(re.sub(r"\b%s\b" % old, new, t) for t in mine)
    store, done = _swap_all(region, pick)
    if done:
        save(store)
        print(f"kept {len(done)} trainer(s) changed in the editor: {', '.join(done)}")


def restore_trainers(region):
    """Put the originals back, for a tool that computes from the current files."""
    _swap_all(region, lambda edit, *_: ("\n".join(edit["base"]["entry"]), "\n".join(edit["base"]["party"])))


def is_generated(text, pos):
    return any(m.start() <= pos < m.end() for m in BLOCK_RE.finditer(text))


_cache = None


def apply_texts(text):
    """A scripts.inc as a tool is about to write it -> the same with the editor's lines in it."""
    global _cache
    if _cache is None:
        _cache = load()
    changed = False
    for label, edit in _cache["texts"].items():
        if label not in text:
            continue
        m = re.search(TEXT_RE % re.escape(label), text)
        if not m or not is_generated(text, m.start()):
            continue
        mine = "\n".join(edit["lines"]) + "\n"
        if m[2] != mine:
            if edit["base"] != m[2].rstrip("\n").split("\n"):
                edit["base"], changed = m[2].rstrip("\n").split("\n"), True
            text = text[:m.start(2)] + mine + text[m.end(2):]
    if changed:
        save(_cache)
    return text


def check():
    store, bad = load(), []
    for name, edit in store["trainers"].items():
        tpath, ppath = files_of(region_of(name))
        for path, part in ((tpath, "entry"), (ppath, "party")):
            if "\n".join(edit[part]) not in path.read_text(encoding="utf-8"):
                bad.append(f"{name}: {path.relative_to(REPO)} does not have the edited {part}")
    for label, edit in store["texts"].items():
        path = REPO / edit["file"]
        m = path.exists() and re.search(TEXT_RE % re.escape(label), path.read_text(encoding="utf-8"))
        if not m or m[2] != "\n".join(edit["lines"]) + "\n":
            bad.append(f"{label}: {edit['file']} does not have the edited text")
    return bad


def main():
    store = load()
    if "--check" in sys.argv:
        bad = check()
        print("\n".join(bad) or f"{len(store['trainers'])} trainers and {len(store['texts'])} texts, all in place")
        sys.exit(1 if bad else 0)
    for kind in ("trainers", "texts"):
        print(f"{len(store[kind])} {kind}")
        for name in store[kind]:
            print("  " + name)


if __name__ == "__main__":
    main()
