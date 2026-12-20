@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route12_FishingHouse, translated by tools/ditto/import_frlg_events.py.

Route12_FishingHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (party menu service: special ChoosePartyMon; FireRed Route12_FishingHouse_EventScript_FishingGuruBrother)
Route12_FishingHouse_EventScript_FishingGuruBrother::
	msgbox Route12_FishingHouse_Text_DoYouLikeToFish_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (FireRed special: special GetMagikarpSizeRecordInfo; FireRed Route12_FishingHouse_EventScript_MagikarpRecordSign)
Route12_FishingHouse_EventScript_MagikarpRecordSign::
	msgbox Route12_FishingHouse_Text_BlankChartOfSomeSort_Placeholder, MSGBOX_SIGN
	end

Route12_FishingHouse_Text_DoYouLikeToFish_Placeholder:
	.string "I'm the FISHING GURU's younger\n"
	.string "brother.$"

Route12_FishingHouse_Text_BlankChartOfSomeSort_Placeholder:
	.string "It's a blank chart of some sort.$"
@ END ditto:import_frlg_events
