@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SilphCo_1F_OnTransition

SilphCo_1F_MapScripts::
	.byte 0

SilphCo_1F_EventScript_Receptionist::
	msgbox SilphCo_1F_Text_WelcomePresidentInBoardroom, MSGBOX_NPC
	end

SilphCo_1F_EventScript_FloorSign::
	msgbox SilphCo_1F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_1F_Text_WelcomePresidentInBoardroom:
	.string "Welcome.\p"
	.string "The PRESIDENT is in the boardroom\n"
	.string "on 11F.$"

SilphCo_1F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "1F$"
@ END ditto:import_frlg_events
