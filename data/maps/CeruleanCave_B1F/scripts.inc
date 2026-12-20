@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCave_B1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME CeruleanCave_B1F_OnResume; MAP_SCRIPT_ON_TRANSITION CeruleanCave_B1F_OnTransition

CeruleanCave_B1F_MapScripts::
	.byte 0

CeruleanCave_B1F_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end

CeruleanCave_B1F_EventScript_ItemMaxRevive::
	finditem ITEM_MAX_REVIVE
	end

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed CeruleanCave_B1F_EventScript_Mewtwo)
CeruleanCave_B1F_EventScript_Mewtwo::
	msgbox CeruleanCave_B1F_Text_Mew_Placeholder, MSGBOX_NPC
	end

CeruleanCave_B1F_Text_Mew_Placeholder:
	.string "Mew!$"
@ END ditto:import_frlg_events
