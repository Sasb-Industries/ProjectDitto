@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SixIsland_WaterPath_House1, translated by tools/ditto/import_frlg_events.py.

SixIsland_WaterPath_House1_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (party menu service: special ChoosePartyMon; FireRed SixIsland_WaterPath_House1_EventScript_Beauty)
SixIsland_WaterPath_House1_EventScript_Beauty::
	msgbox SixIsland_WaterPath_House1_Text_MayIMeasureHeracross_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (FireRed special: special GetHeracrossSizeRecordInfo; FireRed SixIsland_WaterPath_House1_EventScript_SizeRecord)
SixIsland_WaterPath_House1_EventScript_SizeRecord::
	msgbox SixIsland_WaterPath_House1_Text_BlankChartOfSomeSort_Placeholder, MSGBOX_SIGN
	end

SixIsland_WaterPath_House1_Text_MayIMeasureHeracross_Placeholder:
	.string "Eeeeek!\n"
	.string "That's a HERACROSS!$"

SixIsland_WaterPath_House1_Text_BlankChartOfSomeSort_Placeholder:
	.string "It's a blank chart of some sort.$"
@ END ditto:import_frlg_events
