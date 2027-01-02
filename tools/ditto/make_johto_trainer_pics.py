#!/usr/bin/env python3
"""Battle pictures for Johto's people, drawn from Crystal's own portraits.

    python3 tools/ditto/make_johto_trainer_pics.py /path/to/pokecrystal [--sheet out.png]

Writes graphics/trainers/front_pics/johto_<name>.png (64x64, at most 15 colours and transparent) and the
blocks marked ditto:johto_trainer_pics that make them TRAINER_PIC_JOHTO_<NAME>, numbered after the last
picture. tools/ditto/import_crystal_trainers.py (CLASS_MAP) and the hand-made trainers in
src/data/trainers.h use them. --sheet also draws all of them at 3x beside two of FireRed's.

How a picture is made (gfx/trainers/<name>.png is 56x56 in four shades; only read):
  mats     material -> (ramp: light, middle, dark, line, as letters of `pal`; Crystal shade -> level 0..2;
           level of Crystal's solid black inside the figure; optionally 's', smooth: forget Crystal's inner
           lines and dithering and shade the area as one surface)
  regions  (material, x, y, ...) polygons (or a point, or two corners of a box) in Crystal's pixels, later
           ones on top; everything else is the first material
  fix      the hand work, in the picture's own 64x64 pixels, in order: ('L', letter, x, y, ...) a line,
           ('P', letter, x, y, ...) a polygon, (x, y, "row|row") pixels ('.' keeps, '_' clears)
The silhouette's black stays as the outline, dithering becomes a middle tone, and every surface is lit from
the upper left. Last, the figure is centred and stood on row 62, where FireRed's pictures stand."""
import re
import sys
from pathlib import Path

from PIL import Image, ImageDraw

REPO = Path(__file__).resolve().parents[2]
PICS_DIR = REPO / "graphics/trainers/front_pics"
TAG = "ditto:johto_trainer_pics"
FLOOR = 62
BACKDROP = (115, 197, 164)      # colour 0, as in FireRed's pictures
SKIN = "f:ffdecd g:eeb494 h:cd8b73 i:7b4a42"   # FireRed's

PICS = {}
PICS["rival1"] = dict(
    src="rival1", at=(6,7),
 pal='K:000000 '+SKIN+' r:e65a62 s:bd293a t:8b1831 u:4a1020 m:5a628b n:39395a o:20203a w:ffffff x:d5d5de y:9494ac',
 mats={'jacket':('mnoK',{0:0,1:0,2:1},1,'s'),'hair':('rstu',{0:0,1:0,2:1},3 and 2),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wxyo',{0:0,1:1,2:1},1),'red':('rstu',{0:0,1:0,2:1},2),'shoe':('mnoK',{0:0,1:0,2:1},1),'pants':('xyno',{0:0,1:1,2:1},1,'s')},
 regions=[
  ('hair', 23,0, 44,0, 47,17, 44,21, 36,22, 35,17, 32,13, 27,14, 27,22, 23,14),
  ('skin', 28,8, 33,9, 36,13, 37,17, 31,18, 28,15),
  ('skin', 5,16, 15,16, 15,21, 5,21),
  ('white', 16,16, 19,20),
  ('white', 9,21, 15,24),

  ('pants', 24,39, 38,47),
  ('shoe', 24,48, 41,55),
 ],
    fix=[
 (32,16,"stsgfsshss|stgfffsghs|thifffffih|tgfiiffiih|tfwKfffKwh|tffKffgKfh|ugffffffgi|uuhffiighi|uuuhggghuu"),
 # hand over the ball
 (9,22, "____KKKKK_|__KKffffgK|_KfffggggK|KffiiiggghK|KghKKffghiK|_KK_KghhiK"),
 (11,27,"__KKKK__|_KrrrsK_|KrwrsstK|KrrssstK|KKKwKKKK|KwwKwxyK|_KxxxyK_|__KKKK__"),

 # the arm at his side, its cuff and hand
 ('L','o', 33,30, 32,34, 32,43),
 ('L','m', 29,31, 28,36, 28,40),
 ('L','m', 30,30, 29,35),
 ('L','w', 28,40, 31,40), ('L','y', 28,41, 31,41),
 ('P','g', 28,42, 31,42, 31,43, 29,43),
 ('L','f', 28,42, 29,42), ('L','h', 31,43, 30,44),
 # the front opening and collar, red
 ('L','s', 34,29, 36,31, 36,37), ('L','r', 35,29, 37,31, 37,37), ('L','t', 38,32, 38,37),
 ('L','s', 39,30, 41,29), ('L','r', 39,29, 40,28),
 ('L','o', 39,32, 39,37), ('L','m', 40,32, 40,36),
 # pocket and fold
 ('L','o', 41,34, 43,33), ('L','o', 34,33, 34,36),
 # belt
 ('L','K', 29,37, 44,37), ('L','y', 29,38, 44,38), ('L','x', 29,38, 33,38), ('L','o', 29,39, 44,39), ('L','y', 29,39, 33,39),
 (35,37,"wwww|wrsw|wwww"),
 ('L','K', 29,40, 34,40), ('L','K', 39,40, 44,40),
 # skirt of the jacket
 ('L','m', 34,41, 33,43), ('L','o', 38,41, 39,44), ('L','m', 40,41, 40,43), ('L','o', 43,41, 44,44),
 ('L','s', 31,45, 43,45), ('L','r', 32,45, 36,45), ('L','t', 40,45, 43,45),
 # trouser stripes
 ('L','s', 35,53, 38,53), ('L','r', 35,53, 36,53), ('L','s', 40,53, 43,53),
 ('L','n', 39,47, 39,53), ('L','y', 38,48, 38,53), ('L','x', 34,48, 35,53),
 # shoes
 ('L','s', 35,58, 38,58), ('L','r', 34,59, 35,59), ('L','s', 41,59, 44,59), ('L','r', 40,58, 41,58),
 ('L','m', 34,56, 35,55), ('L','m', 40,55, 40,57),
 # shine on the hair
 ('L','r', 34,13, 36,11, 39,11), ('L','r', 41,12, 44,15), ('L','r', 31,17, 31,20),
    ])

PICS["rival2"] = dict(
    src="rival2", at=(7,7),
 pal='K:000000 '+SKIN+' r:e65a62 s:bd293a t:8b1831 u:4a1020 m:5a628b n:39395a o:20203a w:ffffff x:d5d5de y:9494ac',
 mats={'jacket':('mnoK',{0:0,1:0,2:1},1,'s'),'hair':('rstu',{0:0,1:0,2:1},1),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wxyo',{0:0,1:1,2:1},1),'pants':('xyno',{0:0,1:1,2:1},1,'s'),'shoe':('mnoK',{0:0,1:0,2:1},1)},
 regions=[
  ('hair', 22,0, 40,0, 40,17, 36,22, 33,19, 29,18, 27,14, 24,17, 19,18, 17,14, 22,8),
  ('skin', 28,13, 30,11, 35,12, 36,15, 33,18, 29,17),
  ('skin', 11,14, 18,13, 22,16, 22,22, 16,23, 11,20),
  ('pants', 20,38, 40,49),
  ('shoe', 20,50, 40,55),
 ],
    fix=[
 (34,18,"tsffffgsts|sgfffffght|ugiiffiiht|tfKwffwKhs|tfKffffKgs|sgfffhffgt|thfffffght|ushgiighst"),
 # ball in the raised hand
 (17,20,"__KKKK|_KrrrsK|KrwrrssK|KrrrsstK|KKKwwKKK|KwwKKwxK|_KwxxxyK|__KKKKK"),
 # the fingers around it
 ('L','f', 25,22, 27,23, 28,26), ('L','g', 25,23, 26,24, 27,28), ('L','h', 25,25, 26,27), ('L','i', 26,23, 27,26),
 (20,27,"KKh|_Khh"),
 ('P','f', 25,27, 28,26, 29,29, 27,30), ('L','g', 24,28, 28,29), ('L','h', 22,29, 26,30, 28,30), ('L','i', 25,28, 23,28),
 # sleeve and red cuff
 ('L','r', 29,25, 29,28), ('L','s', 30,26, 30,30), ('L','t', 28,31, 30,31),
 ('L','K', 24,31, 29,32, 31,34),
 ('L','m', 25,30, 30,31, 34,33), ('L','o', 31,34, 35,36, 38,34),
 ('L','m', 32,27, 36,28), ('L','o', 37,29, 39,33),
 # collar and the trim down the back
 ('L','r', 33,26, 35,25), ('L','s', 35,26, 38,28, 40,28), ('L','t', 36,29, 39,29),
 ('L','w', 41,29, 41,33), ('L','x', 42,34, 42,40), ('L','y', 41,34, 41,40),
 ('L','s', 33,36, 33,40), ('L','r', 32,36, 32,39), ('L','o', 34,36, 34,41),
 # belt
 ('L','K', 31,41, 42,41), ('L','x', 31,42, 42,42), ('L','w', 31,42, 34,42), ('L','y', 39,42, 42,42),
 ('L','y', 31,43, 42,43), ('L','K', 31,44, 42,44),
 (35,41,"KKKK|KwwK|KxxK|KKKK"),
 ('L','s', 31,45, 41,45), ('L','r', 31,45, 34,45),
 # trousers
 ('L','o', 37,47, 36,50, 35,56), ('L','n', 38,47, 36,56), ('L','x', 33,47, 32,55), ('L','o', 40,48, 38,56),
 ('L','s', 31,54, 35,54), ('L','t', 37,53, 39,53),
 # shoes
 ('L','s', 32,59, 35,59), ('L','r', 32,59, 33,59), ('L','s', 37,60, 41,60), ('L','m', 32,57, 33,57), ('L','m', 38,57, 40,58),
 ('L','i', 37,21, 38,21), ('L','i', 40,21, 39,21),
    ])

PICS["falkner"] = dict(
    src="falkner", at=(3,7),
 pal='K:000000 '+SKIN+' r:8bb4f6 s:527bd5 t:394a9c u:202462 w:ffffff x:d5def6 y:94a4cd',
 mats={'cloth':('stuu',{0:0,1:0,2:1},1),'hair':('rstu',{0:1,1:0,2:1},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wxyt',{0:0,1:0,2:1},1,'s'),'hakama':('stuu',{0:0,1:0,2:1},1,'s')},
 regions=[
  ('hair', 16,0, 39,0, 39,18, 34,16, 30,12, 26,14, 24,19, 17,19),
  ('skin', 25,13, 29,11, 34,15, 35,19, 31,21, 27,20),
  ('skin', 9,17, 16,17, 19,23, 17,27, 9,27),
  ('skin', 43,27, 49,29, 49,34, 44,34, 43,30),
  ('skin', 38,28, 41,29, 40,31, 38,30),
  ('white', 23,20, 27,21, 26,33, 20,36, 19,31, 21,25),
  ('white', 31,21, 36,21, 40,24, 39,31, 37,36, 31,36),
  ('hakama', 15,37, 40,37, 40,48, 15,48),
  ('white', 12,48, 21,55),
  ('white', 35,48, 44,55),
 ],
    fix=[
 # sleeves of the haori: seams and folds
 ('L','t', 25,29, 23,33, 23,39), ('L','y', 24,34, 24,41), ('L','x', 26,34, 28,30),
 ('L','t', 39,30, 40,34, 39,39), ('L','y', 38,32, 38,42), ('L','x', 41,33, 42,35),
 ('L','y', 26,42, 30,42), ('L','y', 34,43, 39,42),
 # the dark shirt between its lapels
 ('P','t', 30,28, 34,28, 33,43, 31,43), ('L','u', 33,29, 33,43), ('L','s', 30,29, 31,40),
 ('L','w', 29,28, 30,35, 30,43), ('L','x', 35,28, 34,35, 34,43),
 # face, the bangs over one eye
 (27,19,"sstfghhtttt|sgffggsstt|sgiiggfsstu|tfwKffgssh|tgfffffgssu|uhffggffhhu|KtgfiighhK|_KthggghiK"),
 # hands
 (12,24,"____KKK____|___KffgK____|___KfhgKKK__|__KffffggghK|_KffiiifgghK|_KgggfffgghK|__KKgiiiggK|____KKKKK__"),
 (43,34,"__KKKK__|_KggffKK|_KgfffffK|_KhfiiffK|__KhggghK|__KKhiiK|____KKK_"),
 # right arm
 (40,32,"xKK__|xxxKK|yxxxxK|syyxxy|KtsyxK|_KtttK|__KKK"),
 # the cord of the haori
 ('L','s', 28,35, 30,36), ('L','s', 35,35, 33,36), ('L','r', 30,36, 30,39), ('L','s', 33,36, 33,39),
 # pleats
 ('L','u', 27,45, 24,53), ('L','u', 30,45, 30,51), ('L','u', 38,45, 41,54), ('L','u', 35,45, 35,52),
 ('L','s', 25,45, 21,53), ('L','s', 28,45, 27,52), ('L','s', 37,45, 38,52),
 ('L','u', 22,43, 42,43), ('L','s', 24,44, 31,44),
 # shine on the hair
 ('L','r', 25,15, 28,13, 31,12), ('L','r', 22,19, 23,16), ('L','s', 30,15, 34,14, 37,16),
    ])

PICS["bugsy"] = dict(
    src="bugsy", at=(8,7),
 pal='K:000000 '+SKIN+' r:cda4ff s:9c73cd t:734aa4 u:412a62 m:c5e67b n:8bb44a o:527329 v:2a4118 w:ffffff x:d5dee6',
 mats={'shirt':('mnov',{0:0,1:1,2:1},1,'s'),'hair':('rstu',{0:0,1:0,2:1},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wwxo',{0:0,1:1,2:1},1),'wood':('ghii',{0:0,1:0,2:1},1),'shoe':('mnov',{0:0,1:0,2:1},1),'net':('wxoo',{0:0,1:0,2:1},1)},
 regions=[
  ('net', 5,6, 17,27),
  ('wood', 11,28, 16,53),
  ('skin', 12,30, 16,36), ('skin', 16,31, 21,35),
  ('skin', 20,32, 22,33),
  ('hair', 18,6, 38,6, 38,24, 30,23, 30,16, 27,14, 24,18, 24,24, 18,22),
  ('skin', 23,15, 27,13, 32,16, 33,20, 30,23, 25,22),
  ('skin', 22,40, 37,49),
  ('white', 32,41, 40,46),
  ('white', 22,48, 35,50),
  ('shoe', 19,51, 37,55),
  ('skin', 33,35, 38,41),
 ],
    fix=[
 # face
 (33,23,"tuffffgfsu|tgiiffiigs|ufKwffwKgt|.fKfffgKhi|.gfffhffgh|..hffiighi|...ghgghi"),
 # net: mesh and a green frame
 ('P','w', 16,16, 20,15, 23,22, 23,33, 21,35, 17,28, 15,24),
 ('L','x', 16,19, 22,25), ('L','x', 16,23, 22,29), ('L','x', 16,27, 22,33),
 ('L','x', 22,19, 16,25), ('L','x', 22,23, 16,29), ('L','x', 22,27, 18,31),
 ('L','n', 20,15, 22,18, 23,22, 23,33, 21,35), ('L','o', 24,23, 24,32), ('L','o', 22,20, 22,32),
 ('L','m', 15,19, 15,27, 18,32), ('L','m', 18,15, 16,17, 15,20), ('L','n', 19,33, 21,35),
 # handle
 ('L','i', 21,36, 22,38), ('L','g', 22,43, 22,57), ('L','h', 23,43, 23,57),
 # shirt: collar, placket, buttons
 ('L','w', 33,31, 36,33), ('L','x', 34,32, 36,34), ('L','w', 40,31, 37,33), ('L','o', 33,32, 36,35, 39,33, 40,32),
 ('L','o', 36,35, 36,42), ('P','w', 37,36, 37,36), ('P','w', 37,39, 37,39),
 # sleeves
 ('L','o', 33,34, 32,39, 30,40), ('L','o', 41,34, 42,40), ('L','m', 30,36, 31,34),
 ('L','v', 28,39, 31,41), ('L','v', 40,40, 43,39),
 # belt and shorts
 ('L','v', 31,43, 43,43), ('L','m', 31,44, 34,44), ('L','o', 37,44, 37,47), ('L','v', 37,45, 37,47), ('L','m', 33,45, 34,46),
 ('L','o', 31,47, 36,47), ('L','o', 38,47, 43,46),
 # socks
 ('L','w', 31,53, 34,53), ('L','x', 31,54, 34,54), ('L','w', 38,53, 41,53), ('L','x', 38,54, 41,54),
 # hair shine
 ('L','r', 30,18, 33,16, 36,16), ('L','r', 28,22, 29,20), ('L','r', 39,17, 42,19),
    ])

PICS["whitney"] = dict(
    src="whitney", at=(5,7),
 pal='K:000000 '+SKIN+' r:ffb4c5 s:ee7394 t:bd416a u:731839 w:ffffff x:d5dee6 y:949cb4 m:7ba4f6 n:4a6ac5 o:293973',
 mats={'top':('wxyo',{0:0,1:0,2:1},0,'s'),'hair':('rstu',{0:0,1:0,2:1},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'shorts':('mnoo',{0:0,1:1,2:1},1,'s'),'sock':('mnoK',{0:1,1:1,2:2},2,'s'),'shoe':('rstu',{0:0,1:0,2:1},2),'ball':('wstu',{0:0,1:1,2:1},1)},
 regions=[
  ('hair', 20,2, 40,2, 44,18, 35,18, 35,13, 31,11, 25,14, 24,19, 20,17),
  ('skin', 25,12, 30,11, 35,13, 36,17, 32,19, 27,19),
  ('skin', 13,18, 17,20, 20,25, 23,24, 27,26, 25,31, 18,31, 13,24),
  ('ball', 14,17, 20,23),
  ('skin', 34,24, 42,28, 40,31, 33,34, 31,32, 36,29),
  ('skin', 22,37, 35,43),
  ('shorts', 22,31, 33,36),
  ('sock', 22,44, 36,50),
  ('shoe', 18,51, 39,55),
 ],
    fix=[
 # face (brows, big eyes, smile)
 (29,19,"tufffffgfsu|sgfffffffgs|tgiiffgiigt|sffKwfffKwhs|sffKffffKfgt|sgffffhffggs|.sgfiiiffgh|..hgfffggh|...hhggg"),
 # the ball held up
 (18,24,"_KKKK_|KsssrK|KswsstK|KstsstK|KKKwKKK|KwwKwxK|_KxxyK|__KKK"),
 # fingers under it
 ('L','f', 20,31, 21,31), ('L','g', 20,32, 22,32), ('L','h', 22,31, 23,33), ('L','i', 21,33, 23,34),
 # top: pink panel and sleeves, collar
 ('P','s', 30,28, 32,28, 32,36, 30,36), ('L','r', 30,28, 30,34), ('L','t', 32,28, 32,36),
 ('L','s', 31,27, 34,29, 37,27), ('L','y', 29,29, 29,31), ('L','y', 40,29, 41,31), ('L','s', 40,31, 42,32),
 ('L','y', 38,29, 38,36), ('L','x', 35,33, 37,35),
 ('L','i', 30,37, 38,37),
 # shorts
 ('L','o', 34,39, 34,43), ('L','m', 31,39, 36,39), ('L','o', 31,40, 33,41), ('L','o', 37,40, 36,41),
 # knees and socks
 ('L','h', 30,47, 31,47), ('L','h', 36,47, 35,47),
 ('L','m', 29,50, 30,50), ('L','m', 35,50, 37,50),
 # shoes
 ('L','w', 27,61, 31,61), ('L','w', 40,61, 43,61), ('L','w', 27,60, 28,60), ('L','x', 40,60, 41,60),
 # hair shine
 ('L','r', 30,15, 33,13, 36,13), ('L','r', 27,18, 28,16), ('L','w', 32,13, 34,13),
    ])

PICS["morty"] = dict(
    src="morty", at=(6,7),
 pal='K:000000 '+SKIN+' r:cda4ff s:945ac5 t:6a398b u:411862 a:ffee8b b:e6bd4a m:5a5273 z:de4152 w:ffffff x:c5c5d5',
 mats={'sweater':('muuK',{0:0,1:0,2:0},1,'s'),'band':('rstu',{0:0,1:0,2:1},2),'blond':('abii',{0:0,1:0,2:1},1),'skin':('fghi',{0:0,1:1,2:2},2),
       'scarf':('rstu',{0:0,1:0,2:1},1,'s'),'pants':('stuu',{0:0,1:0,2:1},1,'s'),'white':('wxxu',{0:0,1:0,2:1},1),'ball':('wstu',{0:0,1:1,2:1},1)},
 regions=[
  ('blond', 22,0, 39,0, 39,18, 22,18),
  ('band', 23,6, 38,6, 38,10, 23,10),
  ('skin', 25,10, 33,10, 34,14, 30,17, 26,17),
  ('scarf', 22,17, 38,17, 37,21, 27,23, 22,20),
  ('ball', 11,16, 17,22),
  ('skin', 6,24, 20,27, 22,31, 18,33, 9,28),
  ('skin', 35,31, 40,30, 40,33, 36,37, 33,36),
  ('pants', 22,37, 37,50),
  ('white', 22,51, 38,55),
 ],
    fix=[
 # face under the headband: calm, half-lidded eyes
 (30,17,"ahgfffffgha|hgiiffgiihb|hffKwffKwhb|.gfffffffh|.hffgiigghb|..hgffgghi|...ihhhi"),
 # the ball, tossed
 (18,23,"_KKKK|KzzzzK|KwzzzK|KKwKKK|KwKwxK|_KxxK|__KK"),
 (14,29,"_____"),
 # open hand under it
 (12,30,"__KK_____|_KffK_KK_|KgfffKffK|_KKgfffgKK|___KhgfffgK|____KKgggg"),
 # scarf: folds and the hanging end
 ('L','r', 31,25, 36,26, 41,25), ('L','t', 32,27, 38,28, 42,26), ('L','u', 35,29, 39,29),
 ('P','s', 32,28, 35,29, 33,37, 30,36), ('L','r', 32,29, 30,35), ('L','u', 35,30, 33,37), ('L','K', 30,37, 33,38),
 # sweater: arm, folds, ribbed hem
 ('L','K', 40,31, 40,38), ('L','m', 41,31, 43,35), ('L','m', 30,38, 30,42), ('L','K', 33,40, 36,41),
 ('L','m', 29,43, 42,43), ('L','K', 29,44, 42,44),
 ('L','K', 37,33, 39,35), ('L','m', 36,31, 38,33),
 # trousers: two legs with creases
 ('L','u', 36,47, 35,57), ('L','u', 37,48, 37,57), ('L','s', 31,46, 31,56), ('L','s', 39,47, 40,55), ('L','r', 31,47, 31,52),
 ('L','u', 30,57, 35,57), ('L','u', 37,57, 43,57),
 # shine on hair and band
 ('L','w', 33,9, 35,9), ('L','r', 31,14, 34,13, 37,13),
    ])

PICS["chuck"] = dict(
    src="chuck", at=(5,7),
 pal='K:000000 f:ffd5a4 g:e6ac73 h:c57b52 i:7b4a31 m:6a6273 n:4a4252 o:29212f w:ffffff x:d5d5e6 y:9c9cb4 z:6a6a8b',
 mats={'skin':('fghi',{0:0,1:1,2:2},2),'hair':('mnoK',{0:0,1:0,2:1},1),'pants':('wxyz',{0:0,1:1,2:1},1,'s'),
       'belt':('mnoK',{0:0,1:1,2:1},1,'s')},
 regions=[
  ('hair', 24,0, 43,0, 43,15, 36,16, 35,8, 33,5, 28,5, 24,9),
  ('pants', 19,36, 40,36, 45,42, 48,49, 47,52, 38,49, 34,45, 33,40, 28,40, 27,45, 22,51, 19,52, 11,52, 12,46),
  ('belt', 19,35, 39,37),
  ('belt', 28,38, 33,51),
  ('skin', 8,53, 20,55), ('skin', 36,48, 46,55),
 ],
    fix=[
 # face: heavy brows, narrow eyes, moustache, set jaw
 (31,15,"fffffgghh|ffffggghh|iiffgiihh|fiigfiihh|fKwffKwhh|gffghfggh|hnnnnnnhh|gnhiihnhh|.hfggfghh|..hhhhhh"),
 # neck and shoulders
 ('L','h', 31,25, 34,27, 39,25), ('L','i', 32,25, 34,26),
 # chest
 ('L','h', 27,30, 29,33, 34,33, 35,31), ('L','h', 35,31, 37,33, 41,32, 43,29),
 ('L','i', 30,34, 33,34), ('L','i', 37,34, 40,33), ('L','f', 28,28, 31,27), ('L','f', 37,28, 39,28),
 ('L','i', 35,30, 35,33),
 # belly
 ('L','h', 35,34, 35,41), ('L','h', 31,36, 34,36), ('L','h', 36,36, 39,36), ('L','h', 32,39, 34,39), ('L','h', 36,39, 38,39),
 ('L','i', 35,40, 35,40),
 # arms
 ('L','h', 22,28, 25,31), ('L','f', 16,28, 22,27), ('L','i', 16,27, 17,32), ('L','h', 44,30, 44,33), ('L','f', 46,28, 50,29), ('L','h', 50,22, 52,27), ('L','f', 54,24, 55,27),
 # the raised fist and the open hand
 ('L','i', 50,18, 52,19), ('L','i', 51,20, 54,20), ('L','i', 53,16, 54,17),
 ('L','i', 9,28, 12,28), ('L','i', 9,30, 13,30), ('L','i', 14,26, 14,31),
 # belt knot
 ('L','z', 24,43, 43,43), ('P','m', 32,43, 37,43, 37,46, 32,46), ('L','K', 32,47, 37,47), ('L','o', 34,43, 34,45), ('L','z', 32,43, 33,44),
 # trouser folds
 ('L','y', 26,47, 22,53, 20,57), ('L','x', 28,48, 24,55), ('L','y', 24,47, 20,51), ('L','z', 31,47, 27,53),
 ('L','y', 40,47, 44,52, 46,55), ('L','x', 43,46, 47,50), ('L','z', 39,50, 41,53), ('L','y', 49,51, 50,55),
 # toes
 ('L','i', 14,60, 14,61), ('L','i', 17,60, 17,61), ('L','i', 45,60, 49,60), ('L','i', 43,57, 43,58),
    ])

PICS["jasmine"] = dict(
    src="jasmine", at=(0,7),
 pal='K:000000 '+SKIN+' r:eec58b s:c59462 t:94623a u:5a3920 w:ffffff x:e6eef6 y:acc5de z:737ba4 a:ee9483 b:b44a5a',
 mats={'hair':('rstu',{0:0,1:0,2:1},1),'skin':('fghi',{0:0,1:1,2:2},2),'dress':('wxyz',{0:0,1:0,2:1},1,'s'),
       'tie':('wxyz',{0:0,1:1,2:1},1),'shoe':('aabK',{0:0,1:0,2:1},1)},
 regions=[
  ('skin', 26,9, 34,9, 35,16, 31,20, 27,19, 26,15),
  ('tie', 21,8, 24,11), ('tie', 36,8, 40,11),
  ('dress', 24,21, 35,21, 35,33, 24,33),
  ('hair', 36,22, 43,33),
  ('dress', 27,21, 31,25),
  ('dress', 20,33, 38,42),
  ('skin', 22,43, 36,55),
  ('shoe', 22,52, 27,55), ('shoe', 31,51, 36,55),
 ],
    fix=[
 # face, shy smile
 (26,17,"sfgggggfgs|sffffffffs|fiifffiifs|tfKwffwKft|sffKffKfgt|tfaffffagu|ugfffhhfgu|.ggfiifgh|..hffffh|...hggh"),
 # neck and collar
 ('L','g', 29,27, 31,27), ('L','h', 29,28, 31,28), ('L','g', 30,29, 30,29),
 # bodice straps and neckline
 ('L','y', 26,29, 28,32), ('L','y', 35,29, 33,32), ('L','y', 28,32, 33,32),
 # arms bent, hands clasped at the chest
 ('P','g', 24,29, 26,29, 25,36, 29,33, 30,35, 25,39, 23,37, 23,32),
 ('P','g', 35,29, 36,31, 36,37, 34,39, 30,35, 31,33, 34,36, 34,31),
 ('L','f', 24,30, 24,35), ('L','h', 25,39, 30,35), ('L','h', 25,36, 29,33), ('L','h', 30,35, 34,39), ('L','h', 31,33, 34,36),
 ('L','i', 23,37, 25,39), ('L','i', 36,37, 34,39), ('L','i', 24,29, 23,32), ('L','i', 26,30, 25,35), ('L','i', 34,30, 34,35),
 (28,31,".ihhi.|ifgfgi|igfghi|.ihhi"),
 # the skirt: sash and folds
 ('L','a', 25,40, 35,40), ('L','b', 25,41, 35,41), ('L','a', 27,40, 28,40),
 ('L','y', 27,43, 24,48), ('L','y', 31,43, 31,48), ('L','z', 34,43, 36,48), ('L','y', 33,43, 35,48),
 ('L','y', 22,48, 36,48), ('L','w', 23,45, 23,47),
 # shine on the hair
 ('L','r', 28,12, 33,12), ('L','r', 24,18, 24,23), ('L','r', 38,22, 39,28),
    ])

PICS["pryce"] = dict(
    src="pryce", at=(6,7),
 pal='K:000000 '+SKIN+' w:ffffff x:d5d5e6 y:a4a4bd z:73738b m:7ba4d5 n:4a6aa4 o:293962 b:bd8b5a c:83624a d:52392f',
 mats={'shirt':('mnoo',{0:0,1:1,2:1},1,'s'),'hair':('wwxy',{0:0,1:1,2:2},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'shorts':('bcdd',{0:0,1:0,2:1},1),'cane':('bcdd',{0:0,1:1,2:1},1,'s'),'sock':('xyzK',{0:0,1:0,2:1},1),'shoe':('cddK',{0:0,1:0,2:1},1)},
 regions=[
  ('hair', 17,2, 39,2, 39,12, 34,9, 28,10, 27,17, 17,17),
  ('skin', 28,8, 35,8, 37,15, 34,20, 24,20, 23,15, 27,16),
  ('skin', 28,31, 42,30, 43,37, 30,37),
  ('cane', 37,38, 42,55),
  ('shorts', 16,40, 29,47),
  ('skin', 17,48, 28,52),
  ('shoe', 16,52, 29,55),
 ],
    fix=[
 # face: stern eyes under white brows
 (33,19,"xwgffffgg|wwxfffxxh|fKwffgKwh|ffffgfffgh|ghfhgffgh|ggiiigfgh|.hhgggghh"),
 # ear
 ('L','h', 29,22, 31,22, 31,25, 30,25), ('L','g', 30,23, 30,24),
 # striped shirt
 ('P','x', 22,33, 38,33, 38,34, 22,34), ('P','w', 25,33, 30,33, 30,33, 25,33),
 ('P','x', 22,37, 39,37, 39,38, 22,38), ('P','x', 22,41, 34,41, 34,42, 22,42),
 ('L','w', 24,33, 28,33), ('L','w', 24,37, 28,37), ('L','w', 23,41, 27,41),
 ('L','y', 34,34, 37,34), ('L','y', 34,38, 37,38), ('L','y', 32,42, 34,42),
 # collar
 ('L','w', 28,28, 32,30, 37,28), ('L','n', 30,28, 35,28),
 # sleeve and arm reaching to the cane
 ('L','o', 31,31, 30,35, 35,39), ('L','m', 28,31, 27,35), ('L','h', 35,40, 40,43), ('L','f', 36,39, 39,40),
 # hands folded on the cane
 ('L','i', 41,40, 41,43), ('L','h', 43,42, 46,42), ('L','h', 43,44, 46,44), ('L','f', 43,41, 45,41),
 # shorts
 ('L','d', 28,48, 28,53), ('L','b', 25,48, 25,52), ('L','d', 23,47, 34,47),
    ])

PICS["clair"] = dict(
    src="clair", at=(3,7),
 pal='K:000000 '+SKIN+' r:bde6f6 s:7bbde6 t:4a83c5 u:29528b m:5a6ab4 n:39417b o:20204a w:ffffff x:c5cde6 y:838bb4',
 mats={'cape':('mnoK',{0:0,1:0,2:1},2),'hair':('rstu',{0:0,1:0,2:1},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'suit':('ynoK',{0:0,1:0,2:1},2,'s'),'white':('wxyo',{0:0,1:1,2:1},1),'boot':('mnoK',{0:0,1:0,2:1},1)},
 regions=[
  ('hair', 12,0, 30,0, 44,16, 44,21, 36,20, 28,18, 26,10, 22,7, 17,9, 16,18, 12,17),
  ('skin', 16,10, 26,9, 27,15, 24,20, 19,19, 16,16),
  ('suit', 15,22, 28,23, 28,38, 15,38),
  ('skin', 11,23, 16,25, 16,29, 11,28),
  ('skin', 32,21, 38,23, 38,26, 32,25),
  ('skin', 43,24, 49,25, 49,29, 44,29),
  ('white', 26,17, 36,22),
  ('skin', 16,38, 27,50), 
  ('boot', 14,51, 29,55),
 ],
    fix=[
 # face: proud, sharp eyes
 (19,17,"sffffgfffhs|.gggfffgghh|.giifffiihh|.ifKwffKwgh|.hffKfffKgh|.hgfffffggh|..hgfhhfgh|...hhgghh"),
 # bodysuit: neck, bust, waist, belt
 ('P','o', 22,30, 30,30, 31,34, 29,40, 31,44, 20,44, 22,40, 20,34),
 ('L','K', 20,31, 21,35, 21,39, 19,44), ('L','K', 31,30, 32,34, 30,40, 32,45),
 ('L','g', 24,27, 27,27), ('L','h', 24,28, 27,28), ('L','g', 25,29, 26,29),
 ('L','K', 21,29, 24,30, 27,30, 31,29), ('L','m', 22,31, 24,31), ('L','y', 23,32, 24,32), ('L','m', 22,32, 22,34),
 ('L','n', 22,35, 25,36, 28,35, 31,34), ('L','n', 26,32, 26,35), ('L','n', 23,37, 23,39),
 ('L','x', 22,40, 30,40), ('L','w', 23,40, 25,40), ('L','K', 22,41, 30,41),
 (25,39,"KxxK|KxxK|.KK"),
 ('L','m', 23,42, 23,43), ('L','o', 26,42, 26,44), ('L','o', 29,42, 29,44), ('L','K', 21,45, 31,45),
 # arms holding the cape open
 ('L','K', 19,30, 21,33), ('L','n', 19,31, 16,33), ('L','m', 20,30, 20,30),
 ('L','i', 15,34, 17,35), ('L','i', 48,34, 49,35),
 # boots
 ('P','n', 19,53, 24,53, 24,58, 19,58), ('P','n', 27,53, 31,53, 31,58, 27,58),
 ('L','y', 19,52, 24,52), ('L','y', 27,52, 31,52), ('L','m', 20,53, 20,57), ('L','m', 28,53, 28,57), ('L','o', 23,53, 23,58), ('L','o', 30,53, 30,58),
 # folds of the cape
 ('L','m', 34,38, 38,50, 39,56), ('L','o', 36,37, 42,50), ('L','m', 39,38, 45,46), ('L','o', 33,46, 34,56), ('L','m', 31,48, 32,57), ('L','m', 16,40, 15,52),
 # shine on the hair
 ('L','r', 25,10, 31,11, 36,15, 38,19), ('L','r', 17,13, 20,12), ('L','w', 27,10, 30,11), ('L','t', 33,20, 37,28, 41,31),
    ])

PICS["executive_m"] = dict(
    src="executive_m", at=(5,7),
 pal='K:000000 '+SKIN+' r:8bd5e6 s:4a94bd t:316283 m:83839c n:52526a o:313144 w:ffffff x:cdcde0 a:e6625a b:ac2039',
 mats={'suit':('mnoK',{0:0,1:0,2:1},1,'s'),'hair':('rstK',{0:0,1:0,2:1},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wwxo',{0:0,1:1,2:1},1),'shirt':('ooKK',{0:0,1:1,2:1},1,'s')},
 regions=[
  ('hair', 18,0, 35,0, 35,9, 30,6, 26,8, 22,6, 20,12, 18,12),
  ('skin', 21,6, 31,6, 33,11, 29,15, 25,16, 21,12),
  ('shirt', 23,17, 29,17, 26,25),
  ('skin', 36,33, 40,37),
 ],
    fix=[
 # face: cold, thin-lipped
 (26,14,"tggfffggght|tgffffggggt|tiiiffiiiht|ffKwffwKghh|fffffhffggh|gffffhfffgh|.gffgffggh|..ghiiigh|...hgghh"),
 # collar
 ('L','x', 27,23, 30,26), ('L','w', 27,22, 30,25), ('L','x', 35,23, 33,26), ('L','w', 34,23, 33,24), ('P','K', 30,26, 33,26, 32,34, 31,34),
 # the R on the chest
 (34,26,"wwwww|waaaw|wawaw|waaww|wawaw|wwwww"),
 # jacket front, sleeves
 ('L','o', 32,34, 31,42), ('L','K', 25,28, 26,40), ('L','m', 23,28, 22,34), ('L','K', 38,30, 38,38), ('L','m', 40,32, 41,38),
 ('L','w', 40,39, 44,39), ('L','x', 40,40, 44,40),
 # belt and buckle
 ('L','w', 24,43, 38,43), ('L','x', 24,44, 38,44), ('L','b', 30,43, 33,43), ('L','a', 30,42, 33,42), ('L','b', 30,44, 33,44),
 ('L','o', 27,36, 29,34), ('L','o', 27,40, 30,39),
 # trousers
 ('L','K', 32,47, 32,55), ('L','m', 27,46, 27,57), ('L','m', 35,46, 35,54), ('L','o', 30,46, 31,55), ('L','o', 37,46, 37,55),
 # boots
 ('L','K', 25,55, 31,55), ('L','K', 33,55, 39,55), ('L','m', 27,56, 28,58), ('L','m', 34,56, 35,58),
 # hair shine
 ('L','r', 28,10, 31,8, 34,9),
    ])

PICS["executive_f"] = dict(
    src="executive_f", at=(5,7),
 pal='K:000000 '+SKIN+' r:f67b62 s:cd394a t:8b1839 m:83839c n:52526a o:313144 w:ffffff x:cdcde0 y:9494ac',
 mats={'suit':('mnoK',{0:0,1:0,2:1},1,'s'),'hair':('rstK',{0:0,1:0,2:1},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wwxy',{0:0,1:1,2:1},1),'boot':('noKK',{0:0,1:0,2:1},1,'s')},
 regions=[
  ('hair', 16,0, 34,0, 35,10, 31,9, 27,8, 24,12, 24,18, 19,18, 16,10),
  ('skin', 28,5, 31,6, 32,11, 30,15, 26,16, 23,12, 25,9),
  ('skin', 42,30, 49,36),
  ('skin', 20,32, 24,36), ('skin', 27,27, 30,30),
  ('white', 20,26, 23,30),
  ('boot', 17,51, 36,55),
 ],
    fix=[
 # face: half-closed, scornful eyes, red mouth
 (27,13,".stfffgt|.tffffggs|tiiffiigh|gfKffKwgh|fffffhfgh|gfffffggh|.gfshsggh|..gfgggh|...hhhh"),
 # earring
 ('L','w', 35,21, 35,22),
 # collar
 ('L','w', 28,23, 30,27, 33,24), ('L','x', 29,23, 31,26),
 # the R on the chest
 (26,32,"wwwww|wsssw|wswsw|wssww|wswsw|wwwww"),
 # belt
 ('L','w', 23,41, 35,41), ('L','x', 23,42, 35,42), ('L','s', 27,41, 29,41), ('L','t', 27,42, 29,42),
 # the arm pointing and the hand on the hip
 ('L','K', 35,31, 42,37), ('L','m', 34,28, 44,36), ('L','w', 43,37, 45,35), ('L','x', 43,38, 45,36),
 ('L','K', 24,31, 24,38), ('L','w', 24,39, 28,39),
 # long skirt with its slit
 ('L','o', 31,44, 30,57), ('L','m', 27,45, 25,56), ('L','o', 35,45, 36,57), ('L','m', 33,46, 33,55),
 # boots
 ('L','m', 24,60, 27,59), ('L','m', 35,59, 39,60),
 # hair shine
 ('L','r', 25,11, 24,16, 25,20), ('L','r', 29,9, 31,8),
    ])

PICS["kimono_girl"] = dict(
    src="kimono_girl", at=(4,7),
 pal='K:000000 '+SKIN+' r:f6835a s:d5413a t:941839 m:6a6283 n:41394a o:201820 w:ffffff x:dedee6 a:ffd562 b:c58b29',
 mats={'kimono':('rstt',{0:0,1:0,2:1},1,'s'),'hair':('mnoK',{0:1,1:1,2:1},1,'s'),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wwxm',{0:0,1:0,2:1},1,'s'),'obi':('aabi',{0:0,1:1,2:1},1,'s'),'ball':('wstt',{0:0,1:1,2:1},1)},
 regions=[
  ('hair', 9,0, 37,0, 37,16, 30,14, 29,10, 24,10, 21,14, 21,19, 11,20),
  ('skin', 24,10, 31,10, 31,18, 26,22, 24,28, 20,26, 20,22, 20,13),
  ('skin', 16,13, 19,13, 19,18, 16,18),
  ('ball', 40,16, 50,24),
  ('skin', 42,23, 47,26),
  
  ('obi', 20,34, 30,37),
 ],
    fix=[
 # face, side glance
 (24,18,".ffffggh|sfffffgg|fiifffiig|tfKwffKwg|tffffffggh|tffffffggi|.gfffhffg|.gffssffh|..gfffgh|...hggh"),
 # comb and hair ornaments
 ('L','a', 22,11, 28,9, 34,11), ('L','b', 22,12, 28,10, 34,12), ('L','w', 24,8, 26,7), ('L','s', 17,16, 20,14), ('L','r', 18,17, 20,16),
 (17,17,".a.|aaa|.a."),
 ('L','m', 22,9, 20,11, 18,15), ('L','m', 30,9, 34,10), ('L','o', 24,14, 35,16),
 # collar
 ('L','w', 23,28, 28,40), ('L','x', 24,28, 29,40), ('L','w', 31,29, 30,34), ('L','x', 32,30, 31,34), ('L','t', 25,28, 29,36),
 # sleeves
 ('L','t', 21,32, 20,44, 16,48), ('L','r', 15,36, 17,44), ('L','t', 35,32, 34,38, 37,46), ('L','r', 38,31, 43,32, 45,34),
 ('L','t', 16,57, 20,46), ('L','r', 47,36, 47,45),
 # flowers on the kimono
 (15,37,".w.|wxw|.w."), (17,51,".w.|waw|.x."), (40,35,".ww.|waaw|wwxw|.ww."), (42,45,".w.|wax|.x."),
 (28,48,".www.|wwawx|waaaw|wwaxx|.xxx."), (31,57,".w.|wax|.x."),
 # obi
 ('L','a', 24,41, 33,41), ('L','i', 24,45, 34,45), ('L','w', 24,43, 34,43),
 # front fold of the kimono
 ('L','t', 27,46, 26,61), ('L','r', 25,47, 24,56), ('L','t', 36,48, 34,60),
 # ball
 (44,23,".KKK|KsssK|KwssrK|KKKwKKK|KwwKwxK|.KxxxK|..KKK"),
    ])

PICS["sage"] = dict(
    src="sage", at=(3,7),
 pal='K:000000 '+SKIN+' m:7b7bc5 n:525294 o:363668 u:202044 w:ffffff x:cdcde6 y:9494bd b:d5a462 c:9c6a39 a:f6d59c',
 mats={'robe':('mnou',{0:0,1:0,2:1},2,'s'),'skin':('fghi',{0:0,1:1,2:2},2),'sock':('wwxy',{0:0,1:0,2:1},1)},
 regions=[
  ('skin', 21,2, 38,2, 38,18, 30,20, 26,20, 21,16),
  ('sock', 19,52, 38,55),
 ],
    fix=[
 # face: closed, serene eyes
 (28,18,"gfffggfffgg|fiifffiifgh|hffghffhfgh|fffghfffggh|ffggiggffgh|.ggfffffgh|..ghiihgh|...hffgh"),
 # neck and collar of the under-robe
 ('L','w', 27,27, 32,33, 37,27), ('L','x', 28,27, 32,32, 36,27), ('L','y', 29,27, 32,30, 35,27),
 ('P','h', 30,27, 34,27, 32,29),
 # the stole over one shoulder
 ('P','b', 37,27, 41,29, 30,44, 26,44), ('L','c', 37,27, 26,44), ('L','c', 41,30, 31,45), ('L','a', 40,28, 29,44),
 # wide sleeves, arms folded
 ('L','u', 26,30, 22,36, 22,41, 26,43, 32,43), ('L','u', 38,30, 42,36, 42,41, 38,43, 32,43),
 ('L','m', 27,31, 23,36), ('L','n', 24,40, 30,40), ('L','u', 24,39, 28,37), ('L','u', 40,39, 36,37),
 # the hands, one over the other
 (28,36,".ggfff.....|gffffgh.ff|gfhhhgffffg|.gfffggfggh|..hhhffhhh.|....hhhhh"),
 # sash and robe folds
 ('L','u', 25,45, 39,45), ('L','m', 26,46, 38,46), ('L','u', 30,47, 29,58), ('L','u', 35,47, 36,58), ('L','m', 27,48, 26,57), ('L','m', 33,48, 33,58),
 # shine on the bald head
 ('L','w', 28,13, 29,12), ('L','f', 27,15, 27,17),
    ])

PICS["medium"] = dict(
    src="medium", at=(5,7),
 pal='K:000000 f:ffdecd g:e6b494 h:bd8b6a i:73524a m:8b83b4 n:5a5283 o:39315a w:ffffff x:d5d5e6 y:9c9cbd r:c5f6f6 s:83bde6 t:526ac5',
 mats={'robe':('mnoK',{0:0,1:0,2:1},2,'s'),'hair':('wwxy',{0:0,1:1,2:2},2),'skin':('fghi',{0:0,1:1,2:2},2),
       'white':('wwxy',{0:0,1:0,2:1},1,'s'),'wisp':('rrst',{0:0,1:1,2:1},1)},
 regions=[
  ('wisp', 1,14, 10,24), ('wisp', 30,1, 38,12), ('wisp', 42,16, 53,26),
  ('hair', 20,13, 41,13, 41,30, 36,33, 35,20, 24,20, 22,33, 20,28),
  ('skin', 24,19, 35,19, 36,31, 32,32, 24,31),
  ('skin', 11,8, 22,26, ),
  ('skin', 11,26, 16,30),
  ('white', 12,28, 20,35), ('white', 33,33, 40,52),
  
 ],
    fix=[
 # face: a deeply lined old woman, one eye open
 (28,26,"ygffffffffghy|xffffffffffgy|xfiifffffiifx|yffhiffghihfx|.gfKwffgfKwgh|.ghhfffgghhgh|.ggffghgffghh|.gfffffffffgh|.gffgiiigffgh|.hgfffffffghh|..hgfhfhfghh|...hhgggghh"),
 # under-robe collar and the fold of the dark robe
 ('L','w', 27,39, 33,45, 40,39), ('L','x', 28,39, 33,44, 39,39), ('L','y', 29,39, 33,43, 38,39),
 ('P','o', 30,39, 37,39, 33,43),
 # sleeves
 ('L','o', 24,45, 30,49), ('L','o', 44,45, 39,50), ('L','m', 20,45, 27,49), ('L','m', 45,44, 49,49),
 # hands folded in the lap
 (29,46,".hgfffffgh.|hgfhhfhhfgh|hffffhffffh|.higfgfgih.|..hhhihhh"),
 # a string of beads
 ('L','i', 30,51, 31,54, 34,56, 37,54, 39,51), ('L','g', 30,52, 30,52), ('L','g', 33,56, 33,56), ('L','g', 36,55, 36,55), ('L','g', 39,52, 39,52),
 # robe folds
 ('L','m', 26,52, 22,60), ('L','m', 28,55, 27,61), ('L','n', 20,57, 30,60), ('L','m', 44,52, 48,60), ('L','x', 40,50, 41,60),
 # the raised hand
 ('L','i', 21,20, 24,21), ('L','i', 20,24, 23,25), ('L','h', 20,27, 19,30),
 # the spirits' faces
 (9,22,"t.t"), (38,11,"t.t"), (49,28,"t.t"),
    ])

PICS["mysticalman"] = dict(
    src="mysticalman", at=(4,7),
 pal='K:000000 '+SKIN+' r:c59cf6 s:8b5ac5 t:5a398b u:31205a a:c58b5a b:94623a w:ffffff x:d5def6 y:9ca4cd z:e6414a',
 mats={'suit':('stuK',{0:0,1:0,2:1},1,'s'),'hair':('abii',{0:0,1:0,2:1},1),'skin':('fghi',{0:0,1:1,2:2},2),
       'cape':('wxyu',{0:0,1:0,2:1},0,'s'),'shirt':('wxyy',{0:0,1:1,2:1},1),'ball':('wzzz',{0:0,1:1,2:1},1),'shoe':('wxyy',{0:0,1:1,2:1},1)},
 regions=[
  ('hair', 13,0, 30,0, 30,14, 24,9, 20,9, 16,17, 13,14),
  ('skin', 19,8, 29,7, 29,14, 24,17, 19,14),
  ('ball', 44,7, 52,14),
  ('cape', 32,23, 39,31), ('cape', 12,32, 19,36),
  ('shirt', 22,17, 28,22),
  
  ('skin', 46,17, 50,21),
  ('shirt', 42,17, 45,23),
  ('shoe', 16,51, 32,55),
 ],
    fix=[
 # face, looking along his arm
 (23,15,"bbfffffbbf|bfgiifffiib|gffffffffgf|ffKwffwKfgg|ffKffffKffgh|fffffgffgh|.gfffhffgh|..ghiiigh|...hgggh"),
 # the cape, off his back
 ('P','x', 19,28, 24,25, 24,30, 20,40, 13,46, 12,43, 16,36), ('L','w', 19,29, 15,38, 13,44), ('L','y', 23,28, 20,36, 17,43), ('L','K', 24,25, 23,32, 20,40, 14,47),
 # the bow tie, shirt front and lapels
 (26,23,"z..z|zzzz|z..z"),
 ('L','r', 25,24, 27,30, 30,38), ('L','r', 34,24, 32,30, 30,38),
 # the hand on his chest
 (28,32,".ggfh|gffffh|gfhhhg|.gfffgh|..hhhh"),
 ('L','u', 27,31, 26,37, 35,38), ('L','t', 35,32, 35,36),
 # belt, legs
 ('L','K', 25,39, 35,39), ('L','a', 29,39, 30,39), ('L','u', 30,45, 28,58), ('L','r', 26,43, 25,56), ('L','t', 28,43, 27,55),
 # sleeve seam
 ('L','r', 35,24, 44,24), ('L','u', 35,28, 45,28),
 # ball
 (49,15,".KKKK.|KzzzzK|KwzzzK|KKKwKK|KwKwxK|.KxxK.|..KK.."),
 # shine
 ('L','f', 23,11, 26,10), ('L','g', 21,12, 20,15),
    ])


def load(crystal, name):
    """Crystal's portrait as shades 0 (white) to 3 (black), and the pixels outside the figure."""
    im = Image.open(crystal / f"gfx/trainers/{name}.png")
    assert im.mode == "P" and im.size == (56, 56), (name, im.mode, im.size)
    pal = im.getpalette()
    rank = {i: r for r, i in enumerate(sorted(range(4), key=lambda i: -sum(pal[3 * i:3 * i + 3])))}
    px = [[rank[im.getpixel((x, y))] for x in range(56)] for y in range(56)]
    outside = set()
    todo = [(x, y) for x in range(56) for y in range(56) if (x in (0, 55) or y in (0, 55)) and px[y][x] == 0]
    while todo:
        x, y = todo.pop()
        if (x, y) in outside:
            continue
        outside.add((x, y))
        for u, v in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= u < 56 and 0 <= v < 56 and px[v][u] == 0:
                todo.append((u, v))
    return px, outside


def points(flat):
    return [tuple(flat[i:i + 2]) for i in range(0, len(flat), 2)]


def render(crystal, spec):
    """The picture as a 64x64 grid of palette letters ('_' is transparent), and the palette."""
    px, outside = load(crystal, spec["src"])
    pal = dict(kv.split(":") for kv in spec["pal"].split())
    mats = spec["mats"]
    inside = {(x, y) for x in range(56) for y in range(56) if (x, y) not in outside}

    names = list(mats)
    reg = Image.new("L", (56, 56), 0)
    d = ImageDraw.Draw(reg)
    for name, *flat in spec["regions"]:
        p, k = points(flat), names.index(name) + 1
        if len(p) == 1:
            d.point(p[0], fill=k)
        elif len(p) == 2:
            d.rectangle(p, fill=k)
        else:
            d.polygon(p, fill=k, outline=k)
    mat = {p: names[reg.getpixel(p) - 1] if reg.getpixel(p) else names[0] for p in inside}

    def shade(x, y):
        return px[y][x] if (x, y) in inside else -1

    def dither(x, y):
        a = shade(x, y)
        sides = [shade(x + 1, y), shade(x - 1, y), shade(x, y + 1), shade(x, y - 1)]
        corners = [shade(x + 1, y + 1), shade(x - 1, y - 1), shade(x - 1, y + 1), shade(x + 1, y - 1)]
        return all(s != a and s >= 0 for s in sides) and corners.count(a) >= 3

    outline = {(x, y) for x, y in inside if px[y][x] == 3 and any(
        p not in inside for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))}
    solid = set()               # black areas (2x2 or more) are colour, thin black is line
    for x, y in inside:
        block = [(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)]
        if all(shade(*p) == 3 for p in block):
            solid.update(block)
    smooth = {m for m, t in mats.items() if len(t) > 3}
    line = {p for p in inside if px[p[1]][p[0]] == 3 and p not in solid and not dither(*p) and mat[p] not in smooth}
    line |= outline

    img = {}
    for x, y in inside:
        m = mat[x, y]
        ramp, tones, black = mats[m][:3]
        if (x, y) in line:
            img[x, y] = "K" if (x, y) in outline else ramp[3]
            continue
        a = px[y][x]
        if dither(x, y):
            a = 2 if max(a, shade(x + 1, y)) >= 2 else 1
        level = black if a == 3 or m in smooth else tones.get(a, 1)

        def run(dx, dy):
            n = 0
            while n < 6:
                p = (x + dx * (n + 1), y + dy * (n + 1))
                if p not in inside or p in line or mat[p] != m:
                    break
                n += 1
            return n

        up, left, down, right = run(0, -1), run(-1, 0), run(0, 1), run(1, 0)
        w, h = left + right + 1, up + down + 1
        lit = (left == 0 and w > 2) or (up == 0 and h > 2)
        dark = (right == 0 and w > 2) or (down == 0 and h > 2) or (right == 1 and w > 5)
        level += dark - lit
        img[x, y] = ramp[max(0, min(2, level))]

    grid = [["_"] * 64 for _ in range(64)]
    ox, oy = spec["at"]
    for (x, y), c in img.items():
        grid[y + oy][x + ox] = c
    for op in spec["fix"]:
        if op[0] in ("L", "P"):     # strokes stay inside the figure and leave its outline
            kind, c, *flat = op
            mask = Image.new("L", (64, 64), 0)
            d = ImageDraw.Draw(mask)
            p = points(flat)
            if kind == "P":
                d.polygon(p, fill=1, outline=1)
            elif len(p) == 1:
                d.point(p[0], fill=1)
            else:
                d.line(p, fill=1)
            for y in range(64):
                for x in range(64):
                    if mask.getpixel((x, y)) and grid[y][x] not in ("_", "K"):
                        grid[y][x] = c
            continue
        x0, y0, art = op
        for j, row in enumerate(art.split("|")):
            for i, c in enumerate(row):
                if c != ".":
                    grid[y0 + j][x0 + i] = c
    return grid, pal


def picture(grid, pal):
    """Centres the figure, stands it on the floor row and makes the indexed image."""
    used = [(x, y) for y in range(64) for x in range(64) if grid[y][x] != "_"]
    xs, ys = [x for x, _ in used], [y for _, y in used]
    dx, dy = (63 - min(xs) - max(xs)) // 2, FLOOR - max(ys)
    assert min(ys) + dy >= 0, "too tall"
    order = ["_"] + [k for k in pal if any(grid[y][x] == k for x, y in used)]
    unknown = {grid[y][x] for x, y in used} - set(order)
    assert len(order) <= 16 and not unknown, (order, unknown)
    im = Image.new("P", (64, 64), 0)
    flat = list(BACKDROP)
    for k in order[1:]:
        flat += [int(pal[k][i:i + 2], 16) for i in (0, 2, 4)]
    im.putpalette(flat + [0] * (48 - len(flat)))
    for x, y in used:
        im.putpixel((x + dx, y + dy), order.index(grid[y][x]))
    return im


def camel(name):
    return "".join(w.capitalize() for w in name.split("_"))


def block(path, mark, lines, before, indent=""):
    """Replaces the marked block, or puts it in front of `before` the first time."""
    text = path.read_text()
    new = (f"{indent}// BEGIN {TAG}:{mark} (make_johto_trainer_pics.py)\n" + "\n".join(lines)
           + f"\n{indent}// END {TAG}:{mark}\n")
    old = re.search(rf"[ \t]*// BEGIN {TAG}:{mark} .*?// END {TAG}:{mark}\n", text, re.S)
    if old:
        text = text[:old.start()] + new + text[old.end():]
    else:
        at = before(text)
        text = text[:at] + new + text[at:]
    path.write_text(text)


def end_of(array):
    return lambda text: text.index("\n};", text.index(array)) + 1


def wire():
    constants = REPO / "include/constants/trainers.h"
    others = re.sub(rf"// BEGIN {TAG}:.*?// END {TAG}:\w+\n", "", constants.read_text(), flags=re.S)
    first = max(int(n) for n in re.findall(r"^#define TRAINER_PIC_\w+\s+(\d+)", others, re.M)) + 1
    names = list(PICS)
    block(constants, "constants", [f"#define TRAINER_PIC_JOHTO_{n.upper():<27} {first + k}" for k, n in enumerate(names)],
          lambda t: t.rindex("#endif"))
    block(REPO / "include/graphics.h", "pics",
          [f"extern const u32 gTrainerFrontPic_Johto{camel(n)}[];\nextern const u32 gTrainerPalette_Johto{camel(n)}[];"
           for n in names], lambda t: t.rindex("#endif"))
    block(REPO / "src/data/graphics/trainers.h", "pics",
          [f'const u32 gTrainerFrontPic_Johto{camel(n)}[] = INCGFX_U32("graphics/trainers/front_pics/johto_{n}.png", ".4bpp.lz");\n'
           f'const u32 gTrainerPalette_Johto{camel(n)}[] = INCGFX_U32("graphics/trainers/front_pics/johto_{n}.png", ".gbapal.lz");'
           for n in names], len)
    tables = REPO / "src/data/trainer_graphics/front_pic_tables.h"
    block(tables, "coords", [f"    [TRAINER_PIC_JOHTO_{n.upper()}] = {{.size = 8, .y_offset = 1}}," for n in names],
          end_of("gTrainerFrontPicCoords[]"), "    ")
    block(tables, "sprites",
          [f"    TRAINER_SPRITE(JOHTO_{n.upper()}, gTrainerFrontPic_Johto{camel(n)}, TRAINER_PIC_SIZE)," for n in names],
          end_of("gTrainerFrontPicTable[]"), "    ")
    block(tables, "palettes", [f"    TRAINER_PAL(JOHTO_{n.upper()}, gTrainerPalette_Johto{camel(n)})," for n in names],
          end_of("gTrainerFrontPicPaletteTable[]"), "    ")
    block(REPO / "src/data/trainer_graphics/front_pic_anims.h", "anims",
          [f"    [TRAINER_PIC_JOHTO_{n.upper()}] = sAnims_Kanto," for n in names],
          end_of("gTrainerFrontAnimsPtrTable[]"), "    ")


def sheet(path):
    files = [PICS_DIR / f"johto_{n}.png" for n in PICS] + [
        PICS_DIR / "kanto_elite_four_lance.png", PICS_DIR / "kanto_leader_erika.png"]
    cols, size = 6, 192
    out = Image.new("RGB", (cols * (size + 6), (len(files) + cols - 1) // cols * (size + 14)), (200, 230, 200))
    d = ImageDraw.Draw(out)
    for i, f in enumerate(files):
        x, y = (i % cols) * (size + 6), (i // cols) * (size + 14)
        out.paste(Image.open(f).convert("RGB").resize((size, size), Image.NEAREST), (x, y + 12))
        d.text((x + 2, y + 1), f.stem, fill=(0, 0, 0))
    out.save(path)


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith("-"):
        sys.exit(__doc__)
    crystal = Path(args[0])
    for name, spec in PICS.items():
        picture(*render(crystal, spec)).save(PICS_DIR / f"johto_{name}.png")
    wire()
    print(f"{len(PICS)} pictures written")
    if "--sheet" in args:
        sheet(args[args.index("--sheet") + 1])


if __name__ == "__main__":
    main()
