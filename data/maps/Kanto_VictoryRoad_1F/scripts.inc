@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VictoryRoad_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD VictoryRoad_1F_OnLoad; MAP_SCRIPT_ON_TRANSITION VictoryRoad_1F_OnTransition
@ FireRed trigger not placed: (20, 16) VAR_MAP_SCENE_VICTORY_ROAD_1F == 99 -> VictoryRoad_1F_EventScript_FloorSwitch

Kanto_VictoryRoad_1F_MapScripts::
	.byte 0

Kanto_VictoryRoad_1F_EventScript_Rolando::
	trainerbattle_single TRAINER_KANTO_COOLTRAINER_ROLANDO, Kanto_VictoryRoad_1F_Text_RolandoIntro, Kanto_VictoryRoad_1F_Text_RolandoDefeat
	msgbox Kanto_VictoryRoad_1F_Text_RolandoPostBattle, MSGBOX_AUTOCLOSE
	end

Kanto_VictoryRoad_1F_EventScript_Naomi::
	trainerbattle_single TRAINER_KANTO_COOLTRAINER_NAOMI, Kanto_VictoryRoad_1F_Text_NaomiIntro, Kanto_VictoryRoad_1F_Text_NaomiDefeat
	msgbox Kanto_VictoryRoad_1F_Text_NaomiPostBattle, MSGBOX_AUTOCLOSE
	end

Kanto_VictoryRoad_1F_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end

Kanto_VictoryRoad_1F_EventScript_ItemTM02::
	finditem ITEM_TM02
	end

Kanto_VictoryRoad_1F_Text_RolandoIntro:
	.string "I can see you're good.\n"
	.string "Let me see exactly how good!$"

Kanto_VictoryRoad_1F_Text_RolandoDefeat:
	.string "I had a chance…$"

Kanto_VictoryRoad_1F_Text_RolandoPostBattle:
	.string "Tch!\n"
	.string "I concede, you are better than I!$"

Kanto_VictoryRoad_1F_Text_NaomiIntro:
	.string "I wonder if you are good enough\n"
	.string "for me?$"

Kanto_VictoryRoad_1F_Text_NaomiDefeat:
	.string "I lost out…$"

Kanto_VictoryRoad_1F_Text_NaomiPostBattle:
	.string "I never wanted to lose to anybody,\n"
	.string "especially to a younger kid…$"
@ END ditto:import_frlg_events
