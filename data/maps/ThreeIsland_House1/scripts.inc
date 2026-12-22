
ThreeIsland_House1_EventScript_Lostelle::
	lock
	faceplayer
	checkplayergender
	call_if_eq VAR_RESULT, MALE, TwoIsland_JoyfulGameCorner_EventScript_BigGuy
	call_if_eq VAR_RESULT, FEMALE, TwoIsland_JoyfulGameCorner_EventScript_BigGirl
	msgbox ThreeIsland_House1_Text_YoureAlwaysSoCool
	release
	end

ThreeIsland_House1_Text_YoureAlwaysSoCool:
	.string "LOSTELLE: Hi, {PLAYER}!\n"
	.string "You're always so cool!\p"
	.string "I'll make lunch for you, too, one\n"
	.string "day, {PLAYER}.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_House1, translated by tools/ditto/import_frlg_events.py.

ThreeIsland_House1_MapScripts::
	.byte 0

ThreeIsland_House1_EventScript_DisplayCase::
	msgbox ThreeIsland_House1_Text_RareRocksGemsDisplayed, MSGBOX_SIGN
	end

ThreeIsland_House1_Text_RareRocksGemsDisplayed:
	.string "Rare rocks and gems are displayed.$"
@ END ditto:import_frlg_events
