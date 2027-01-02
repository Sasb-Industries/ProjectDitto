@ Project Ditto: Burned Tower 1F, hand-scripted from Crystal (johto_scripting.md, area 4).
@ Eusine introduces himself on the first entry (VAR_JOHTO_BURNED_TOWER_SCENE 0), then the rival (SILVER)
@ waits at (8,9): stepping on (11,9) while the scene is 1 starts his battle (TRAINER_JOHTO_RIVAL1_3_*, the
@ team Crystal gives against the starter the player took), after which the floor gives way at (10,9) and the
@ player falls to B1F. The hole stays open (FLAG_JOHTO_STORY_BURNED_TOWER_HOLE). The ladder at (7,15) shows
@ only once the beasts are released (as Crystal's HoleAndLadderCallback does with changeblock).
@ The importer still emits Eusine's and Morty's plain talkers below.

BurnedTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BurnedTower1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BurnedTower1F_OnFrame
	.byte 0

BurnedTower1F_OnTransition:
	goto_if_set FLAG_JOHTO_STORY_BURNED_TOWER_HOLE, BurnedTower1F_HoleIsOpen
	setmetatile 10, 9, METATILE_Johto_BurnedTower_FLOOR, FALSE
BurnedTower1F_HoleIsOpen::
	goto_if_set FLAG_JOHTO_STORY_BEASTS_RELEASED, BurnedTower1F_LadderIsShown
	setmetatile 7, 15, METATILE_Johto_BurnedTower_FLOOR, FALSE
BurnedTower1F_LadderIsShown::
	end

BurnedTower1F_OnFrame:
	map_script_2 VAR_JOHTO_BURNED_TOWER_SCENE, 0, BurnedTower1F_MeetEusine
	.2byte 0

BurnedTower1F_MeetEusine::
	lockall
	applymovement LOCALID_BURNED_TOWER_1F_EUSINE, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_BURNED_TOWER_1F_EUSINE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BURNED_TOWER_1F_EUSINE, BurnedTower1F_Movement_EusineApproaches
	waitmovement 0
	setobjectxyperm LOCALID_BURNED_TOWER_1F_EUSINE, 9, 14
	msgbox BurnedTower1F_Text_EusineIntro, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JOHTO_STORY_MET_EUSINE
	setvar VAR_JOHTO_BURNED_TOWER_SCENE, 1
	releaseall
	end

BurnedTower1F_RivalBattle::
	lockall
	applymovement LOCALID_BURNED_TOWER_1F_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 4
	delay 15
	applymovement LOCALID_BURNED_TOWER_1F_RIVAL, Common_Movement_FaceRight
	waitmovement 0
	delay 15
	applymovement LOCALID_PLAYER, BurnedTower1F_Movement_PlayerStepsLeft
	applymovement LOCALID_BURNED_TOWER_1F_RIVAL, BurnedTower1F_Movement_RivalStepsRight
	waitmovement 0
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	msgbox BurnedTower1F_Text_RivalBefore, MSGBOX_DEFAULT
	closemessage
	@ Crystal: the team named for the starter that beats the one the player took
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, BurnedTower1F_RivalVsTotodile
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CROCONAW, BurnedTower1F_RivalVsTotodile
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_FERALIGATR, BurnedTower1F_RivalVsTotodile
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, BurnedTower1F_RivalVsChikorita
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_BAYLEEF, BurnedTower1F_RivalVsChikorita
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_MEGANIUM, BurnedTower1F_RivalVsChikorita
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_3_TOTODILE, BurnedTower1F_Text_RivalWin
	goto BurnedTower1F_RivalBeaten

BurnedTower1F_RivalVsTotodile::
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_3_CHIKORITA, BurnedTower1F_Text_RivalWin
	goto BurnedTower1F_RivalBeaten

BurnedTower1F_RivalVsChikorita::
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_3_CYNDAQUIL, BurnedTower1F_Text_RivalWin
BurnedTower1F_RivalBeaten::
	playbgm MUS_GSC_RIVAL_AFTER, FALSE
	msgbox BurnedTower1F_Text_RivalAfter1, MSGBOX_DEFAULT
	closemessage
	setvar VAR_JOHTO_BURNED_TOWER_SCENE, 2
	setflag FLAG_JOHTO_HIDE_RIVAL_BURNED_TOWER
	delay 15
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playse SE_DOOR
	waitse
	setmetatile 10, 9, METATILE_Johto_BurnedTower_HOLE, FALSE
	special DrawWholeMapView
	delay 15
	playse SE_FALL
	applymovement LOCALID_BURNED_TOWER_1F_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox BurnedTower1F_Text_RivalAfter2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JOHTO_STORY_BURNED_TOWER_HOLE
	delay 15
	warphole MAP_BURNED_TOWER_B1F
	waitstate
	releaseall
	end

@ The rival is a scene object: it has no script of its own (Crystal's ObjectEvent).
BurnedTower1F_ObjectEvent::
	end

BurnedTower1F_Movement_EusineApproaches:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

BurnedTower1F_Movement_PlayerStepsLeft:
	walk_left
	step_end

BurnedTower1F_Movement_RivalStepsRight:
	walk_right
	step_end

BurnedTower1F_Text_RivalBefore:
	.string "…… …… ……\p"
	.string "…Oh, it's you.\p"
	.string "I came looking for some legendary\n"
	.string "POKéMON that they say roosts here.\p"
	.string "But there's nothing here!\p"
	.string "Nothing after all the trouble of coming\n"
	.string "to this dump? No way!\p"
	.string "It's all your fault!$"

BurnedTower1F_Text_RivalWin:
	.string "…Humph!\p"
	.string "This is why I hate battling wimps.\p"
	.string "There's no challenge in it.$"

BurnedTower1F_Text_RivalLoss:
	.string "…Humph!\p"
	.string "This is why I hate battling wimps.\p"
	.string "It's just a waste of my time.$"

BurnedTower1F_Text_RivalAfter1:
	.string "…Aw, whatever.\p"
	.string "You would never be able to catch a\n"
	.string "legendary POKéMON anyway.$"

BurnedTower1F_Text_RivalAfter2:
	.string "Humph!\p"
	.string "What are you doing falling into a hole?\n"
	.string "Some genius you are!\p"
	.string "Serves you right!$"

BurnedTower1F_Text_EusineIntro:
	.string "EUSINE: My name's EUSINE.\p"
	.string "I'm on the trail of a POKéMON named\n"
	.string "SUICUNE.\p"
	.string "And you are…?\p"
	.string "{PLAYER}? Glad to meet you!\p"
	.string "I heard rumors that SUICUNE is in this\n"
	.string "BURNED TOWER, so I came to look.\p"
	.string "But where exactly could it be?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BurnedTower1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): BurnedTower1FMeetEusineScene, SCENE_BURNEDTOWER1F_MEET_EUSINE
@ Crystal scene script not ported (story state): BurnedTower1FNoop1Scene, SCENE_BURNEDTOWER1F_RIVAL_BATTLE
@ Crystal scene script not ported (story state): BurnedTower1FNoop2Scene, SCENE_BURNEDTOWER1F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, BurnedTower1FHoleAndLadderCallback
@ Crystal trigger not placed: (11, 9) SCENE_BURNEDTOWER1F_RIVAL_BATTLE -> BurnedTowerRivalBattleScript

BurnedTower1F_EusineScript::
	msgbox BurnedTower1F_EusineText, MSGBOX_NPC
	end

BurnedTower1F_MortyScript::
	msgbox BurnedTower1F_MortyText, MSGBOX_NPC
	end

BurnedTower1F_HPUp::
	finditem ITEM_HP_UP
	end

BurnedTower1F_EusineText:
	.string "EUSINE: I heard that SUICUNE is in this\n"
	.string "BURNED TOWER, so I came to look.\p"
	.string "But where exactly could it be?$"

BurnedTower1F_MortyText:
	.string "MORTY: ECRUTEAK's GYM LEADER has to\n"
	.string "study what are said to be the legendary\l"
	.string "POKéMON --SUICUNE, ENTEI and RAIKOU.\p"
	.string "EUSINE is here, so I've decided to\n"
	.string "investigate the TOWER with him.$"
@ END ditto:import_crystal_events
