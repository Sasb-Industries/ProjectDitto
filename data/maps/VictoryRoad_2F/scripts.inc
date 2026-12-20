@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VictoryRoad_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD VictoryRoad_2F_OnLoad
@ FireRed trigger not placed: (2, 19) VAR_MAP_SCENE_VICTORY_ROAD_2F_BOULDER1 == 99 -> VictoryRoad_2F_EventScript_FloorSwitch1
@ FireRed trigger not placed: (14, 19) VAR_MAP_SCENE_VICTORY_ROAD_2F_BOULDER2 == 99 -> VictoryRoad_2F_EventScript_FloorSwitch2

VictoryRoad_2F_MapScripts::
	.byte 0

VictoryRoad_2F_EventScript_Dawson::
	trainerbattle_single TRAINER_KANTO_POKEMANIAC_DAWSON, VictoryRoad_2F_Text_DawsonIntro, VictoryRoad_2F_Text_DawsonDefeat
	msgbox VictoryRoad_2F_Text_DawsonPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_2F_EventScript_Daisuke::
	trainerbattle_single TRAINER_KANTO_BLACK_BELT_DAISUKE, VictoryRoad_2F_Text_DaisukeIntro, VictoryRoad_2F_Text_DaisukeDefeat
	msgbox VictoryRoad_2F_Text_DaisukePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_2F_EventScript_Nelson::
	trainerbattle_single TRAINER_KANTO_JUGGLER_NELSON, VictoryRoad_2F_Text_NelsonIntro, VictoryRoad_2F_Text_NelsonDefeat
	msgbox VictoryRoad_2F_Text_NelsonPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_2F_EventScript_Vincent::
	trainerbattle_single TRAINER_KANTO_TAMER_VINCENT, VictoryRoad_2F_Text_VincentIntro, VictoryRoad_2F_Text_VincentDefeat
	msgbox VictoryRoad_2F_Text_VincentPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_2F_EventScript_Gregory::
	trainerbattle_single TRAINER_KANTO_JUGGLER_GREGORY, VictoryRoad_2F_Text_GregoryIntro, VictoryRoad_2F_Text_GregoryDefeat
	msgbox VictoryRoad_2F_Text_GregoryPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_2F_EventScript_ItemGuardSpec::
	finditem ITEM_GUARD_SPEC
	end

VictoryRoad_2F_EventScript_ItemTM07::
	finditem ITEM_TM07
	end

VictoryRoad_2F_EventScript_ItemFullHeal::
	finditem ITEM_FULL_HEAL
	end

VictoryRoad_2F_EventScript_ItemTM37::
	finditem ITEM_TM37
	end

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed VictoryRoad_2F_EventScript_DoubleEdgeTutor)
VictoryRoad_2F_EventScript_DoubleEdgeTutor::
	msgbox VictoryRoad_2F_Text_DoubleEdgeTeach_Placeholder, MSGBOX_NPC
	end

VictoryRoad_2F_Text_DawsonIntro:
	.string "If you can get through here,\n"
	.string "you can go meet the ELITE FOUR.$"

VictoryRoad_2F_Text_DawsonDefeat:
	.string "No!\n"
	.string "Unbelievable!$"

VictoryRoad_2F_Text_DawsonPostBattle:
	.string "I can beat you when it comes to\n"
	.string "knowledge about POKéMON!$"

VictoryRoad_2F_Text_DaisukeIntro:
	.string "This here is VICTORY ROAD.\n"
	.string "It's the final test for TRAINERS!$"

VictoryRoad_2F_Text_DaisukeDefeat:
	.string "Atcho!$"

VictoryRoad_2F_Text_DaisukePostBattle:
	.string "If you get stuck, try moving some\n"
	.string "boulders around.$"

VictoryRoad_2F_Text_NelsonIntro:
	.string "Ah, so you wish to challenge the\n"
	.string "ELITE FOUR?$"

VictoryRoad_2F_Text_NelsonDefeat:
	.string "You got me!$"

VictoryRoad_2F_Text_NelsonPostBattle:
	.string "{KANTO_RIVAL} also came through here.$"

VictoryRoad_2F_Text_VincentIntro:
	.string "Come on!\n"
	.string "I'll whip you!$"

VictoryRoad_2F_Text_VincentDefeat:
	.string "I got whipped!$"

VictoryRoad_2F_Text_VincentPostBattle:
	.string "You earned the right to be on\n"
	.string "VICTORY ROAD…$"

VictoryRoad_2F_Text_GregoryIntro:
	.string "Is VICTORY ROAD too tough?$"

VictoryRoad_2F_Text_GregoryDefeat:
	.string "Well done!$"

VictoryRoad_2F_Text_GregoryPostBattle:
	.string "Many TRAINERS give up their\n"
	.string "challenge here and go home.$"

VictoryRoad_2F_Text_DoubleEdgeTeach_Placeholder:
	.string "You should be proud of yourself,\n"
	.string "having battled your way through\l"
	.string "VICTORY ROAD so courageously.$"
@ END ditto:import_frlg_events
