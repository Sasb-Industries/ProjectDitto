@ Project Ditto: the SAFARI ZONE WARDEN (Sasha, 2026-12-30). Without his GOLD TEETH nobody can understand
@ him; they are the prize in the SECRET HOUSE (SafariZone_SecretHouse), and he gives HM04 STRENGTH for them.
@ No flag: HMs cannot be sold or tossed, so he checks the bag and the PC. A save from before the quest may
@ already have STRENGTH: he talks normally then, and still takes the teeth.
FuchsiaCity_WardensHouse_EventScript_Warden::
	lock
	faceplayer
	checkitem ITEM_GOLD_TEETH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_WardensHouse_EventScript_Warden_ReturnTeeth
	checkitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_WardensHouse_EventScript_Warden_HaveHM
	checkpcitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_WardensHouse_EventScript_Warden_HaveHM
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox FuchsiaCity_WardensHouse_Text_Warden_Mumble, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_WardensHouse_EventScript_Warden_ReturnTeeth::
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox FuchsiaCity_WardensHouse_Text_Warden_GaveTeeth, MSGBOX_DEFAULT
	msgbox FuchsiaCity_WardensHouse_Text_Warden_Thanks, MSGBOX_DEFAULT
	checkitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_WardensHouse_EventScript_Warden_TakeTeeth
	checkpcitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_WardensHouse_EventScript_Warden_TakeTeeth
	msgbox FuchsiaCity_WardensHouse_Text_Warden_Reward, MSGBOX_DEFAULT
	giveitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
FuchsiaCity_WardensHouse_EventScript_Warden_TakeTeeth::
	removeitem ITEM_GOLD_TEETH
FuchsiaCity_WardensHouse_EventScript_Warden_HaveHM::
	msgbox FuchsiaCity_WardensHouse_Text_Warden_Explain, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_WardensHouse_Text_Warden_Mumble:
	.string "WARDEN: Mmf! Foo hah ho fee\n"
	.string "hoo mah heef!\p"
	.string "…He seems to be upset about\n"
	.string "something.$"

FuchsiaCity_WardensHouse_Text_Warden_GaveTeeth:
	.string "WARDEN: Hoof? Ah hah… Mah heef!\p"
	.string "{PLAYER} handed over the\n"
	.string "GOLD TEETH.\p"
	.string "The WARDEN popped them right in!$"

FuchsiaCity_WardensHouse_Text_Warden_Thanks:
	.string "WARDEN: Ahh, much better!\p"
	.string "Nobody has understood a word\n"
	.string "I've said in weeks!\p"
	.string "I told my staff to find a fabulous\n"
	.string "prize for the SECRET HOUSE…\p"
	.string "And they gave away MY TEETH?!$"

FuchsiaCity_WardensHouse_Text_Warden_Reward:
	.string "You deserve a proper prize.\n"
	.string "Here, take this!$"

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
