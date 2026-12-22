@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_Elevator, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_OnResume; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_OnFrame

TrainerTower_Elevator_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (elevator: special DrawElevatorCurrentFloorWindow; FireRed TrainerTower_Elevator_EventScript_FloorSelect)
TrainerTower_Elevator_EventScript_FloorSelect::
	msgbox TrainerTower_Elevator_Text_WantWhichFloor_Placeholder, MSGBOX_SIGN
	end

TrainerTower_Elevator_Text_WantWhichFloor_Placeholder:
	.string "Which floor do you want?$"
@ END ditto:import_frlg_events
