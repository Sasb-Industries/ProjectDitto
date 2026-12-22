@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_House1, translated by tools/ditto/import_frlg_events.py.

ThreeIsland_House1_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special BufferBigGuyOrBigGirlString; FireRed ThreeIsland_House1_EventScript_Lostelle)
ThreeIsland_House1_EventScript_Lostelle::
	msgbox ThreeIsland_House1_Text_YoureAlwaysSoCool_Placeholder, MSGBOX_NPC
	end

ThreeIsland_House1_EventScript_DisplayCase::
	msgbox ThreeIsland_House1_Text_RareRocksGemsDisplayed, MSGBOX_SIGN
	end

ThreeIsland_House1_Text_YoureAlwaysSoCool_Placeholder:
	.string "LOSTELLE: Hi, {PLAYER}!\n"
	.string "You're always so cool!$"

ThreeIsland_House1_Text_RareRocksGemsDisplayed:
	.string "Rare rocks and gems are displayed.$"
@ END ditto:import_frlg_events
