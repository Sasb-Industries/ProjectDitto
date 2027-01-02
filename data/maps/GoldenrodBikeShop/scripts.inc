@ Hand-written (Project Ditto, Johto area 3): Crystal's clerk lends the player a BICYCLE for advertising
@ (a phone-number errand). Gen 3 has two bikes, and the player arrives from Hoenn with one: if so the
@ clerk only talks; if not, he lends the MACH BIKE (a substitute for Crystal's BICYCLE, listed in the
@ area report). The phone number and the later shop calls are gone.
GoldenrodBikeShop_ClerkScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_BIKE_FROM_SHOP, GoldenrodBikeShop_Clerk_GotBicycle
	checkitem ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, TRUE, GoldenrodBikeShop_Clerk_HasBike
	checkitem ITEM_ACRO_BIKE
	goto_if_eq VAR_RESULT, TRUE, GoldenrodBikeShop_Clerk_HasBike
	msgbox GoldenrodBikeShop_Text_ClerkIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodBikeShop_Clerk_Refused
	msgbox GoldenrodBikeShop_Text_ClerkAgreed, MSGBOX_DEFAULT
	checkitemspace ITEM_MACH_BIKE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodBikeShop_Clerk_Refused
	giveitem ITEM_MACH_BIKE
	setflag FLAG_JOHTO_STORY_GOT_BIKE_FROM_SHOP
GoldenrodBikeShop_Clerk_GotBicycle::
	msgbox GoldenrodBikeShop_Text_ClerkFirstRate, MSGBOX_DEFAULT
	release
	end

GoldenrodBikeShop_Clerk_HasBike::
	msgbox GoldenrodBikeShop_Text_ClerkHasBike, MSGBOX_DEFAULT
	release
	end

GoldenrodBikeShop_Clerk_Refused::
	msgbox GoldenrodBikeShop_Text_ClerkRefused, MSGBOX_DEFAULT
	release
	end

GoldenrodBikeShop_Text_ClerkIntro:
	.string "…sigh… I moved here, but I can't sell my\n"
	.string "BICYCLES. Why is that?\p"
	.string "Could you ride a BICYCLE and advertise\n"
	.string "for me?$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal's "give me your name and phone number" dropped: no phone)
GoldenrodBikeShop_Text_ClerkAgreed:
	.string "Really? Great!\p"
	.string "I'll loan you a BICYCLE.$"

GoldenrodBikeShop_Text_ClerkFirstRate:
	.string "My BICYCLES are first-rate! You can\n"
	.string "ride them anywhere.$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodBikeShop_Text_ClerkHasBike:
	.string "Oh! That's a nice BIKE you've got. Is it\n"
	.string "from HOENN?\p"
	.string "…sigh… No wonder I can't sell a thing\n"
	.string "to someone like you.\p"
	.string "My BICYCLES are first-rate, too, you\n"
	.string "know.$"

GoldenrodBikeShop_Text_ClerkRefused:
	.string "…sigh… Oh, for the kindness of people…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodBikeShop, translated by tools/ditto/import_crystal_events.py.

GoldenrodBikeShop_MapScripts::
	.byte 0

GoldenrodBikeShop_Bicycle::
	msgbox GoldenrodBikeShop_BicycleText, MSGBOX_SIGN
	end

GoldenrodBikeShop_BicycleText:
	.string "It's a shiny new BICYCLE!$"
@ END ditto:import_crystal_events
