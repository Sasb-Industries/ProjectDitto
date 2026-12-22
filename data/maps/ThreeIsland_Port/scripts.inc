@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_Port, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_Port_OnTransition

ThreeIsland_Port_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed ThreeIsland_Port_EventScript_Woman)
ThreeIsland_Port_EventScript_Woman::
	msgbox ThreeIsland_Port_Text_IllCallThePolice_Placeholder, MSGBOX_NPC
	end

ThreeIsland_Port_EventScript_Biker1::
	msgbox ThreeIsland_Port_Text_WereKantoRiderFederation, MSGBOX_NPC
	end

ThreeIsland_Port_EventScript_Biker2::
	lock
	msgbox ThreeIsland_Port_Text_ForkOverMoney
	release
	end

ThreeIsland_Port_Text_IllCallThePolice_Placeholder:
	.string "Aiyeeh!$"

ThreeIsland_Port_Text_WereKantoRiderFederation:
	.string "We're the KANTO RIDER FEDERATION!\n"
	.string "Vroom! Vavavavooom! Vroom!\p"
	.string "My bike's wimpy, so I have to\n"
	.string "make exhaust noises myself!$"

ThreeIsland_Port_Text_ForkOverMoney:
	.string "Hey, hey, lady!\n"
	.string "Fork over some spending money!$"
@ END ditto:import_frlg_events
