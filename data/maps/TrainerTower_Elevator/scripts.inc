@ Project Ditto: hand-scripted from FireRed's elevator for a tower without the challenge. It leaves
@ by a dynamic warp (tools/ditto/map_overrides.py), so walking out returns the player to where they
@ got on; the panel's LOBBY rides down. As in FireRed, ROOFTOP does nothing (the roof is by the stairs).
TrainerTower_Elevator_EventScript_FloorSelect::
	lockall
	message TrainerTower_Elevator_Text_WantWhichFloor
	waitmessage
	multichoicedefault 0, 0, MULTI_KANTO_TRAINER_TOWER_ELEVATOR, 1, FALSE
	switch VAR_RESULT
	case 1, TrainerTower_Elevator_EventScript_ToLobby
	closemessage
	releaseall
	end

TrainerTower_Elevator_EventScript_ToLobby::
	closemessage
	setdynamicwarp MAP_TRAINER_TOWER_LOBBY, 17, 8
	waitse
	playse SE_ELEVATOR
	delay 100
	playse SE_DING_DONG
	waitse
	releaseall
	end

TrainerTower_Elevator_Text_WantWhichFloor:
	.string "Which floor do you want?$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_Elevator, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_OnResume; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_OnFrame

TrainerTower_Elevator_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
