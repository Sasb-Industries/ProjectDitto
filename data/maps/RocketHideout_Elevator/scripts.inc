@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for RocketHideout_Elevator, translated by tools/ditto/import_frlg_events.py.

RocketHideout_Elevator_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (elevator: special DrawElevatorCurrentFloorWindow; FireRed RocketHideout_Elevator_EventScript_FloorSelect)
RocketHideout_Elevator_EventScript_FloorSelect::
	msgbox RocketHideout_Elevator_Text_WantWhichFloor_Placeholder, MSGBOX_SIGN
	end

RocketHideout_Elevator_Text_WantWhichFloor_Placeholder:
	.string "Which floor do you want?$"
@ END ditto:import_frlg_events
