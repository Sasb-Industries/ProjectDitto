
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

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity_WardensHouse, translated by tools/ditto/import_frlg_events.py.

FuchsiaCity_WardensHouse_MapScripts::
	.byte 0

FuchsiaCity_WardensHouse_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end

FuchsiaCity_WardensHouse_EventScript_PokemonJournalKoga::
	lock
	faceplayer
	msgbox FuchsiaCity_WardensHouse_PokemonJournal_Text_SpecialFeatureKoga
	release
	end

FuchsiaCity_WardensHouse_EventScript_DisplaySign2::
	msgbox FuchsiaCity_WardensHouse_Text_OldMonMerchandiseOnDisplay, MSGBOX_SIGN
	end

FuchsiaCity_WardensHouse_EventScript_DisplaySign1::
	msgbox FuchsiaCity_WardensHouse_Text_MonPhotosFossilsOnDisplay, MSGBOX_SIGN
	end

FuchsiaCity_WardensHouse_PokemonJournal_Text_SpecialFeatureKoga:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: FUCHSIA GYM\n"
	.string "LEADER KOGA!\p"
	.string "KOGA is said to have a thorough\n"
	.string "knowledge of medicine.\p"
	.string "He even concocts medicine to nurse\n"
	.string "his POKéMON to health.$"

FuchsiaCity_WardensHouse_Text_OldMonMerchandiseOnDisplay:
	.string "Old POKéMON merchandise is on\n"
	.string "display.$"

FuchsiaCity_WardensHouse_Text_MonPhotosFossilsOnDisplay:
	.string "POKéMON photos and fossils are on\n"
	.string "display.$"
@ END ditto:import_frlg_events
