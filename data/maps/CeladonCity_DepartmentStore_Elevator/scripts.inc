@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_DepartmentStore_Elevator, translated by tools/ditto/import_frlg_events.py.

CeladonCity_DepartmentStore_Elevator_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (elevator: special DrawElevatorCurrentFloorWindow; FireRed CeladonCity_DepartmentStore_Elevator_EventScript_FloorSelect)
CeladonCity_DepartmentStore_Elevator_EventScript_FloorSelect::
	msgbox CeladonCity_DepartmentStore_Elevator_Text_WantWhichFloor_Placeholder, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_Elevator_Text_WantWhichFloor_Placeholder:
	.string "Which floor do you want?$"
@ END ditto:import_frlg_events
