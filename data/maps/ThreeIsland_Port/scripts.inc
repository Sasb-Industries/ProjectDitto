
ThreeIsland_Port_EventScript_Woman::
	lock
	faceplayer
	goto_if_ge VAR_KANTO_SEVII, 6, ThreeIsland_Port_EventScript_WomanFound
	goto_if_eq VAR_KANTO_SEVII_BIKERS, 4, ThreeIsland_Port_EventScript_WomanGone
	msgbox ThreeIsland_Port_Text_IllCallThePolice
	release
	end

ThreeIsland_Port_EventScript_WomanFound::
	msgbox ThreeIsland_Port_Text_EverythingTurnedOutForBest
	release
	end

ThreeIsland_Port_EventScript_WomanGone::
	msgbox ThreeIsland_Port_Text_ThankGoodnessBikersGone
	release
	end

ThreeIsland_Port_Text_IllCallThePolice:
	.string "Aiyeeh!\p"
	.string "Wh-who are you?!\n"
	.string "I… I'll call the police!$"

ThreeIsland_Port_Text_EverythingTurnedOutForBest:
	.string "Those BIKERS ran off, and\n"
	.string "LOSTELLE was found safe.\p"
	.string "Everything turned out for the best!$"

ThreeIsland_Port_Text_ThankGoodnessBikersGone:
	.string "Those BIKERS…\n"
	.string "Are they gone?\p"
	.string "Oh, thank goodness!\n"
	.string "They certainly had me terrified!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_Port, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_Port_OnTransition

ThreeIsland_Port_MapScripts::
	.byte 0

ThreeIsland_Port_EventScript_Biker1::
	msgbox ThreeIsland_Port_Text_WereKantoRiderFederation, MSGBOX_NPC
	end

ThreeIsland_Port_EventScript_Biker2::
	lock
	msgbox ThreeIsland_Port_Text_ForkOverMoney
	release
	end

ThreeIsland_Port_Text_WereKantoRiderFederation:
	.string "We're the KANTO RIDER FEDERATION!\n"
	.string "Vroom! Vavavavooom! Vroom!\p"
	.string "My bike's wimpy, so I have to\n"
	.string "make exhaust noises myself!$"

ThreeIsland_Port_Text_ForkOverMoney:
	.string "Hey, hey, lady!\n"
	.string "Fork over some spending money!$"
@ END ditto:import_frlg_events
