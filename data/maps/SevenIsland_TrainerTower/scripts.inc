@ Project Ditto: stepping outside ends a climb, as in FireRed.
SevenIsland_TrainerTower_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TrainerTower_OnTransition
	.byte 0

SevenIsland_TrainerTower_OnTransition:
	setvar VAR_0x8004, 19 @ TTOWER_END
	special DittoTrainerTower
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_TrainerTower, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SevenIsland_TrainerTower_OnTransition

SevenIsland_TrainerTower_EventScript_Dario::
	trainerbattle_single TRAINER_KANTO_PSYCHIC_DARIO, SevenIsland_TrainerTower_Text_DarioIntro, SevenIsland_TrainerTower_Text_DarioDefeat
	msgbox SevenIsland_TrainerTower_Text_DarioPostBattle, MSGBOX_AUTOCLOSE
	end

SevenIsland_TrainerTower_EventScript_Rodette::
	trainerbattle_single TRAINER_KANTO_PSYCHIC_RODETTE, SevenIsland_TrainerTower_Text_RodetteIntro, SevenIsland_TrainerTower_Text_RodetteDefeat
	msgbox SevenIsland_TrainerTower_Text_RodettePostBattle, MSGBOX_AUTOCLOSE
	end

SevenIsland_TrainerTower_EventScript_TrainerTowerSign::
	msgbox SevenIsland_TrainerTower_Text_TrainerTowerSign, MSGBOX_SIGN
	end

SevenIsland_TrainerTower_EventScript_TrainerTowerAheadSign::
	msgbox SevenIsland_TrainerTower_Text_TrainerTowerAhead, MSGBOX_SIGN
	end

SevenIsland_TrainerTower_Text_DarioIntro:
	.string "I sensed your approach.$"

SevenIsland_TrainerTower_Text_DarioDefeat:
	.string "Give up…$"

SevenIsland_TrainerTower_Text_DarioPostBattle:
	.string "In your future, I sense that you\n"
	.string "will meet many others.\p"
	.string "I think you will be linked to each\n"
	.string "other by a strange power.$"

SevenIsland_TrainerTower_Text_RodetteIntro:
	.string "Somewhere on this island, peculiar\n"
	.string "POKéMON are sleeping.$"

SevenIsland_TrainerTower_Text_RodetteDefeat:
	.string "What an amazing TRAINER!$"

SevenIsland_TrainerTower_Text_RodettePostBattle:
	.string "Somewhere on this island, peculiar\n"
	.string "POKéMON are sleeping.\p"
	.string "Could it be that they're waiting\n"
	.string "for you?$"

SevenIsland_TrainerTower_Text_TrainerTowerSign:
	.string "TRAINER TOWER ENTRANCE\n"
	.string "Rise to the Challenge, TRAINERS!$"

SevenIsland_TrainerTower_Text_TrainerTowerAhead:
	.string "TRAINER TOWER AHEAD$"
@ END ditto:import_frlg_events
