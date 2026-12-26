#!/usr/bin/env python3
"""Scan the event scripts for ways to trap the player.

Reads every data/maps/*/scripts.inc, data/scripts/*.inc and data/event_scripts.s, and walks
each entry point (object, sign, coord event, map script) through gotos, calls, switches and
trainer battles, following both sides of every test it cannot decide.  It reports:

  a  the script ends while still locked (lock/lockall with no release, warp or battle).  The
     engine unlocks the controls at `end`, but other objects stay frozen and a box stays up.
  b  a coord or frame-table event ends with its trigger var still at the trigger value and
     would run again at once.  A frame script needs the var changed or a warp; a coord script
     may also move the player, or clear the step with release/lock.
  c  a screen left black, or music left paused by fadeoutbgm (fadedefaultbgm does not restart
     the current song, and the next warp to other music then waits for ever).
  d  removeobject on an object with no lasting hide flag, at a place where its return blocks a
     warp or cuts two warps off from each other.
  e  waitstate after a command that never resumes the script (or any wait in a script that
     runs immediately, such as ON_LOAD).
  f  a map whose Crystal tile callback was not ported and whose warps cannot reach each other.
  g  a setmetatile on a script path that cuts two warps off from each other.

Limits: flags and vars are only known once a script sets or tests them; what a special does
is not modelled (SPECIAL_SIGNALS lists those that resume a waitstate and are not used by
Emerald's own scripts); the warp test ignores elevation, objects, water and field moves.

A finding is "original" when every script label on its path is unchanged from the first
commit (the pokeemerald snapshot).

Usage: check_script_traps.py [--all] [--kind b] [--self-check]
  default        findings outside Emerald's original scripts and ACCEPTED_PATTERNS
  --all          everything, Emerald's own included
  --self-check   the four bugs of the Johto playthrough in their unfixed form, and Emerald's scripts
"""
import argparse
import collections
import glob
import json
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ORIGINAL_REV = '731ad5bfd'
MAX_STATES = 60000

# Specials that resume a waiting script but are not followed by waitstate in any original script.
SPECIAL_SIGNALS = {
    'RockSmashWildEncounter', 'ShowScrollableMultichoice', 'ChoosePartyMon', 'BattleSetup_StartLegendaryBattle',
    'DittoStartFieldMoveShowMon', 'NameKantoRival', 'DittoStartUnownPuzzle', 'DittoShowUnownWord', 'ChangePokemonNickname',
    'ChooseSendDaycareMon',
    'DittoTrainerTower',  # its battle function starts a battle that resumes the script
    'DittoMasterStartBout',  # KIYO's bout: resumes the same way (tests kmst_*)
    'EggHatch',  # resumes through FieldCB_ContinueScriptHandleMusic
}
# Specials that leave the game for good (the credits), like a warp.
SPECIALS_THAT_LEAVE = {'DittoRedCredits', 'GameClear'}

# Read and judged false alarms: (kinds, map or label pattern, why).
ACCEPTED_PATTERNS = [
    ('abce', r'^(BattleFrontier_|\w+_BattleTent|TrainerHill_|BattlePyramid)',
     'the facilities keep their state in C: a special changes the challenge var and takes the screen'),
    ('be', r'^(TradeCenter|RecordCorner|BattleColosseum_|Common_EventScript_DirectCornerAttendant|\w+PokemonCenter_2F)',
     'link rooms: the link code drives the script'),
    ('b', r'^(MossdeepCity_Gym|Route110_TrickHousePuzzle7)$', 'floor switches: a special moves the player'),
    ('ac', r'^(ContestHall|LilycoveCity_ContestLobby|LilycoveCity_LilycoveMuseum_2F|LilycoveCity_PokemonCenter_1F|'
     r'LilycoveCity_PokemonTrainerFanClub)$', 'contest, painting and Lilycove Lady screens restore themselves'),
    ('g', r'^PokemonLeague_LancesRoom$', 'the door shuts behind the player on purpose'),
    ('g', r'^PokemonMansion_[12]F$', 'the statue switches doors; check_kanto_gates.py models both states'),
    ('g', r'^EverGrandeCity_\w+sRoom$', 'the Elite Four door shuts behind the player on purpose'),
    ('e', r'^(MagmaHideout_4F|SeafloorCavern_Room9)$', 'the legendary\'s own movement resumes the script'),
    ('e', r'^DewfordTown$', 'Mr. Briney: the boat ride resumes the script'),
    ('e', r'^MossdeepCity_GameCorner_1F$', 'the minigame warp resumes the script'),
    ('c', r'^MossdeepCity_GameCorner_1F$', 'link minigame screen'),
    ('a', r'^SSTidalCorridor$', 'the porthole view warps the player by special'),
]


def accepted(finding):
    for kinds, pattern, _ in ACCEPTED_PATTERNS:
        if finding.kind in kinds and (re.match(pattern, finding.map) or re.match(pattern, finding.label)):
            return True
    return False


LABEL_RE = re.compile(r'^([A-Za-z_][A-Za-z0-9_]*)::?\s*(?:@.*)?$')
PLAYER_IDS = {'OBJ_EVENT_ID_PLAYER', 'LOCALID_PLAYER', '0xFF', '255'}
FIELD_MOVE_GFX = ('CUTTABLE_TREE', 'BREAKABLE_ROCK', 'PUSHABLE_BOULDER', 'ITEM_BALL')


def git(*args):
    return subprocess.run(['git', '-C', ROOT] + list(args), capture_output=True, check=True).stdout


def read(path):
    with open(os.path.join(ROOT, path), encoding='utf-8') as f:
        return f.read()


def script_files():
    paths = glob.glob(os.path.join(ROOT, 'data/maps/*/scripts.inc'))
    paths += glob.glob(os.path.join(ROOT, 'data/scripts/*.inc'))
    return sorted(os.path.relpath(p, ROOT) for p in paths) + ['data/event_scripts.s']


def parse(text):
    """label -> list of (command, [args]); a label runs on into the next one."""
    labels, order, current = {}, [], None
    comment_free = []
    for line in text.split('\n'):
        if '.string' not in line:
            line = line.split('@', 1)[0]
        comment_free.append(line.strip())
    for line in comment_free:
        if not line:
            continue
        m = LABEL_RE.match(line)
        if m:
            current = m.group(1)
            labels[current] = []
            order.append(current)
            continue
        if current is None:
            continue
        parts = line.split(None, 1)
        args = [a.strip() for a in parts[1].split(',')] if len(parts) > 1 else []
        labels[current].append((parts[0], args))
    following = {a: b for a, b in zip(order, order[1:])}
    return labels, following


class Scripts:
    def __init__(self, overrides=None):
        self.labels, self.next = {}, {}
        for path in script_files():
            text = (overrides or {}).get(path) or read(path)
            labels, following = parse(text)
            self.labels.update(labels)
            self.next.update(following)
        self.text = {p: (overrides or {}).get(p) for p in script_files()}


def original_labels():
    """The label bodies of the first commit."""
    names = git('ls-tree', '-r', '--name-only', ORIGINAL_REV, 'data').decode().split('\n')
    names = [n for n in names if n.endswith('.inc') and ('/scripts' in n) or n == 'data/event_scripts.s']
    proc = subprocess.run(['git', '-C', ROOT, 'cat-file', '--batch'], capture_output=True, check=True,
                          input=''.join('%s:%s\n' % (ORIGINAL_REV, n) for n in names).encode())
    out, pos, labels, following = proc.stdout, 0, {}, {}
    for _ in names:
        end = out.index(b'\n', pos)
        size = int(out[pos:end].split()[2])
        body = out[end + 1:end + 1 + size].decode('utf-8')
        pos = end + 2 + size
        lab, nxt = parse(body)
        labels.update(lab)
        following.update(nxt)
    return labels, following


# ---------------------------------------------------------------- maps

class Map:
    def __init__(self, name, data, layouts):
        self.name, self.data = name, data
        self.objects = data.get('object_events') or []
        self.warps = [(w['x'], w['y']) for w in data.get('warp_events') or []]
        self.ids = {}
        for i, obj in enumerate(self.objects):
            self.ids[str(i + 1)] = obj
            if obj.get('local_id'):
                self.ids[obj['local_id']] = obj
        self.layout = layouts.get(data.get('layout'))
        self._grid = None

    def grid(self):
        if self._grid is None:
            w, h = self.layout['width'], self.layout['height']
            with open(os.path.join(ROOT, self.layout['blockdata_filepath']), 'rb') as f:
                raw = f.read()
            cells = struct.unpack('<%dH' % (w * h), raw[:2 * w * h])
            self._grid = (w, h, {(i % w, i // w) for i, v in enumerate(cells) if not (v >> 10) & 3})
        return self._grid

    def groups(self, blocked=(), opened=()):
        """Which warps can reach each other: a set of frozensets of warp indexes."""
        w, h, walk = self.grid()
        walk = (walk | set(opened) | set(self.warps)) - set(blocked)
        for x, y in list(self.warps):
            # a door or a stair on a solid tile is left from a neighbouring tile
            walk.add((x, y)) if (x, y) not in blocked else None
        seen, groups = set(), []
        for i, start in enumerate(self.warps):
            if i in seen or start not in walk:
                continue
            todo, area = [start], {start}
            while todo:
                x, y = todo.pop()
                for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if n in walk and n not in area:
                        area.add(n)
                        todo.append(n)
            found = frozenset(j for j, pos in enumerate(self.warps) if pos in area)
            seen |= found
            groups.append(found)
        return groups

    def cuts(self, blocked, opened=()):
        """True when blocking these tiles separates two warps that could reach each other."""
        if not self.layout or not self.warps:
            return False
        after = self.groups(blocked, opened)
        for group in self.groups(opened=opened):
            left = [g & group for g in after if g & group]
            if len(left) > 1 or sum(len(g) for g in left) < len(group):
                return True
        return False


def load_maps():
    layouts = {l['id']: l for l in json.loads(read('data/layouts/layouts.json'))['layouts'] if 'id' in l}
    maps = {}
    for path in sorted(glob.glob(os.path.join(ROOT, 'data/maps/*/map.json'))):
        name = os.path.basename(os.path.dirname(path))
        with open(path) as f:
            maps[name] = Map(name, json.load(f), layouts)
    return maps


# ---------------------------------------------------------------- walking a script

State = collections.namedtuple('State', 'locked cleared moved warped faded paused vals perm removed tiles trail last')


def number(token):
    token = {'TRUE': '1', 'FALSE': '0', 'YES': '1', 'NO': '0'}.get(token, token)
    try:
        return int(token, 0)
    except ValueError:
        return None


def decide(state, var, op, value):
    """True/False when the test is decided by what the path knows, else None."""
    known = dict(state.vals).get(var)
    if known is None:
        return None
    if known == 'BOOL':                          # the answer of a yes/no box
        other = number(value)
        if other in (0, 1) and op in ('eq', 'ne'):
            return None
        return None
    a, b = number(known), number(value)
    if a is None or b is None:
        if known == value:
            return op in ('eq', 'le', 'ge')
        return None
    return {'eq': a == b, 'ne': a != b, 'lt': a < b, 'gt': a > b, 'le': a <= b, 'ge': a >= b}[op]


# None, or (second pass over a script with too many states) the only var still tracked.
TRACK_ONLY = None


def assume(state, var, value):
    if TRACK_ONLY is not None and var != TRACK_ONLY:
        return state
    vals = dict(state.vals)
    if value is None:
        vals.pop(var, None)
    else:
        vals[var] = value
    return state._replace(vals=tuple(sorted(vals.items())))


class Walker:
    def __init__(self, scripts, signals):
        self.scripts, self.signals = scripts, signals

    def walk(self, label, state, immediate=False):
        """Yields (state at an end of the script, extra findings)."""
        stack = [((label, 0), (), state)]
        seen, count = set(), 0
        self.notes = set()
        self.overflowed = False
        while stack:
            (lab, pc), ret, st = stack.pop()
            body = self.scripts.labels.get(lab)
            if body is None:
                continue
            if lab not in st.trail:
                st = st._replace(trail=st.trail | {lab})
            if pc >= len(body):
                nxt = self.scripts.next.get(lab)
                if nxt:
                    stack.append(((nxt, 0), ret, st))
                continue
            key = (lab, pc, ret, st._replace(trail=frozenset(), last=None))
            if key in seen:
                continue
            seen.add(key)
            count += 1
            if count > MAX_STATES:
                self.overflowed = True
                break
            cmd, args = body[pc]
            here, after = (lab, pc), (lab, pc + 1)

            def go(where, s=st, r=ret):
                stack.append((where, r, s))

            def jump(target, s, call):
                if call:
                    stack.append(((target, 0), ret + (after,), s))
                else:
                    stack.append(((target, 0), ret, s))

            previous, st = st.last, st._replace(last=(cmd, args))
            if cmd == 'end' or (cmd == 'return' and not ret):
                yield st
            elif cmd == 'return':
                stack.append((ret[-1], ret[:-1], st))
            elif cmd in ('gotopostbattlescript', 'gotobeatenscript', 'returnram', 'endram'):
                pass
            elif cmd in ('goto', 'call'):
                jump(args[0], st, cmd == 'call')
            elif cmd == 'switch':
                go(after, assume(st, 'VAR_0x8000', dict(st.vals).get(args[0]))._replace(last=('switch', args)))
            elif cmd == 'case':
                result = decide(st, 'VAR_0x8000', 'eq', args[0])
                if result is not False:
                    jump(args[1], assume(st, 'VAR_0x8000', args[0]), False)
                # Emerald's `end` after the last case is never reached: the box only gives those answers
                body_next = body[pc + 1:pc + 2]
                if result is not True and not (body_next and body_next[0][0] == 'end'):
                    go(after)
            elif cmd == 'compare':
                go(after, st._replace(last=('compare', args)))
            elif re.match(r'(goto|call)_if', cmd):
                call = cmd.startswith('call')
                suffix = cmd.split('_if', 1)[1].lstrip('_')
                target = args[-1]
                result, yes, no = None, st, st
                if suffix in ('set', 'unset'):
                    var, want = args[0], '1' if suffix == 'set' else '0'
                    result = decide(st, var, 'eq', want)
                    yes, no = assume(st, var, want), assume(st, var, '1' if want == '0' else '0')
                elif suffix in ('eq', 'ne', 'lt', 'gt', 'le', 'ge'):
                    if len(args) == 3:
                        var, value = args[0], args[1]
                    elif previous and previous[0] == 'compare':
                        var, value = previous[1][0], previous[1][1]
                    else:
                        var = value = None
                    if var:
                        result = decide(st, var, suffix, value)
                        flip = None
                        if dict(st.vals).get(var) == 'BOOL' and number(value) in (0, 1):
                            flip = str(1 - number(value))
                        if suffix == 'eq':
                            yes = assume(st, var, value)
                            no = assume(st, var, flip) if flip else st
                        elif suffix == 'ne':
                            no = assume(st, var, value)
                            yes = assume(st, var, flip) if flip else st
                    no = no._replace(last=(cmd, args))
                if result is not False:
                    jump(target, yes, call)
                # `goto_if_eq X, A` / `goto_if_eq X, B` / `end`: Emerald's tests cover every answer
                covered = (not call and previous and previous[0].startswith('goto_if')
                           and len(args) == len(previous[1]) and args[:-2] == previous[1][:-2]
                           and body[pc + 1:pc + 2] and body[pc + 1][0] == 'end')
                if result is not True and not covered:
                    go(after, no)
            elif cmd in ('setvar', 'copyvar', 'setorcopyvar'):
                value = args[1] if number(args[1]) is not None or not args[1].startswith('VAR_') \
                    else dict(st.vals).get(args[1])
                if cmd != 'setvar' and args[1].startswith('VAR_'):
                    value = dict(st.vals).get(args[1])
                go(after, assume(st, args[0], value))
            elif cmd in ('addvar', 'subvar'):
                old = number(dict(st.vals).get(args[0], '?'))
                step = number(args[1])
                if old is not None and step is not None:
                    value = str(old + step if cmd == 'addvar' else old - step)
                else:
                    value = 'CHANGED'
                go(after, assume(st, args[0], value))
            elif cmd == 'specialvar':
                go(after, assume(st, args[0], None))
            elif cmd in ('setflag', 'clearflag'):
                go(after, assume(st, args[0], '1' if cmd == 'setflag' else '0'))
            elif cmd == 'yesnobox':
                go(after, assume(st, 'VAR_RESULT', 'BOOL'))
            elif cmd in ('multichoice', 'multichoicedefault', 'multichoicegrid', 'random',
                         'checkitem', 'checkmoney', 'giveitem', 'finditem', 'givemon', 'checkflag',
                         'checkpartymove', 'getpartysize', 'checkitemspace', 'checkcoins'):
                go(after, assume(st, 'VAR_RESULT', None))
            elif cmd == 'msgbox':
                kind = args[1] if len(args) > 1 else 'MSGBOX_DEFAULT'
                if immediate:
                    self.notes.add(('e', 'msgbox in a script that runs immediately', st.trail))
                if kind in ('MSGBOX_NPC', 'MSGBOX_SIGN', 'MSGBOX_AUTOCLOSE'):
                    st = st._replace(locked=False, cleared=True)
                if kind == 'MSGBOX_YESNO':
                    st = assume(st, 'VAR_RESULT', 'BOOL')
                go(after, st)
            elif cmd in ('lock', 'lockall', 'lockfortrainer'):
                go(after, st._replace(locked=True, cleared=True))
            elif cmd in ('release', 'releaseall'):
                go(after, st._replace(locked=False, cleared=True))
            elif cmd.startswith('warp'):
                if st.paused:
                    self.notes.add(('c', 'warps while the music is paused', st.trail))
                go(after, st._replace(locked=False, cleared=True, moved=True, warped=True, faded=False))
            elif cmd == 'applymovement' and args[0] in PLAYER_IDS:
                go(after, st._replace(cleared=True, moved=True))
            elif cmd.startswith('trainerbattle'):
                fought = st._replace(cleared=True, faded=False, paused=False)
                if cmd in ('trainerbattle_single', 'trainerbattle_double'):
                    index = 3 if cmd == 'trainerbattle_single' else 4
                    go(after, st._replace(locked=True, cleared=True))     # already beaten
                    if len(args) > index and args[index] not in ('FALSE', 'NO_MUSIC'):
                        jump(args[index], fought._replace(locked=True), False)
                    else:
                        yield fought._replace(locked=False)
                elif cmd.startswith('trainerbattle_rematch'):
                    go(after)
                    yield fought._replace(locked=False)
                else:
                    go(after, fought)
            elif cmd in ('dotrainerbattle', 'dowildbattle'):
                go(after, st._replace(locked=False, cleared=True, faded=False, paused=False))
            elif cmd in ('fadescreen', 'fadescreenspeed', 'fadescreenswapbuffers'):
                if args[0].startswith('FADE_TO'):
                    st = st._replace(faded=True)
                else:
                    st = st._replace(faded=False)
                go(after, st)
            elif cmd == 'fadeoutbgm':
                go(after, st._replace(paused=True))
            elif cmd in ('playbgm', 'fadenewbgm', 'fadeinbgm'):
                go(after, st._replace(paused=False))
            elif cmd == 'special' and args[0] in SPECIALS_THAT_LEAVE:
                go(after, st._replace(locked=False, cleared=True, warped=True, faded=False, paused=False))
            elif (cmd in ('special', 'specialvar') and previous
                  and previous[0].startswith(('fadescreen', 'closemessage'))):
                if cmd == 'specialvar':
                    st = assume(st, args[0], None)
                go(after, st._replace(faded=False))      # the screen it opens fades back in
            elif cmd in ('special', 'specialvar') and args[-1] in self.signals:
                if cmd == 'specialvar':
                    st = assume(st, args[0], None)
                # a special that opens a screen comes back with the field faded in
                go(after, st._replace(faded=False))
            elif cmd in ('showcontestpainting', 'playslotmachine', 'choosecontestmon'):
                go(after, st._replace(faded=False))      # these screens fade back in by themselves
            elif cmd == 'waitstate':
                if immediate:
                    self.notes.add(('e', 'waitstate in a script that runs immediately', st.trail))
                elif (previous and not self.resumes(previous) and '_' not in previous[0]
                      and not (previous[0] == 'special' and previous[1][0] in SPECIALS_THAT_LEAVE)):
                    self.notes.add(('e', 'waitstate after "%s %s" at %s' % (previous[0], ', '.join(previous[1]), lab),
                                    st.trail))
                # whatever took over (a screen, a warp) fades back in when it returns
                go(after, st._replace(faded=False))
            elif cmd in ('waitmessage', 'waitbuttonpress') and immediate:
                self.notes.add(('e', cmd + ' in a script that runs immediately', st.trail))
                go(after, st)
            elif cmd == 'removeobject':
                if len(args) == 1 and not args[0].startswith('VAR_'):
                    go(after, st._replace(removed=st.removed | {args[0]}))
                else:
                    go(after, st)
            elif cmd == 'addobject':
                go(after, st._replace(removed=st.removed - {args[0]}))
            elif cmd == 'setobjectxyperm':
                perm = dict(st.perm)
                x, y = number(args[1]), number(args[2])
                if x is not None and y is not None:
                    perm[args[0]] = (x, y)
                go(after, st._replace(perm=tuple(sorted(perm.items()))))
            elif cmd == 'setmetatile':
                x, y = number(args[0]), number(args[1])
                if x is not None and y is not None:
                    tiles = dict(st.tiles)
                    tiles[(x, y)] = args[3] in ('TRUE', '1')
                    st = st._replace(tiles=tuple(sorted(tiles.items())))
                go(after, st)
            else:
                go(after, st)

    def resumes(self, previous):
        cmd, args = previous
        if cmd == 'special':
            return args[0] in self.signals
        if cmd == 'specialvar':
            return args[1] in self.signals
        if cmd.startswith('warp') or cmd.startswith('trainerbattle'):
            return True
        return cmd in ('callnative', 'dofieldeffect', 'dowildbattle', 'dotrainerbattle', 'waitfieldeffect',
                       'playslotmachine', 'showcontestresults', 'contestlinktransfer', 'choosecontestmon',
                       'startcontest', 'showcontestpainting', 'pokemart', 'pokemartdecoration',
                       'pokemartdecoration2', 'showelevmenu', 'fadescreen', 'return', 'call', 'goto',
                       'call_if_eq', 'call_if_set', 'call_if_unset', 'call_if_ne', 'compare', 'setvar',
                       'closemessage')


def waitstate_specials(labels):
    found = set()
    for body in labels.values():
        for (cmd, args), (nxt, _) in zip(body, body[1:]):
            if nxt == 'waitstate' and cmd in ('special', 'specialvar'):
                found.add(args[-1])
    return found


# ---------------------------------------------------------------- entry points

Entry = collections.namedtuple('Entry', 'map kind label var value')


def entries(maps, scripts):
    for name, m in maps.items():
        for kind, key in (('object', 'object_events'), ('sign', 'bg_events')):
            for ev in m.data.get(key) or []:
                label = ev.get('script')
                if label and label not in ('0x0', 'NULL', '0'):
                    yield Entry(name, kind, label, None, None)
        for ev in m.data.get('coord_events') or []:
            if ev.get('type') != 'trigger' or ev.get('script') in (None, '0x0', 'NULL', '0'):
                continue
            var = ev.get('var')
            immediate = var in (None, '0', 'TRIGGER_RUN_IMMEDIATELY')
            yield Entry(name, 'immediate' if immediate else 'coord', ev['script'],
                        None if immediate else var, None if immediate else str(ev.get('var_value')))
        for cmd, args in scripts.labels.get(name + '_MapScripts', []):
            if cmd != 'map_script':
                continue
            if args[0] in ('MAP_SCRIPT_ON_FRAME_TABLE', 'MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE'):
                kind = 'frame' if 'FRAME' in args[0] else 'immediate'
                table = scripts.labels.get(args[1], [])
                for tcmd, targs in table:
                    if tcmd == 'map_script_2':
                        yield Entry(name, kind, targs[2], targs[0], targs[1])
            else:
                yield Entry(name, 'immediate', args[1], None, None)


def flags_set_on_load(scripts, name):
    """Flags the map's transition or load script (or what they call) sets."""
    todo, done, flags = [], set(), set()
    for cmd, args in scripts.labels.get(name + '_MapScripts', []):
        if cmd == 'map_script' and args[0] in ('MAP_SCRIPT_ON_TRANSITION', 'MAP_SCRIPT_ON_LOAD'):
            todo.append(args[1])
    while todo:
        label = todo.pop()
        if label in done or label not in scripts.labels:
            continue
        done.add(label)
        for cmd, args in scripts.labels[label]:
            if cmd == 'setflag':
                flags.add(args[0])
            elif cmd in ('goto', 'call') or re.match(r'(goto|call)_if', cmd):
                todo.append(args[-1])
    return flags


Finding = collections.namedtuple('Finding', 'kind map entry label detail trail')


def check_end(m, entry, st, entry_flags):
    if entry.kind == 'immediate':
        return
    if st.locked and not st.warped:
        yield 'a', 'ends still locked'
    if entry.kind in ('coord', 'frame'):
        now = dict(st.vals).get(entry.var)
        same = now is not None and (now == entry.value or (number(now) is not None and number(now) == number(entry.value)))
        if same and not st.warped and (entry.kind == 'frame' or not (st.cleared or st.moved)):
            yield 'b', '%s stays %s' % (entry.var, entry.value)
    if st.faded and not st.warped:
        yield 'c', 'ends on a black screen'
    if st.paused and not st.warped:
        yield 'c', 'ends with the music paused'
    for local in st.removed:
        obj = m.ids.get(local)
        if not obj or any(g in obj.get('graphics_id', '') for g in FIELD_MOVE_GFX):
            continue
        flag = str(obj.get('flag', '0'))
        home = (obj['x'], obj['y'])
        if flag in ('0', ''):
            # back as soon as the camera moves, wherever the script last put it, and on every load
            places = {dict(st.perm).get(local, home), home}
        elif flag.startswith('FLAG_TEMP') and flag not in entry_flags:
            places = {home}       # temp flags are cleared by the next map load
        else:
            continue
        for pos in places:
            if pos in m.warps or m.cuts([pos]):
                yield 'd', '%s (flag %s) comes back at %d,%d and blocks the way' % (local, flag, pos[0], pos[1])
    if st.tiles:
        blocked = [p for p, solid in st.tiles if solid and p not in m.warps]
        opened = [p for p, solid in st.tiles if not solid]
        if blocked and m.cuts(blocked, opened):
            yield 'g', 'setmetatile cuts warps apart: %s' % ' '.join('%d,%d' % p for p in blocked[:6])


def scan(maps, scripts, signals):
    walker = Walker(scripts, signals)
    walker.truncated = set()
    found, load_flags = {}, {}

    def add(kind, entry, detail, trail):
        key = (kind, entry.map, entry.label, detail)
        if key not in found or len(trail) < len(found[key].trail):
            found[key] = Finding(kind, entry.map, entry.kind, entry.label, detail, trail)

    for entry in entries(maps, scripts):
        m = maps[entry.map]
        vals = ((entry.var, entry.value),) if entry.var else ()
        flags = load_flags.setdefault(entry.map, flags_set_on_load(scripts, entry.map))
        start = State(False, False, False, False, False, False, vals, (), frozenset(), (), frozenset(), None)
        ends = list(walker.walk(entry.label, start, entry.kind == 'immediate'))
        if walker.overflowed:
            # too many combinations of known flags: walk it again tracking only the trigger var
            global TRACK_ONLY
            TRACK_ONLY = entry.var or ''
            notes = walker.notes
            ends += walker.walk(entry.label, start, entry.kind == 'immediate')
            walker.notes |= notes
            TRACK_ONLY = None
            if walker.overflowed:
                walker.truncated.add(entry.label)
        for st in ends:
            for kind, detail in check_end(m, entry, st, flags):
                add(kind, entry, detail, st.trail)
        for kind, detail, trail in walker.notes:
            add(kind, entry, detail, trail)
    for name, m in maps.items():
        path = 'data/maps/%s/scripts.inc' % name
        if not os.path.exists(os.path.join(ROOT, path)):
            continue
        text = scripts.text.get(path) or read(path)
        if 'map callback not ported: MAPCALLBACK_TILES' not in text or 'MAP_SCRIPT_ON_LOAD' in text:
            continue
        if m.layout and len(m.groups()) > 1:
            add('f', Entry(name, 'map', name, None, None), 'warps cut off and Crystal\'s tile callback not ported',
                frozenset())
    if walker.truncated:
        print('warning: not all paths followed (over %d states): %s' % (MAX_STATES, ', '.join(sorted(walker.truncated))),
              file=sys.stderr)
    return list(found.values())


def is_original(finding, scripts, orig):
    labels, _ = orig
    if finding.kind == 'f':
        return False
    return all(scripts.labels.get(lab) == labels.get(lab) for lab in finding.trail)


def show(f):
    return '%s  %-28s %-9s %-55s %s' % (f.kind, f.map, f.entry, f.label, f.detail)


# The unfixed form of the four bugs the Johto playthrough found: (fix commit, map, kind, word in the finding)
PAST_BUGS = [
    ('f5a1da4fe', 'TeamRocketBaseB1F', 'b', 'SecurityCamera'),
    ('2d8bb9a15', 'RadioTower5F', 'd', 'DIRECTOR'),
    ('738cb9c2d', 'BurnedTowerB1F', 'c', 'music'),
    ('3886373cd', 'GoldenrodDeptStoreB1F', 'f', 'cut off'),
]


def self_check(maps, orig):
    signals = waitstate_specials(orig[0]) | SPECIAL_SIGNALS
    failed = 0
    for rev, name, kind, word in PAST_BUGS:
        path = 'data/maps/%s/scripts.inc' % name
        old = Scripts({path: git('show', '%s^:%s' % (rev, path)).decode()})
        new = Scripts()

        def hits(scripts):
            return [f for f in scan({name: maps[name]}, scripts, signals)
                    if f.kind == kind and (word in f.label or word in f.detail)]

        before, after = hits(old), hits(new)
        ok = before and not after
        failed += not ok
        print('%s  %s %s unfixed: %d finding(s), fixed: %d' % ('ok  ' if ok else 'FAIL', name, kind,
                                                               len(before), len(after)))
    scripts = Scripts()
    originals = [f for f in scan(maps, scripts, signals) if is_original(f, scripts, orig)]
    extra = [f for f in originals if not accepted(f)]
    failed += bool(extra)
    print('%s  Emerald\'s own scripts: %d finding(s), %d accepted' % ('FAIL' if extra else 'ok  ', len(originals),
                                                                   len(originals) - len(extra)))
    for f in sorted(extra):
        print('     ' + show(f))
    return 1 if failed else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--kind')
    ap.add_argument('--self-check', action='store_true')
    args = ap.parse_args()
    maps = load_maps()
    orig = original_labels()
    if args.self_check:
        sys.exit(self_check(maps, orig))
    scripts = Scripts()
    findings = scan(maps, scripts, waitstate_specials(orig[0]) | SPECIAL_SIGNALS)
    shown = []
    for f in findings:
        if args.kind and f.kind != args.kind:
            continue
        if not args.all and (is_original(f, scripts, orig) or accepted(f)):
            continue
        shown.append(f)
    for f in sorted(shown):
        print(show(f))
    print('%d finding(s): %s' % (len(shown), dict(sorted(collections.Counter(f.kind for f in shown).items()))))


if __name__ == '__main__':
    main()
