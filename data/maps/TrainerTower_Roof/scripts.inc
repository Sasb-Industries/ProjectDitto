@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_Roof, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_OnResume; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_OnFrame

TrainerTower_Roof_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (sets story state: copyvar; FireRed TrainerTower_EventScript_Owner)
TrainerTower_Roof_TrainerTower_EventScript_Owner::
	msgbox TrainerTower_Roof_Text_ImOwnerBattledPerfectly_Placeholder, MSGBOX_NPC
	end

TrainerTower_Roof_Text_ImOwnerBattledPerfectly_Placeholder:
	.string "Hello…$"
@ END ditto:import_frlg_events
