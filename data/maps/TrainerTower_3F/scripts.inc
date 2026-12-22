@ Project Ditto: the tower's challenge is not built. Each floor shows one trainer with a line; the
@ others (and the owner) are hidden.
TrainerTower_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TrainerTower_3F_OnTransition
	.byte 0

TrainerTower_3F_OnTransition:
	setflag FLAG_TEMP_2
	setflag FLAG_TEMP_4
	setflag FLAG_TEMP_5
	setflag FLAG_TEMP_6
	end

TrainerTower_3F_TrainerTower_EventScript_SinglesTrainer::
	msgbox DittoTower_Text_NoChallenge, MSGBOX_NPC
	end

TrainerTower_3F_TrainerTower_EventScript_DoublesTrainer1::
TrainerTower_3F_TrainerTower_EventScript_KnockoutTrainer::
TrainerTower_3F_TrainerTower_EventScript_DoublesTrainer2::
TrainerTower_3F_TrainerTower_EventScript_Owner::
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_3F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_OnResume; MAP_SCRIPT_ON_TRANSITION TrainerTower_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_OnFrame
@ FireRed trigger not placed: (10, 13) VAR_TEMP_E == 0 -> TrainerTower_EventScript_SingleBattleTrigger
@ FireRed trigger not placed: (9, 12) VAR_TEMP_F == 0 -> TrainerTower_EventScript_DoubleBattleTriggerTop
@ FireRed trigger not placed: (9, 13) VAR_TEMP_F == 0 -> TrainerTower_EventScript_DoubleBattleTriggerBottom
@ END ditto:import_frlg_events
