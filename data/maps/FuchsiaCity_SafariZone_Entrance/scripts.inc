@ Project Ditto placeholder: the SAFARI GAME is not ported (no entry fee, 30 SAFARI BALLS, step limit or
@ Safari battle menu). The three entry triggers at the counter keep FireRed's welcome, then say so, and the
@ player walks on into the unchanged Safari Zone maps. Replace with the real scene once the Safari
@ stand-in is decided (see the area 5 report). FireRed's exit scenes (OnFrame) are not needed without it.
FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerMid::
	lockall
	goto FuchsiaCity_SafariZone_Entrance_EventScript_WelcomeStub
	end

FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerRight::
	lockall
	goto FuchsiaCity_SafariZone_Entrance_EventScript_WelcomeStub
	end

FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerLeft::
	lockall
	goto FuchsiaCity_SafariZone_Entrance_EventScript_WelcomeStub
	end

FuchsiaCity_SafariZone_Entrance_EventScript_WelcomeStub::
	msgbox FuchsiaCity_SafariZone_Entrance_Text_WelcomeToSafariZone
	msgbox FuchsiaCity_SafariZone_Entrance_Text_SafariGameNotSetUp_Placeholder
	setvar VAR_TEMP_1, 1
	releaseall
	end

FuchsiaCity_SafariZone_Entrance_EventScript_InfoAttendant::
	lock
	faceplayer
	msgbox FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FuchsiaCity_SafariZone_Entrance_EventScript_ExplainSafariZone
	msgbox FuchsiaCity_SafariZone_Entrance_Text_SorryYoureARegularHere
	release
	end

FuchsiaCity_SafariZone_Entrance_EventScript_ExplainSafariZone::
	msgbox FuchsiaCity_SafariZone_Entrance_Text_ExplainSafariZone
	release
	end

FuchsiaCity_SafariZone_Entrance_Text_SafariGameNotSetUp_Placeholder:
	.string "(The SAFARI GAME's fee, SAFARI BALLS\n"
	.string "and step limit are not set up yet.)\p"
	.string "The gates are open for now.\n"
	.string "Please go right in!$"

FuchsiaCity_SafariZone_Entrance_Text_WelcomeToSafariZone:
	.string "Welcome to the SAFARI ZONE!$"

FuchsiaCity_SafariZone_Entrance_Text_FirstTimeAtSafariZone:
	.string "Hi! Is it your first time here at\n"
	.string "the SAFARI ZONE?$"

FuchsiaCity_SafariZone_Entrance_Text_ExplainSafariZone:
	.string "The SAFARI ZONE actually has\n"
	.string "four zones in it.\p"
	.string "Each zone has different kinds of\n"
	.string "POKéMON, even some rare ones.\p"
	.string "Use the supplied SAFARI BALLS to\n"
	.string "catch them.\p"
	.string "You can also throw BAIT or ROCKS\n"
	.string "besides the SAFARI BALLS.\p"
	.string "If you throw BAIT, the POKéMON\n"
	.string "becomes less likely to flee, but\l"
	.string "harder to catch.\p"
	.string "If you throw ROCKS, the POKéMON\n"
	.string "becomes more likely to flee, but\l"
	.string "easier to catch.\p"
	.string "When you run out of time or SAFARI\n"
	.string "BALLS, it's game over for you!$"

FuchsiaCity_SafariZone_Entrance_Text_SorryYoureARegularHere:
	.string "Sorry, you're a regular here!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity_SafariZone_Entrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE FuchsiaCity_SafariZone_Entrance_OnFrame
@ FireRed trigger not placed: (4, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerMid
@ FireRed trigger not placed: (5, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerRight
@ FireRed trigger not placed: (3, 3) VAR_TEMP_1 == 0 -> FuchsiaCity_SafariZone_Entrance_EventScript_EntryTriggerLeft

FuchsiaCity_SafariZone_Entrance_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
