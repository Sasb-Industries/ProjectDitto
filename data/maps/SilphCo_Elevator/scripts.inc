@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_Elevator, translated by tools/ditto/import_frlg_events.py.

SilphCo_Elevator_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (elevator: special DrawElevatorCurrentFloorWindow; FireRed SilphCo_Elevator_EventScript_FloorSelect)
SilphCo_Elevator_EventScript_FloorSelect::
	msgbox SilphCo_Elevator_Text_WantWhichFloor_Placeholder, MSGBOX_SIGN
	end

SilphCo_Elevator_Text_WantWhichFloor_Placeholder:
	.string "Which floor do you want?$"
@ END ditto:import_frlg_events
