@ Project Ditto: the tower's owner (data/scripts/ditto_trainer_tower.inc).
TrainerTower_Roof_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, DittoTower_OnResume
	.byte 0

TrainerTower_Roof_TrainerTower_EventScript_Owner::
	goto DittoTower_EventScript_Owner

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_Roof, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_OnResume; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_OnFrame

TrainerTower_Roof_Text_ImOwnerBattledPerfectly_Placeholder:
	.string "Hello…$"
@ END ditto:import_frlg_events
