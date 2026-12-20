@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity_SafariZone_Entrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE FuchsiaCity_SafariZone_Entrance_OnFrame
@ FireRed trigger not placed: (4, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerMid
@ FireRed trigger not placed: (5, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerRight
@ FireRed trigger not placed: (3, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerLeft

FuchsiaCity_SafariZone_Entrance_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_eq; FireRed FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant)
FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant::
	msgbox FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone_Placeholder, MSGBOX_NPC
	end

FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone_Placeholder:
	.string "Hi! Is it your first time here at\n"
	.string "the SAFARI ZONE?$"
@ END ditto:import_frlg_events
