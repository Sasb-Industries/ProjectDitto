@ Project Ditto: the tower's challenge; the shared scripts are in data/scripts/ditto_trainer_tower.inc.
TrainerTower_8F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, DittoTower_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, DittoTower_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DittoTower_OnFrame
	.byte 0

TrainerTower_8F_TrainerTower_EventScript_SinglesTrainer::
	goto DittoTower_EventScript_SinglesTrainer

TrainerTower_8F_TrainerTower_EventScript_DoublesTrainer1::
	goto DittoTower_EventScript_DoublesTrainer1

TrainerTower_8F_TrainerTower_EventScript_KnockoutTrainer::
	goto DittoTower_EventScript_KnockoutTrainer

TrainerTower_8F_TrainerTower_EventScript_DoublesTrainer2::
	goto DittoTower_EventScript_DoublesTrainer2

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_8F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_OnResume; MAP_SCRIPT_ON_TRANSITION TrainerTower_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_OnFrame
@ FireRed trigger not placed: (10, 13) VAR_TEMP_E == 0 -> TrainerTower_EventScript_SingleBattleTrigger
@ FireRed trigger not placed: (9, 12) VAR_TEMP_F == 0 -> TrainerTower_EventScript_DoubleBattleTriggerTop
@ FireRed trigger not placed: (9, 13) VAR_TEMP_F == 0 -> TrainerTower_EventScript_DoubleBattleTriggerBottom

@ Project Ditto placeholder: needs hand script (sets story state: copyvar; FireRed TrainerTower_EventScript_Owner)
TrainerTower_8F_TrainerTower_EventScript_Owner::
	msgbox TrainerTower_Roof_Text_ImOwnerBattledPerfectly_Placeholder, MSGBOX_NPC
	end
@ END ditto:import_frlg_events
