FuchsiaCity_WardensHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: gives HM STRENGTH once.
@ FireRed's Warden spot. The Gold Teeth fetch quest is not built.
@ No flag: HMs cannot be sold or tossed, so the giver checks the bag and the PC.
FuchsiaCity_WardensHouse_EventScript_Warden::
	lock
	faceplayer
	checkitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_WardensHouse_EventScript_Warden_HaveHM
	checkpcitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_WardensHouse_EventScript_Warden_HaveHM
	msgbox FuchsiaCity_WardensHouse_Text_Warden_Intro, MSGBOX_DEFAULT
	giveitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox FuchsiaCity_WardensHouse_Text_Warden_Explain, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_WardensHouse_EventScript_Warden_HaveHM::
	msgbox FuchsiaCity_WardensHouse_Text_Warden_Explain, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_WardensHouse_Text_Warden_Intro:
	.string "I'm the SAFARI ZONE WARDEN.\p"
	.string "I lost my teeth in the SAFARI\n"
	.string "ZONE, but never mind that.\p"
	.string "Take this, it's yours.$"

FuchsiaCity_WardensHouse_Text_Warden_Explain:
	.string "HM04 is STRENGTH. It lets your\n"
	.string "POKéMON push heavy boulders.$"
