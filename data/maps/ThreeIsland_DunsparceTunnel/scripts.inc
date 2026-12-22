@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_DunsparceTunnel, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_DunsparceTunnel_OnTransition

ThreeIsland_DunsparceTunnel_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: specialvar IsNationalPokedexEnabled; FireRed ThreeIsland_DunsparceTunnel_EventScript_Prospector)
ThreeIsland_DunsparceTunnel_EventScript_Prospector::
	msgbox ThreeIsland_DunsparceTunnel_Text_ProspectingForGold_Placeholder, MSGBOX_NPC
	end

ThreeIsland_DunsparceTunnel_Text_ProspectingForGold_Placeholder:
	.string "Hey, there!\n"
	.string "How's it going?$"
@ END ditto:import_frlg_events
