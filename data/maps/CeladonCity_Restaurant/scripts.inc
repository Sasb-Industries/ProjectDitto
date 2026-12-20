@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Restaurant, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Restaurant_MapScripts::
	.byte 0

CeladonCity_Restaurant_EventScript_Chef::
	msgbox CeladonCity_Restaurant_Text_TakingBreakRightNow, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_Woman::
	msgbox CeladonCity_Restaurant_Text_OftenGoToDrugstore, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_FatMan::
	msgbox CeladonCity_Restaurant_Text_ManLostItAllAtSlots, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed CeladonCity_Restaurant_EventScript_CoinCaseMan)
CeladonCity_Restaurant_EventScript_CoinCaseMan::
	msgbox CeladonCity_Restaurant_Text_TakeThisImBusted_Placeholder, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_WorkerM::
	msgbox CeladonCity_Restaurant_Text_PsstBasementUnderGameCorner, MSGBOX_NPC
	end

CeladonCity_Restaurant_Text_TakingBreakRightNow:
	.string "Hi!\p"
	.string "Sorry, but we're taking a break\n"
	.string "right now.$"

CeladonCity_Restaurant_Text_OftenGoToDrugstore:
	.string "My POKéMON are weak, so I often\n"
	.string "have to go to the DRUGSTORE.$"

CeladonCity_Restaurant_Text_ManLostItAllAtSlots:
	.string "Munch…\p"
	.string "The man at that table lost it all\n"
	.string "at the slots.$"

CeladonCity_Restaurant_Text_TakeThisImBusted_Placeholder:
	.string "Go ahead! Laugh!\n"
	.string "I'm flat-out busted!$"

CeladonCity_Restaurant_Text_PsstBasementUnderGameCorner:
	.string "Psst! There's a basement under the\n"
	.string "GAME CORNER, I hear.$"
@ END ditto:import_frlg_events
