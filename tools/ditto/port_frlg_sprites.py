#!/usr/bin/env python3
"""Port FireRed's overworld (object event) sprites into this repo.

    python3 tools/ditto/port_frlg_sprites.py <pokefirered checkout>

For every FireRed OBJ_EVENT_GFX_* this decides whether Emerald already has the
same sprite (reuse its id) or whether FireRed's sprite has to be ported. Ported
sprites become OBJ_EVENT_GFX_KANTO_* ids, numbered after Emerald's own:

- PNGs are copied to graphics/object_events/pics/kanto/, palettes to
  graphics/object_events/palettes/kanto/.
- Graphics, pic tables, graphics infos, the pointer table, palette tags and the
  palette table get blocks marked `ditto:kanto_*`, rewritten on every run. Do not
  edit inside them.
- tools/ditto/frlg_gfx_map.py is rewritten with the FireRed -> Ditto mapping of
  graphics ids and movement types, for the tools that import FireRed's maps.

Re-running is safe. Ids are assigned in FireRed's order, so they stay stable as
long as the FireRed checkout does not change.
"""
import json
import os
import re
import shutil
import sys

from PIL import Image

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))

# FireRed ids whose Emerald counterpart must be used because the engine keys
# behaviour off the id (Strength, Rock Smash, Cut, item balls), whatever they
# look like.
FORCED_REUSE = {
    'OBJ_EVENT_GFX_ITEM_BALL': 'OBJ_EVENT_GFX_ITEM_BALL',
    'OBJ_EVENT_GFX_CUT_TREE': 'OBJ_EVENT_GFX_CUTTABLE_TREE',
    'OBJ_EVENT_GFX_ROCK_SMASH_ROCK': 'OBJ_EVENT_GFX_BREAKABLE_ROCK',
    'OBJ_EVENT_GFX_PUSHABLE_BOULDER': 'OBJ_EVENT_GFX_PUSHABLE_BOULDER',
}

# FireRed ids that are the player's own avatar states. The player is Emerald's
# Brendan or May everywhere, so these are not ported. As NPCs, FireRed's Red and
# Leaf map to Emerald's OBJ_EVENT_GFX_RED / OBJ_EVENT_GFX_LEAF.
PLAYER_STATES = {
    'OBJ_EVENT_GFX_RED_NORMAL': 'OBJ_EVENT_GFX_RED',
    'OBJ_EVENT_GFX_GREEN_NORMAL': 'OBJ_EVENT_GFX_LEAF',
    'OBJ_EVENT_GFX_RED_BIKE': None,
    'OBJ_EVENT_GFX_RED_SURF': None,
    'OBJ_EVENT_GFX_RED_FIELD_MOVE': None,
    'OBJ_EVENT_GFX_RED_FISH': None,
    'OBJ_EVENT_GFX_RED_VS_SEEKER': None,
    'OBJ_EVENT_GFX_RED_VS_SEEKER_BIKE': None,
    'OBJ_EVENT_GFX_GREEN_BIKE': None,
    'OBJ_EVENT_GFX_GREEN_SURF': None,
    'OBJ_EVENT_GFX_GREEN_FIELD_MOVE': None,
    'OBJ_EVENT_GFX_GREEN_FISH': None,
    'OBJ_EVENT_GFX_GREEN_VS_SEEKER': None,
    'OBJ_EVENT_GFX_GREEN_VS_SEEKER_BIKE': None,
}

# FireRed movement types whose Emerald name differs (same behaviour), or which
# Emerald lacks (closest behaviour).
MOVEMENT_RENAMES = {
    # FireRed's WALK_IN_PLACE_FAST uses MOVEMENT_ACTION_WALK_IN_PLACE_FAST: Emerald's JOG_IN_PLACE.
    'MOVEMENT_TYPE_WALK_IN_PLACE_FAST_DOWN': 'MOVEMENT_TYPE_JOG_IN_PLACE_DOWN',
    'MOVEMENT_TYPE_WALK_IN_PLACE_FAST_UP': 'MOVEMENT_TYPE_JOG_IN_PLACE_UP',
    'MOVEMENT_TYPE_WALK_IN_PLACE_FAST_LEFT': 'MOVEMENT_TYPE_JOG_IN_PLACE_LEFT',
    'MOVEMENT_TYPE_WALK_IN_PLACE_FAST_RIGHT': 'MOVEMENT_TYPE_JOG_IN_PLACE_RIGHT',
    # FireRed's JOG_IN_PLACE uses WALK_IN_PLACE_FASTER: Emerald's RUN_IN_PLACE.
    'MOVEMENT_TYPE_JOG_IN_PLACE_DOWN': 'MOVEMENT_TYPE_RUN_IN_PLACE_DOWN',
    'MOVEMENT_TYPE_JOG_IN_PLACE_UP': 'MOVEMENT_TYPE_RUN_IN_PLACE_UP',
    'MOVEMENT_TYPE_JOG_IN_PLACE_LEFT': 'MOVEMENT_TYPE_RUN_IN_PLACE_LEFT',
    'MOVEMENT_TYPE_JOG_IN_PLACE_RIGHT': 'MOVEMENT_TYPE_RUN_IN_PLACE_RIGHT',
    # Not in Emerald. Used once on mainland Kanto (Fuchsia City); walks at normal speed here.
    'MOVEMENT_TYPE_WANDER_AROUND_SLOWER': 'MOVEMENT_TYPE_WANDER_AROUND',
    # Not in Emerald, and not used by any FireRed map (Trainer Tower scripts only).
    'MOVEMENT_TYPE_RAISE_HAND_AND_STOP': 'MOVEMENT_TYPE_FACE_DOWN',
    'MOVEMENT_TYPE_RAISE_HAND_AND_JUMP': 'MOVEMENT_TYPE_FACE_DOWN',
    'MOVEMENT_TYPE_RAISE_HAND_AND_SWIM': 'MOVEMENT_TYPE_FACE_DOWN',
}

ANIMS = {
    'sAnimTable_Standard': 'sAnimTable_Standard',
    'sAnimTable_Inanimate': 'sAnimTable_Inanimate',
    'sAnimTable_Nurse': 'sAnimTable_Nurse',
    'sAnimTable_HoOh': 'sAnimTable_HoOh',
    'sAnimTable_CutTree': 'sAnimTable_CuttableTree',
    'sAnimTable_RockSmashRock': 'sAnimTable_BreakableRock',
    'sAnimTable_QuintyPlump': 'sAnimTable_QuintyPlump',
}
SUBSPRITES = {
    'gObjectEventSpriteOamTables_16x16': 'sOamTables_16x16',
    'gObjectEventSpriteOamTables_16x32': 'sOamTables_16x32',
    'gObjectEventSpriteOamTables_32x32': 'sOamTables_32x32',
    'gObjectEventSpriteOamTables_64x64': 'sOamTables_64x64',
    'gObjectEventSpriteOamTables_128x64': 'sOamTables_Kanto128x64',
    'NULL': 'NULL',
}
PAL_TAG_BASE = 0x1140

# ----------------------------------------------------------------------------
# Parsing pret-style data files


def parse_infos(path):
    out = {}
    for m in re.finditer(r'const struct ObjectEventGraphicsInfo (gObjectEventGraphicsInfo_\w+) = \{(.*?)\};',
                         open(path).read(), re.S):
        out[m.group(1)] = {f.group(1): f.group(2).strip()
                           for f in re.finditer(r'\.(\w+)\s*=\s*([^,\n]+),', m.group(2))}
    return out


def parse_ptrs(path):
    s = open(path).read()
    s = s[s.index('gObjectEventGraphicsInfoPointers'):]
    s = s[:s.index('\n};')]
    return dict(re.findall(r'\[(OBJ_EVENT_GFX_\w+)\]\s*=\s*&(gObjectEventGraphicsInfo_\w+)', s))


def parse_pics(path):
    out = {}
    for m in re.finditer(r'static const struct SpriteFrameImage (sPicTable_\w+)\[\] = \{(.*?)\};',
                         open(path).read(), re.S):
        frames = []
        for f in re.finditer(r'overworld_frame\((\w+),\s*(\d+),\s*(\d+),\s*(\d+)\)|obj_frame_tiles\((\w+)\)', m.group(2)):
            if f.group(1):
                frames.append((f.group(1), int(f.group(2)), int(f.group(3)), int(f.group(4))))
            else:
                frames.append((f.group(5), None, None, None))
        out[m.group(1)] = frames
    return out


def parse_gfx(path):
    """symbol -> (file path relative to repo, gbagfx args)"""
    out = {}
    for m in re.finditer(r'const u(?:8|16|32) (g\w+)\[\]\s*=\s*INC(?:BIN|GFX)_U(?:8|16|32)\("([^"]+)"(?:,\s*"([^"]*)")?(?:,\s*"([^"]*)")?\);',
                         open(path).read()):
        out[m.group(1)] = (m.group(2), m.group(4) or '')
    return out


def parse_rules(path):
    """FireRed's spritesheet_rules.mk: png path -> gbagfx args"""
    out = {}
    s = open(path).read()
    s = s.replace('$(OBJEVENTGFXDIR)', 'graphics/object_events/pics').replace('$(FLDEFFGFXDIR)', 'graphics/field_effects/pics')
    for m in re.finditer(r'^(\S+)\.4bpp: %\.4bpp: %\.png\n\t\$\(GFX\) \$< \$@ (.*)$', s, re.M):
        out[m.group(1) + '.png'] = m.group(2).strip()
    return out


def parse_pal_tags(path):
    s = open(path).read()
    tags = dict(re.findall(r'#define (OBJ_EVENT_PAL_TAG_\w+)\s+(0x[0-9A-Fa-f]+)', s))
    body = s[s.index('sObjectEventSpritePalettes[] = {'):]
    body = body[:body.index('};')]
    pals = {t: p for p, t in re.findall(r'\{(gObjectEventPal_\w+),\s*(OBJ_EVENT_PAL_TAG_\w+)\}', body)}
    return tags, pals


def read_jasc(path):
    lines = open(path).read().split()
    n = int(lines[2])
    vals = list(map(int, lines[3:3 + n * 3]))
    return [tuple(v >> 3 for v in vals[i:i + 3]) for i in range(0, len(vals), 3)]

# ----------------------------------------------------------------------------
# Comparing sprites


_png_cache = {}


def png_tiles(path, args):
    """The 8x8 tiles of a PNG in the order gbagfx writes them."""
    key = (path, args)
    if key in _png_cache:
        return _png_cache[key]
    im = Image.open(path)
    w, h = im.size
    px = im.tobytes() if im.mode == 'P' else im.convert('P').tobytes()
    mw = int(re.search(r'-mwidth (\d+)', args).group(1)) if '-mwidth' in args else 1
    mh = int(re.search(r'-mheight (\d+)', args).group(1)) if '-mheight' in args else 1
    tiles = []
    for my in range(h // 8 // mh):
        for mx in range(w // 8 // mw):
            for ty in range(mh):
                for tx in range(mw):
                    x0, y0 = (mx * mw + tx) * 8, (my * mh + ty) * 8
                    tiles.append(bytes(px[(y0 + r) * w + x0:(y0 + r) * w + x0 + 8][c] for r in range(8) for c in range(8)))
    _png_cache[key] = tiles
    return tiles


def frame_data(repo, pics, gfx, rules, pic_table):
    frames = []
    for sym, fw, fh, idx in pics.get(pic_table, []):
        path, args = gfx[sym]
        png = path.replace('.4bpp', '.png')
        if not args:
            args = rules.get(png, '') if rules is not None else ''
        tiles = png_tiles(os.path.join(repo, png), args)
        if fw is None:
            frames.append(tuple(tiles))
        else:
            n = fw * fh
            frames.append(tuple(tiles[idx * n:(idx + 1) * n]))
    return tuple(frames)

# ----------------------------------------------------------------------------
# Writing marked blocks


def replace_block(path, name, body, comment='//'):
    s = open(path).read()
    begin = f'{comment} ditto:{name} begin'
    end = f'{comment} ditto:{name} end'
    i = s.index(begin)
    i = s.index('\n', i) + 1
    j = s.index(end)
    s = s[:i] + body + s[j:]
    open(path, 'w').write(s)


def ensure_block(path, name, where, comment='//'):
    """Adds an empty marked block if missing. where(s) -> insertion index."""
    s = open(path).read()
    if f'ditto:{name} begin' in s:
        return
    i = where(s)
    block = f'{comment} ditto:{name} begin (generated by tools/ditto/port_frlg_sprites.py; do not edit by hand)\n{comment} ditto:{name} end\n'
    s = s[:i] + block + s[i:]
    open(path, 'w').write(s)


def camel(name):
    return ''.join(p.capitalize() for p in name.lower().split('_'))


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    fr = os.path.abspath(sys.argv[1])
    os.chdir(ROOT)

    # FireRed
    fr_consts = {k: int(v) for k, v in re.findall(r'#define (OBJ_EVENT_GFX_\w+)\s+(\d+)\b',
                                                  open(f'{fr}/include/constants/event_objects.h').read())}
    fr_ptrs = parse_ptrs(f'{fr}/src/data/object_events/object_event_graphics_info_pointers.h')
    fr_infos = parse_infos(f'{fr}/src/data/object_events/object_event_graphics_info.h')
    fr_pics = parse_pics(f'{fr}/src/data/object_events/object_event_pic_tables.h')
    fr_gfx = parse_gfx(f'{fr}/src/data/object_events/object_event_graphics.h')
    fr_rules = parse_rules(f'{fr}/spritesheet_rules.mk')
    fr_tags, fr_pals = parse_pal_tags(f'{fr}/src/event_object_movement.c')

    # Emerald (this repo), without our own generated blocks
    em_infos = {k: v for k, v in parse_infos('src/data/object_events/object_event_graphics_info.h').items()
                if not k.startswith('gObjectEventGraphicsInfo_Kanto')}
    em_ptrs = {k: v for k, v in parse_ptrs('src/data/object_events/object_event_graphics_info_pointers.h').items()
               if not k.startswith('OBJ_EVENT_GFX_KANTO_')}
    em_pics = parse_pics('src/data/object_events/object_event_pic_tables.h')
    em_gfx = parse_gfx('src/data/object_events/object_event_graphics.h')
    em_tags, em_pals = parse_pal_tags('src/event_object_movement.c')

    def em_palette(tag):
        sym = em_pals.get(tag)
        if not sym or sym not in em_gfx:
            return None
        return read_jasc(em_gfx[sym][0].replace('.gbapal', '.pal'))

    def fr_palette(tag):
        sym = fr_pals.get(tag)
        return read_jasc(f'{fr}/' + fr_gfx[sym][0].replace('.gbapal', '.pal'))

    em_fingerprints = {}
    for gid, info in em_ptrs.items():
        d = em_infos.get(info)
        if not d or d['images'] not in em_pics:
            continue
        try:
            fp = frame_data(ROOT, em_pics, em_gfx, None, d['images'])
        except (KeyError, FileNotFoundError):
            continue
        em_fingerprints.setdefault((d['width'], d['height'], fp), []).append((gid, d['paletteTag']))

    fr_order = sorted(fr_ptrs, key=lambda k: fr_consts[k])
    mapping = {}
    ported = []
    for gid in fr_order:
        if gid in FORCED_REUSE:
            mapping[gid] = (FORCED_REUSE[gid], 'reused (engine behaviour)')
            continue
        if gid in PLAYER_STATES:
            if PLAYER_STATES[gid]:
                mapping[gid] = (PLAYER_STATES[gid], "reused (Emerald's copy of FireRed's player as an NPC)")
            else:
                mapping[gid] = (None, 'not ported: player avatar state')
            continue
        d = fr_infos[fr_ptrs[gid]]
        fp = frame_data(fr, fr_pics, fr_gfx, fr_rules, d['images'])
        same = None
        for egid, etag in em_fingerprints.get((d['width'], d['height'], fp), []):
            if em_palette(etag) == fr_palette(d['paletteTag']):
                same = egid
                break
        if same:
            mapping[gid] = (same, 'reused (identical sprite and palette)')
            continue
        ported.append(gid)

    # Infos can be shared by several FireRed ids; port each info once.
    infos_to_port = []
    for gid in ported:
        if fr_ptrs[gid] not in infos_to_port:
            infos_to_port.append(fr_ptrs[gid])
    pic_tables = []
    for info in infos_to_port:
        if fr_infos[info]['images'] not in pic_tables:
            pic_tables.append(fr_infos[info]['images'])
    pic_syms = []
    for t in pic_tables:
        for sym, *_ in fr_pics[t]:
            if sym not in pic_syms:
                pic_syms.append(sym)
    pal_tags = []
    for info in infos_to_port:
        t = fr_infos[info]['paletteTag']
        if t not in pal_tags:
            pal_tags.append(t)
    # Reflection palettes of FireRed's NPC palettes, for the NPC palette pool.
    refl = {}
    for t in list(pal_tags):
        rt = t + '_REFLECTION'
        if rt in fr_pals:
            refl[t] = rt
            if rt not in pal_tags:
                pal_tags.append(rt)

    def kname(sym, prefix):
        return prefix + 'Kanto' + sym[len(prefix):]

    def ktag(tag):
        return 'OBJ_EVENT_PAL_TAG_KANTO_' + tag[len('OBJ_EVENT_PAL_TAG_'):]

    # ---- copy graphics
    copied = set()
    graphics_lines = []
    for sym in pic_syms:
        path, args = fr_gfx[sym]
        png = path.replace('.4bpp', '.png')
        if not args:
            args = fr_rules.get(png, '')
        dst = png.replace('graphics/object_events/pics/', 'graphics/object_events/pics/kanto/')
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(f'{fr}/{png}', dst)
        copied.add(dst)
        extra = f', "{args}"' if args else ''
        graphics_lines.append(f'const u32 {kname(sym, "gObjectEventPic_")}[] = INCGFX_U32("{dst}", ".4bpp"{extra});\n')
    for tag in pal_tags:
        sym = fr_pals[tag]
        src = fr_gfx[sym][0].replace('.gbapal', '.pal')
        dst = src.replace('graphics/object_events/palettes/', 'graphics/object_events/palettes/kanto/')
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(f'{fr}/{src}', dst)
        copied.add(dst)
        graphics_lines.append(f'const u16 {kname(sym, "gObjectEventPal_")}[] = INCGFX_U16("{dst}", ".gbapal");\n')
    # Remove files a previous run copied that are no longer used.
    for base in ('graphics/object_events/pics/kanto', 'graphics/object_events/palettes/kanto'):
        for dirpath, _, files in os.walk(base):
            for f in files:
                p = os.path.join(dirpath, f)
                if p not in copied:
                    os.remove(p)

    # ---- pic tables
    pic_lines = []
    for t in pic_tables:
        pic_lines.append(f'static const struct SpriteFrameImage {kname(t, "sPicTable_")}[] = {{\n')
        for sym, fw, fh, idx in fr_pics[t]:
            if fw is None:
                pic_lines.append(f'    obj_frame_tiles({kname(sym, "gObjectEventPic_")}),\n')
            else:
                pic_lines.append(f'    overworld_frame({kname(sym, "gObjectEventPic_")}, {fw}, {fh}, {idx}),\n')
        pic_lines.append('};\n\n')

    # ---- graphics infos
    info_lines = []
    for info in infos_to_port:
        d = dict(fr_infos[info])
        d['paletteTag'] = ktag(d['paletteTag'])
        if d['reflectionPaletteTag'] not in ('OBJ_EVENT_PAL_TAG_NONE', 'OBJ_EVENT_PAL_TAG_BRIDGE_REFLECTION'):
            d['reflectionPaletteTag'] = ktag(d['reflectionPaletteTag'])
        d['subspriteTables'] = SUBSPRITES[d['subspriteTables']]
        if d['anims'] not in ANIMS:
            sys.exit(f'{info}: no Emerald anim table for {d["anims"]}')
        d['anims'] = ANIMS[d['anims']]
        d['images'] = kname(d['images'], 'sPicTable_')
        info_lines.append(f'const struct ObjectEventGraphicsInfo {kname(info, "gObjectEventGraphicsInfo_")} = {{\n')
        for k, v in d.items():
            info_lines.append(f'    .{k} = {v},\n')
        info_lines.append('};\n\n')

    # ---- ids
    first = 239
    kanto_ids = {}
    id_lines = []
    for n, gid in enumerate(ported):
        kid = 'OBJ_EVENT_GFX_KANTO_' + gid[len('OBJ_EVENT_GFX_'):]
        kanto_ids[gid] = kid
        mapping[gid] = (kid, 'ported')
        id_lines.append(f'#define {kid:<45} {first + n}\n')
    id_lines.append(f'#define OBJ_EVENT_GFX_KANTO_LAST                       {first + len(ported) - 1}\n')

    ptr_decl = [f'extern const struct ObjectEventGraphicsInfo {kname(i, "gObjectEventGraphicsInfo_")};\n' for i in infos_to_port]
    ptr_entries = [f'    [{kanto_ids[g]}] = &{kname(fr_ptrs[g], "gObjectEventGraphicsInfo_")},\n' for g in ported]

    tag_lines = [f'#define {ktag(t):<45} 0x{PAL_TAG_BASE + n:X}\n' for n, t in enumerate(pal_tags)]
    pal_entries = [f'    {{{kname(fr_pals[t], "gObjectEventPal_") + ",":<40} {ktag(t)}}},\n' for t in pal_tags]
    refl_entries = [f'    {{{ktag(t)}, {ktag(r)}}},\n' for t, r in refl.items()]

    # ---- 128x64 subsprites (S.S. Anne), only if needed
    sub_lines = []
    if any(fr_infos[i]['subspriteTables'] == 'gObjectEventSpriteOamTables_128x64' for i in infos_to_port):
        s = open(f'{fr}/src/data/object_events/object_event_subsprites.h').read()
        for m in re.finditer(r'const struct Subsprite (gObjectEventSpriteOamTable_128x64_\d+)\[\] = \{.*?\n\};\n', s, re.S):
            sub_lines.append('static ' + m.group(0).replace('gObjectEventSpriteOamTable_128x64_', 'sOamTable_Kanto128x64_') + '\n')
        m = re.search(r'const struct SubspriteTable gObjectEventSpriteOamTables_128x64\[\] = \{.*?\n\};\n', s, re.S)
        sub_lines.append('static ' + m.group(0).replace('gObjectEventSpriteOamTable_128x64_', 'sOamTable_Kanto128x64_')
                         .replace('gObjectEventSpriteOamTables_128x64', 'sOamTables_Kanto128x64'))
    oam_lines = []
    em_oams = set(re.findall(r'const struct OamData (gObjectEventBaseOam_\w+)', open('src/data/object_events/base_oam.h').read().split('ditto:kanto_oam')[0]))
    fr_oam_src = open(f'{fr}/src/data/object_events/base_oam.h').read()
    for oam in sorted({fr_infos[i]['oam'].lstrip('&') for i in infos_to_port}):
        if oam not in em_oams:
            m = re.search(r'const struct OamData ' + oam + r' = \{.*?\n\};\n', fr_oam_src, re.S)
            oam_lines.append(m.group(0) + '\n')

    # ---- write blocks
    ensure_block('src/data/object_events/object_event_graphics.h', 'kanto_graphics', len)
    replace_block('src/data/object_events/object_event_graphics.h', 'kanto_graphics', ''.join(graphics_lines))
    ensure_block('src/data/object_events/object_event_pic_tables.h', 'kanto_pic_tables', len)
    replace_block('src/data/object_events/object_event_pic_tables.h', 'kanto_pic_tables', ''.join(pic_lines))
    ensure_block('src/data/object_events/object_event_graphics_info.h', 'kanto_graphics_info', len)
    replace_block('src/data/object_events/object_event_graphics_info.h', 'kanto_graphics_info', ''.join(info_lines))
    ensure_block('src/data/object_events/object_event_subsprites.h', 'kanto_subsprites', len)
    replace_block('src/data/object_events/object_event_subsprites.h', 'kanto_subsprites', ''.join(sub_lines))
    ensure_block('src/data/object_events/base_oam.h', 'kanto_oam', len)
    replace_block('src/data/object_events/base_oam.h', 'kanto_oam', ''.join(oam_lines))
    ptrs = 'src/data/object_events/object_event_graphics_info_pointers.h'
    ensure_block(ptrs, 'kanto_graphics_info_decls', lambda s: s.index('\n\nconst struct ObjectEventGraphicsInfo *const gObjectEventGraphicsInfoPointers') + 1)
    replace_block(ptrs, 'kanto_graphics_info_decls', ''.join(ptr_decl))

    def ptr_end(s):
        i = s.index('gObjectEventGraphicsInfoPointers[NUM_OBJ_EVENT_GFX]')
        return s.index('\n};', i) + 1
    ensure_block(ptrs, 'kanto_graphics_info_pointers', ptr_end)
    replace_block(ptrs, 'kanto_graphics_info_pointers', ''.join(ptr_entries))
    replace_block('include/constants/event_objects.h', 'kanto_gfx', ''.join(id_lines))
    eom = 'src/event_object_movement.c'
    ensure_block(eom, 'kanto_pal_tags', lambda s: s.index('#define OBJ_EVENT_PAL_TAG_NONE'))
    replace_block(eom, 'kanto_pal_tags', ''.join(tag_lines))

    def pal_end(s):
        i = s.index('sObjectEventSpritePalettes[] = {')
        return s.index('#ifdef BUGFIX', i)
    ensure_block(eom, 'kanto_palettes', pal_end)
    replace_block(eom, 'kanto_palettes', ''.join(pal_entries))
    replace_block(eom, 'kanto_reflection_tags', ''.join(refl_entries))

    # ---- mapping file for the map importer
    write_mapping(fr, fr_order, mapping)
    n_reused = sum(1 for g in fr_order if mapping[g][1].startswith('reused'))
    n_none = sum(1 for g in fr_order if mapping[g][0] is None)
    print(f'{len(fr_order)} FireRed graphics ids: {len(ported)} ported as OBJ_EVENT_GFX_KANTO_*, '
          f'{n_reused} reused, {n_none} not ported')
    print(f'{len(infos_to_port)} graphics infos, {len(pic_syms)} pictures, {len(pal_tags)} palettes')


def write_mapping(fr, fr_order, mapping):
    used_main, used_sevii, movement = survey(fr)
    lines = ['"""FireRed -> Project Ditto object event mapping.\n',
             '\n',
             'Generated by tools/ditto/port_frlg_sprites.py from pret/pokefirered; do not edit by hand.\n',
             '\n',
             'GFX maps every FireRed OBJ_EVENT_GFX_* name to the graphics id to use here, or to\n',
             'None where the sprite is not ported (player avatar states, which the player never\n',
             'needs since they are Brendan or May). Invisible FireRed objects use graphics id 0\n',
             "(numeric); keep it. FireRed's OBJ_EVENT_GFX_VAR_n map to the same VAR_n here.\n",
             '\n',
             'MOVEMENT maps FireRed MOVEMENT_TYPE_* names that differ here; any name not listed\n',
             'is the same in both games.\n',
             '\n',
             'USED_MAINLAND / USED_SEVII list the graphics ids and movement types that object\n',
             "events on FireRed's mainland Kanto maps and on its Sevii Island maps use.\n",
             '"""\n\n',
             'GFX = {\n']
    width = max(len(g) for g in fr_order) + 3
    for g in fr_order:
        target, why = mapping[g]
        val = repr(target)
        lines.append(f"    {repr(g) + ':':<{width}} {val + ',':<48} # {why}\n")
    for i in range(16):
        v = f'OBJ_EVENT_GFX_VAR_{i:X}'
        lines.append(f"    {repr(v) + ':':<{width}} {repr(v) + ',':<48} # dynamic\n")
    lines.append('}\n\nMOVEMENT = {\n')
    for k, v in MOVEMENT_RENAMES.items():
        lines.append(f'    {k!r}: {v!r},\n')
    lines.append('}\n\n')
    lines.append('USED_MAINLAND = {\n')
    lines.append('    "graphics": ' + json.dumps(sorted(used_main['gfx'])) + ',\n')
    lines.append('    "movement": ' + json.dumps(sorted(movement['main'])) + ',\n}\n\n')
    lines.append('USED_SEVII = {\n')
    lines.append('    "graphics": ' + json.dumps(sorted(used_sevii['gfx'])) + ',\n')
    lines.append('    "movement": ' + json.dumps(sorted(movement['sevii'])) + ',\n}\n\n\n')
    lines.append('def gfx(name):\n')
    lines.append('    """The graphics id to use here for a FireRed graphics_id value."""\n')
    lines.append("    if name in ('0', 0):\n")
    lines.append("        return '0'\n")
    lines.append('    target = GFX[name]\n')
    lines.append('    if target is None:\n')
    lines.append("        raise KeyError(f'{name} is not ported')\n")
    lines.append('    return target\n\n\n')
    lines.append('def movement(name):\n')
    lines.append('    return MOVEMENT.get(name, name)\n')
    open('tools/ditto/frlg_gfx_map.py', 'w').write(''.join(lines))


CABLE_CLUB = {'BattleColosseum_2P', 'BattleColosseum_4P', 'TradeCenter', 'RecordCorner', 'UnionRoom'}
RENAMED = {'VictoryRoad_1F': 'Kanto_VictoryRoad_1F', 'SafariZone_North': 'Kanto_SafariZone_North'}


def survey(fr):
    groups = json.load(open('data/maps/map_groups.json'))
    kanto = set()
    for g in groups['group_order']:
        if g.startswith('gMapGroup_Kanto'):
            kanto.update(groups[g])
    frg = json.load(open(f'{fr}/data/maps/map_groups.json'))
    main = {'gfx': set()}
    sevii = {'gfx': set()}
    movement = {'main': set(), 'sevii': set()}
    for g in frg['group_order']:
        for m in frg[g]:
            p = f'{fr}/data/maps/{m}/map.json'
            if not os.path.exists(p) or m in CABLE_CLUB:
                continue
            j = json.load(open(p))
            ours = RENAMED.get(m, m)
            dst, mv = (main, movement['main']) if ours in kanto else (sevii, movement['sevii'])
            for o in j.get('object_events', []):
                if o['graphics_id'] not in ('0', 0):
                    dst['gfx'].add(o['graphics_id'])
                if 'movement_type' in o:
                    mv.add(o['movement_type'])
    return main, sevii, movement


if __name__ == '__main__':
    main()
