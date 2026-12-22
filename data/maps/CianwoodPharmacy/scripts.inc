@ Project Ditto: Cianwood Pharmacy, hand-scripted from Crystal (johto_scripting.md, area 5).
@ Once Jasmine has explained AMPHY's sickness the pharmacist gives the SECRETPOTION (once); every other
@ time (and before that) he is a Mart with Crystal's stock.

CianwoodPharmacy_CianwoodPharmacist::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_SECRET_POTION, CianwoodPharmacy_Mart
	goto_if_unset FLAG_JOHTO_STORY_JASMINE_EXPLAINED_AMPHY, CianwoodPharmacy_Mart
	msgbox CianwoodPharmacy_Text_GiveSecretPotion, MSGBOX_DEFAULT
	checkitemspace ITEM_SECRET_POTION
	goto_if_eq VAR_RESULT, FALSE, CianwoodPharmacy_NoRoomForPotion
	giveitem ITEM_SECRET_POTION
	setflag FLAG_JOHTO_STORY_GOT_SECRET_POTION
	msgbox CianwoodPharmacy_Text_DescribeSecretPotion, MSGBOX_DEFAULT
	release
	end

CianwoodPharmacy_NoRoomForPotion::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

CianwoodPharmacy_Mart::
	message gText_HowMayIServeYou
	waitmessage
	pokemart CianwoodPharmacy_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
CianwoodPharmacy_Items:
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	pokemartlistend

CianwoodPharmacy_Text_GiveSecretPotion:
	.string "Your POKéMON appear to be fine.\p"
	.string "Is something worrying you?\p"
	.string "…\p"
	.string "The LIGHTHOUSE POKéMON is in trouble?\p"
	.string "I got it!\p"
	.string "This ought to do the trick.$"

CianwoodPharmacy_Text_DescribeSecretPotion:
	.string "My SECRETPOTION is a tad too strong.\p"
	.string "I only offer it in an emergency.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodPharmacy, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): CianwoodPharmacyNoopScene

CianwoodPharmacy_MapScripts::
	.byte 0

CianwoodPharmacy_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf
@ END ditto:import_crystal_events
