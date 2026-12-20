DarkCaveBlackthornEntrance_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DarkCaveBlackthornEntrance, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal DarkCaveBlackthornEntrancePharmacistScript)
DarkCaveBlackthornEntrance_PharmacistScript::
	msgbox DarkCaveBlackthornEntrance_PharmacistText1_Placeholder, MSGBOX_NPC
	end

DarkCaveBlackthornEntrance_Revive::
	finditem ITEM_REVIVE
	end

DarkCaveBlackthornEntrance_PharmacistText1_Placeholder:
	.string "Whoa! You startled me there!$"
@ END ditto:import_crystal_events
