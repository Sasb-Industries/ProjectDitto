@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_7F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_OnResume; MAP_SCRIPT_ON_TRANSITION TrainerTower_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_OnFrame
@ FireRed trigger not placed: (10, 13) VAR_TEMP_E == 0 -> TrainerTower_EventScript_SingleBattleTrigger
@ FireRed trigger not placed: (9, 12) VAR_TEMP_F == 0 -> TrainerTower_EventScript_DoubleBattleTriggerTop
@ FireRed trigger not placed: (9, 13) VAR_TEMP_F == 0 -> TrainerTower_EventScript_DoubleBattleTriggerBottom

TrainerTower_7F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (sets story state: copyvar; FireRed TrainerTower_EventScript_Owner)
TrainerTower_7F_TrainerTower_EventScript_Owner::
	msgbox TrainerTower_Roof_Text_ImOwnerBattledPerfectly_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed TrainerTower_EventScript_DoublesTrainer1)
TrainerTower_7F_TrainerTower_EventScript_DoublesTrainer1::
	end

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed TrainerTower_EventScript_SinglesTrainer)
TrainerTower_7F_TrainerTower_EventScript_SinglesTrainer::
	end

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed TrainerTower_EventScript_KnockoutTrainer)
TrainerTower_7F_TrainerTower_EventScript_KnockoutTrainer::
	end

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed TrainerTower_EventScript_DoublesTrainer2)
TrainerTower_7F_TrainerTower_EventScript_DoublesTrainer2::
	end
@ END ditto:import_frlg_events
