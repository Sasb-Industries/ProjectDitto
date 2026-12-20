@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 6). Card-key doors: the doors
@ not yet unlocked are closed when the floor loads (shared code in data/scripts/ditto_silph.inc).
SilphCo_9F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_9F_OnLoad
	.byte 0

SilphCo_9F_OnLoad::
	call_if_unset FLAG_KANTO_STORY_SILPH_9F_DOOR_1, SilphCo_EventScript_Close9F1
	call_if_unset FLAG_KANTO_STORY_SILPH_9F_DOOR_2, SilphCo_EventScript_Close9F2
	call_if_unset FLAG_KANTO_STORY_SILPH_9F_DOOR_3, SilphCo_EventScript_Close9F3
	call_if_unset FLAG_KANTO_STORY_SILPH_9F_DOOR_4, SilphCo_EventScript_Close9F4
	end

SilphCo_9F_EventScript_Door1::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_9F_DOOR_1, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open9F1
	setflag FLAG_KANTO_STORY_SILPH_9F_DOOR_1
	goto SilphCo_EventScript_DoorOpened
	end

SilphCo_9F_EventScript_Door2::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_9F_DOOR_2, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open9F2
	setflag FLAG_KANTO_STORY_SILPH_9F_DOOR_2
	goto SilphCo_EventScript_DoorOpened
	end

SilphCo_9F_EventScript_Door3::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_9F_DOOR_3, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open9F3
	setflag FLAG_KANTO_STORY_SILPH_9F_DOOR_3
	goto SilphCo_EventScript_DoorOpened
	end

SilphCo_9F_EventScript_Door4::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_9F_DOOR_4, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open9F4
	setflag FLAG_KANTO_STORY_SILPH_9F_DOOR_4
	goto SilphCo_EventScript_DoorOpened
	end

@ Workers who talk differently once SILPH is cleared (FireRed's VAR_MAP_SCENE_SILPH_CO_11F >= 1).
SilphCo_9F_EventScript_HealWoman::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_SILPH_CLEARED, SilphCo_9F_EventScript_HealWomanRocketsGone
	msgbox SilphCo_9F_Text_YouShouldTakeQuickNap
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox SilphCo_9F_Text_DontGiveUp
	release
	end

SilphCo_9F_EventScript_HealWomanRocketsGone::
	msgbox SilphCo_9F_Text_ThankYouSoMuch
	release
	end

SilphCo_9F_Text_YouShouldTakeQuickNap:
	.string "You look tired.\n"
	.string "You should take a quick nap.$"

SilphCo_9F_Text_DontGiveUp:
	.string "Don't give up!$"

SilphCo_9F_Text_ThankYouSoMuch:
	.string "Thank you so much.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_9F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_9F_OnLoad

SilphCo_9F_EventScript_Ed::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_ED, SilphCo_9F_Text_EdIntro, SilphCo_9F_Text_EdDefeat
	msgbox SilphCo_9F_Text_EdPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_9F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_38, SilphCo_9F_Text_Grunt2Intro, SilphCo_9F_Text_Grunt2Defeat
	msgbox SilphCo_9F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_9F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_37, SilphCo_9F_Text_Grunt1Intro, SilphCo_9F_Text_Grunt1Defeat
	msgbox SilphCo_9F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_9F_EventScript_FloorSign::
	msgbox SilphCo_9F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_9F_Text_EdIntro:
	.string "Your POKéMON have weak points!\n"
	.string "I can nail them!$"

SilphCo_9F_Text_EdDefeat:
	.string "You hammered me!$"

SilphCo_9F_Text_EdPostBattle:
	.string "Exploiting weak spots does work.\n"
	.string "Think about type advantages.$"

SilphCo_9F_Text_Grunt2Intro:
	.string "I am one of the four ROCKET\n"
	.string "BROTHERS!$"

SilphCo_9F_Text_Grunt2Defeat:
	.string "Warg!\n"
	.string "Brothers, I lost!$"

SilphCo_9F_Text_Grunt2PostBattle:
	.string "My brothers will avenge me!$"

SilphCo_9F_Text_Grunt1Intro:
	.string "Your POKéMON seem to adore you,\n"
	.string "kid!$"

SilphCo_9F_Text_Grunt1Defeat:
	.string "Ghaaah!$"

SilphCo_9F_Text_Grunt1PostBattle:
	.string "If I had started as a TRAINER at\n"
	.string "your age…$"

SilphCo_9F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "9F$"
@ END ditto:import_frlg_events
