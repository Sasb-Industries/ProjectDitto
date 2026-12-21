@ Hand-written. In FireRed the clerk sells a BICYCLE for 1,000,000 or swaps a BIKE VOUCHER for
@ one. The player arrives with both bikes already, so he only greets them and admires theirs.
CeruleanCity_BikeShop_EventScript_Clerk::
	lock
	faceplayer
	msgbox CeruleanCity_BikeShop_Text_WelcomeToBikeShop, MSGBOX_DEFAULT
	msgbox CeruleanCity_BikeShop_Text_YouAlreadyHaveBetter, MSGBOX_DEFAULT
	release
	end

CeruleanCity_BikeShop_Text_WelcomeToBikeShop:
	.string "Hi!\n"
	.string "Welcome to our BIKE SHOP.\p"
	.string "Have we got just the BIKE for\n"
	.string "you!$"

CeruleanCity_BikeShop_Text_YouAlreadyHaveBetter:
	.string "…Oh!\n"
	.string "But you already have a BIKE.\p"
	.string "And a better one than anything\n"
	.string "in my shop!\p"
	.string "You can take it out on CYCLING\n"
	.string "ROAD and even into caves!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity_BikeShop, translated by tools/ditto/import_frlg_events.py.

CeruleanCity_BikeShop_MapScripts::
	.byte 0

CeruleanCity_BikeShop_EventScript_Bicycle::
	msgbox CeruleanCity_BikeShop_Text_ShinyNewBicycle, MSGBOX_SIGN
	end

CeruleanCity_BikeShop_EventScript_Youngster::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_BICYCLE, CeruleanCity_BikeShop_EventScript_YoungsterHaveBike
	msgbox CeruleanCity_BikeShop_Text_BikesCoolButExpensive
	release
	end

CeruleanCity_BikeShop_EventScript_YoungsterHaveBike::
	msgbox CeruleanCity_BikeShop_Text_WowYourBikeIsCool
	release
	end

CeruleanCity_BikeShop_EventScript_Woman::
	msgbox CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe, MSGBOX_NPC
	end

CeruleanCity_BikeShop_Text_ShinyNewBicycle:
	.string "A shiny new BICYCLE!$"

CeruleanCity_BikeShop_Text_BikesCoolButExpensive:
	.string "These bikes are cool, but they're\n"
	.string "way expensive!$"

CeruleanCity_BikeShop_Text_WowYourBikeIsCool:
	.string "Wow.\n"
	.string "Your BIKE is really cool!$"

CeruleanCity_BikeShop_Text_CityBikeGoodEnoughForMe:
	.string "A plain city bike is good enough\n"
	.string "for me.\p"
	.string "After all, you can't put a shopping\n"
	.string "basket on a mountain bike.$"
@ END ditto:import_frlg_events
