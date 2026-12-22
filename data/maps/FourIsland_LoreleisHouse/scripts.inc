@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FourIsland_LoreleisHouse, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION FourIsland_LoreleisHouse_OnTransition

FourIsland_LoreleisHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on FLAG_DEFEATED_ROCKETS_IN_WAREHOUSE; FireRed FourIsland_LoreleisHouse_EventScript_Lorelei)
FourIsland_LoreleisHouse_EventScript_Lorelei::
	msgbox FourIsland_LoreleisHouse_Text_IfAnythingWereToHappenToIsland_Placeholder, MSGBOX_NPC
	end

FourIsland_LoreleisHouse_EventScript_Doll::
	lock
	msgbox FourIsland_LoreleisHouse_Text_StuffedMonDollsGalore
	release
	end

FourIsland_LoreleisHouse_Text_IfAnythingWereToHappenToIsland_Placeholder:
	.string "LORELEI: There's something weighing\n"
	.string "heavily on my mind.$"

FourIsland_LoreleisHouse_Text_StuffedMonDollsGalore:
	.string "Stuffed POKéMON dolls galore!$"
@ END ditto:import_frlg_events
