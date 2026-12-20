@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakItemfinderHouse, translated by tools/ditto/import_crystal_events.py.

EcruteakItemfinderHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal EcruteakItemfinderGuy)
EcruteakItemfinderHouse_EcruteakItemfinderGuy::
	msgbox EcruteakItemfinderHouse_EcruteakItemfinderAdventureText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: iftrue; Crystal EcruteakHistoryBook)
EcruteakItemfinderHouse_EcruteakHistoryBook::
	msgbox EcruteakItemfinderHouse_EcruteakHistoryBookText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (standard script Radio2Script; Crystal ItemFinderHouseRadio)
EcruteakItemfinderHouse_ItemFinderHouseRadio::
	end

EcruteakItemfinderHouse_EcruteakItemfinderAdventureText_Placeholder:
	.string "Ah. You're on an adventure with your\n"
	.string "POKéMON?$"

EcruteakItemfinderHouse_EcruteakHistoryBookText_Placeholder:
	.string "HISTORY OF ECRUTEAK Want to read it?$"
@ END ditto:import_crystal_events
