@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route39Farmhouse, translated by tools/ditto/import_crystal_events.py.

Route39Farmhouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special PlaceMoneyTopRight; Crystal PokefanM_DairyFarmer)
Route39Farmhouse_PokefanM_DairyFarmer::
	msgbox Route39Farmhouse_FarmerMText_SickCow_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal PokefanF_SnoreFarmer)
Route39Farmhouse_PokefanF_SnoreFarmer::
	msgbox Route39Farmhouse_FarmerFText_InTrouble_Placeholder, MSGBOX_NPC
	end

Route39Farmhouse_FarmhouseBookshelf::
	goto DittoJohto_EventScript_PictureBookshelf

Route39Farmhouse_FarmerMText_SickCow_Placeholder:
	.string "My MILTANK ain't givin' me milk n'more.$"

Route39Farmhouse_FarmerFText_InTrouble_Placeholder:
	.string "Our milk even goes out to KANTO.$"
@ END ditto:import_crystal_events
