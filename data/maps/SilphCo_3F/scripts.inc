@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 6). Card-key doors: the doors
@ not yet unlocked are closed when the floor loads (shared code in data/scripts/ditto_silph.inc).
SilphCo_3F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_3F_OnLoad
	.byte 0

SilphCo_3F_OnLoad::
	call_if_unset FLAG_KANTO_STORY_SILPH_3F_DOOR_1, SilphCo_EventScript_Close3F1
	call_if_unset FLAG_KANTO_STORY_SILPH_3F_DOOR_2, SilphCo_EventScript_Close3F2
	end

SilphCo_3F_EventScript_Door1::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_3F_DOOR_1, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open3F1
	setflag FLAG_KANTO_STORY_SILPH_3F_DOOR_1
	goto SilphCo_EventScript_DoorOpened
	end

SilphCo_3F_EventScript_Door2::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_3F_DOOR_2, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open3F2
	setflag FLAG_KANTO_STORY_SILPH_3F_DOOR_2
	goto SilphCo_EventScript_DoorOpened
	end

@ Workers who talk differently once SILPH is cleared (FireRed's VAR_MAP_SCENE_SILPH_CO_11F >= 1).
SilphCo_3F_EventScript_WorkerM::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_SILPH_CLEARED, SilphCo_3F_EventScript_WorkerMRocketsGone
	msgbox SilphCo_3F_Text_WhatAmIToDo
	release
	end

SilphCo_3F_EventScript_WorkerMRocketsGone::
	msgbox SilphCo_3F_Text_YouAndYourMonsSavedUs
	release
	end

SilphCo_3F_Text_WhatAmIToDo:
	.string "I work for SILPH CO.\n"
	.string "What am I to do?$"

SilphCo_3F_Text_YouAndYourMonsSavedUs:
	.string "{PLAYER}!\n"
	.string "You and your POKéMON saved us!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_3F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_3F_OnLoad

SilphCo_3F_EventScript_Grunt::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_25, SilphCo_3F_Text_GruntIntro, SilphCo_3F_Text_GruntDefeat
	msgbox SilphCo_3F_Text_GruntPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_3F_EventScript_Jose::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_JOSE, SilphCo_3F_Text_JoseIntro, SilphCo_3F_Text_JoseDefeat
	msgbox SilphCo_3F_Text_JosePostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_3F_EventScript_ItemHyperPotion::
	finditem ITEM_HYPER_POTION
	end

SilphCo_3F_EventScript_FloorSign::
	msgbox SilphCo_3F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_3F_Text_GruntIntro:
	.string "Quit messing with us, kid!$"

SilphCo_3F_Text_GruntDefeat:
	.string "I give up!$"

SilphCo_3F_Text_GruntPostBattle:
	.string "A hint? You can open doors with\n"
	.string "a CARD KEY!$"

SilphCo_3F_Text_JoseIntro:
	.string "I support TEAM ROCKET more than\n"
	.string "I support SILPH CO.!$"

SilphCo_3F_Text_JoseDefeat:
	.string "You really got me!$"

SilphCo_3F_Text_JosePostBattle:
	.string "Humph…\p"
	.string "TEAM ROCKET said that if I helped\n"
	.string "them, they'd let me study POKéMON.$"

SilphCo_3F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "3F$"
@ END ditto:import_frlg_events
