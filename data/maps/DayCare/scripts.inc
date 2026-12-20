@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DayCare, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, DayCareEggCheckCallback

DayCare_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special GiveOddEgg; Crystal DayCareManScript_Inside)
DayCare_ManScript_Inside::
	msgbox DayCare_ManText_GiveOddEgg_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DayCareLady; Crystal DayCareLadyScript)
DayCare_LadyScript::
	msgbox DayCare_Text_GrampsLookingForYou_Placeholder, MSGBOX_NPC
	end

DayCare_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

DayCare_ManText_GiveOddEgg_Placeholder:
	.string "I'm the DAY-CARE MAN.$"

DayCare_Text_GrampsLookingForYou_Placeholder:
	.string "Gramps was looking for you.$"
@ END ditto:import_crystal_events
