#!/usr/bin/env python3
"""Check how scripts time their scripted walking.

    python3 tools/ditto/check_movements.py           # Johto's findings, then Kanto's and Sevii's
    python3 tools/ditto/check_movements.py --check   # exit 1 if Johto has a finding that is not accepted

Every script is followed along its lines and branches. Reported:
  a  two applymovements on one object with no wait between: the game drops the second
  b  a message, battle, warp, removeobject or release while somebody may still be walking
     (`waitmovement 0` waits only for the last applymovement, so a longer walk by another goes on)
  c  a movement script that does not end in step_end
Movement lengths are counted in frames; `delay` counts towards them.
Only Johto fails --check; Kanto and Sevii are a report.
"""
import json, re, sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]

# (script label, kind, object) -> why it is meant.
ACCEPTED = {
}

ACTIONS = set(re.findall(r"create_movement_action (\w+),", (REPO / "asm/macros/movement.inc").read_text()))
STOPS = ("msgbox", "message ", "trainerbattle", "dowildbattle", "dotrainerbattle", "warp", "removeobject",
         "release", "releaseall")
LABEL = re.compile(r"^(\w+)::?\s*(?:@.*)?$")


def frames(action):
    if m := re.match(r"delay_(\d+)", action):
        return int(m[1])
    if action.startswith(("face_", "emote_", "set_", "lock_", "unlock_", "disable_", "restore_", "enable_", "clear_")):
        return 1
    if action.startswith("jump_2"):
        return 32
    for word, n in (("slow", 32), ("faster", 4), ("fast", 8), ("slide", 8), ("run", 8)):
        if word in action:
            return n
    return 16


def files():
    groups = json.loads((REPO / "data/maps/map_groups.json").read_text())
    for group in groups["group_order"]:
        region = next((r for r in ("Johto", "Kanto", "Sevii") if r in group), None)
        for name in groups[group]:
            path = REPO / "data/maps" / name / "scripts.inc"
            if region and path.exists():
                yield region, path
    for path in sorted((REPO / "data/scripts").glob("*.inc")):
        region = next((r for r in ("Johto", "Kanto", "Sevii") if r.lower() in path.name), None)
        if region:
            yield region, path


def read(path):
    """The file's instructions as (line number, text), and label -> instruction index."""
    code, labels, macros, macro = [], {}, {}, None
    for n, line in enumerate(path.read_text().split("\n"), 1):
        line = line.split("@")[0].strip()
        if not line:
            continue
        if line.startswith(".macro "):
            macro = macros.setdefault(line.split()[1], [])
        elif line == ".endm":
            macro = None
        elif macro is not None:
            macro.append(line)
        elif line in macros:
            code += [(n, step) for step in macros[line]]
        elif m := LABEL.match(line):
            labels[m[1]] = len(code)
        else:
            code.append((n, line))
    return code, labels


def movement(code, start):
    """(frames, ends in step_end) of the movement script at an instruction index."""
    total = 0
    for _, line in code[start:]:
        if line == "step_end":
            return total, True
        if line not in ACTIONS:
            break
        total += frames(line)
    return total, False


def check(path, common):
    """Findings of one file: {(label, kind, object): (line, text)}."""
    code, labels = read(path)
    found, seen = {}, set()

    def length(name):
        if name in labels:
            return movement(code, labels[name])
        return movement(common[0], common[1][name]) if name in common[1] else (16, True)

    def note(label, kind, obj, n, text):
        found.setdefault((label, kind, obj), (n, text))

    def run(entry):
        todo = [(labels[entry], (), (), None, ())]  # index, return stack, ((object, frames left),), last, known values, facts
        while todo:
            i, stack, moving, last, known = todo.pop()
            while i < len(code):
                state = (i, stack, moving, last, known)
                if state in seen:
                    break
                seen.add(state)
                n, line = code[i]
                i += 1
                op, _, rest = line.partition(" ")
                args = [a.strip() for a in rest.split(",")] if rest else []
                left = dict(moving)
                if line in ACTIONS:  # a movement script, not a script
                    break
                if op == "applymovement":
                    obj, move = args[0].replace("OBJ_EVENT_ID_PLAYER", "LOCALID_PLAYER"), args[1]
                    if obj in left:
                        note(entry, "a", obj, n, f"{move} while {obj} still walks: dropped")
                    size, ends = length(move)
                    if not ends:
                        note(move, "c", obj, n, f"{move} has no step_end")
                    if obj not in left:
                        left[obj] = size
                    last = obj
                elif op == "waitmovement":
                    obj = args[0].replace("OBJ_EVENT_ID_PLAYER", "LOCALID_PLAYER") if args else "0"
                    if obj in ("0", "LOCALID_NONE"):
                        obj = last
                    done = left.get(obj, 0)
                    left = {o: t - done for o, t in left.items() if o != obj and t > done}
                elif op == "delay" and args[0].isdigit():
                    left = {o: t - int(args[0]) for o, t in left.items() if t > int(args[0])}
                elif line.startswith(STOPS):
                    for obj, t in left.items():
                        if t > 4:  # a few frames of turning show nothing
                            note(entry, "b", obj, n, f"`{line}` while {obj} may still walk ({t} frames)")
                    left = {}
                moving = tuple(sorted(left.items()))
                if op in ("end", "gotopostbattlescript", "gotobeatenscript"):
                    break
                if op == "return":
                    if not stack:
                        break
                    i, stack = stack[-1], stack[:-1]
                elif op == "goto":
                    if args[0] not in labels:
                        break
                    i = labels[args[0]]
                elif op.startswith(("setvar", "specialvar")):
                    known = tuple(f for f in known if f[0] != args[0])
                elif op.startswith(("goto_if", "call_if")) or op == "case":
                    # a comparison taken for true or false, unless an earlier one on this path settles it
                    test = re.match(r"\w+_if_(eq|ne)$", op)
                    var, value = (args[0], args[1]) if test else (None, None)
                    was = dict(known).get(var)
                    taken = {None: (True, False), value: (test and test[1] == "eq",)}.get(was, (test and test[1] == "ne",))
                    for yes in (taken if test else (True, False)):
                        facts = known
                        if test and (test[1] == "eq") == yes:
                            facts = tuple(sorted({**dict(known), var: value}.items()))
                        if not yes:
                            todo.append((i, stack, moving, last, facts))
                        elif args[-1] in labels and len(stack) < 4:
                            back = stack + (i,) if op.startswith("call") else stack
                            todo.append((labels[args[-1]], back, moving, last, facts))
                    break
                elif op == "call":
                    if args[0] in labels and len(stack) < 4:
                        stack, i = stack + (i,), labels[args[0]]

    for name, start in labels.items():
        if start < len(code) and code[start][1] not in ACTIONS and not code[start][1].startswith("."):
            run(name)
    return {key: value for key, value in found.items() if key not in ACCEPTED}


def main():
    common = read(REPO / "data/scripts/movement.inc")
    found = {}
    for region, path in files():
        for key, (n, text) in check(path, common).items():
            found.setdefault(region, []).append((str(path.relative_to(REPO)), n, key, text))
    for region in ("Johto", "Kanto", "Sevii"):
        print(f"{region}: {len(found.get(region, []))} findings")
        for path, n, (label, kind, _), text in sorted(found.get(region, [])):
            print(f"  {kind} {path}:{n} {label}: {text}")
    for (label, kind, obj), why in ACCEPTED.items():
        print(f"accepted {kind} {label} {obj}: {why}")
    sys.exit(1 if "--check" in sys.argv and found.get("Johto") else 0)


if __name__ == "__main__":
    main()
