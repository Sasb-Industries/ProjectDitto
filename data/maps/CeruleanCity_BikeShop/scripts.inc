@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity_BikeShop, translated by tools/ditto/import_frlg_events.py.

CeruleanCity_BikeShop_MapScripts::
	.byte 0

CeruleanCity_BikeShop_EventScript_Bicycle::
	msgbox CeruleanCity_BikeShop_Text_ShinyNewBicycle, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: additem; FireRed CeruleanCity_BikeShop_EventScript_Clerk)
CeruleanCity_BikeShop_EventScript_Clerk::
	msgbox CeruleanCity_BikeShop_Text_WelcomeToBikeShop_Placeholder, MSGBOX_NPC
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

CeruleanCity_BikeShop_Text_WelcomeToBikeShop_Placeholder:
	.string "Hi!\n"
	.string "Welcome to our BIKE SHOP.$"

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
