@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodBikeShop, translated by tools/ditto/import_crystal_events.py.

GoldenrodBikeShop_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; Crystal GoldenrodBikeShopClerkScript)
GoldenrodBikeShop_ClerkScript::
	msgbox GoldenrodBikeShop_ClerkIntroText_Placeholder, MSGBOX_NPC
	end

GoldenrodBikeShop_Bicycle::
	msgbox GoldenrodBikeShop_BicycleText, MSGBOX_SIGN
	end

GoldenrodBikeShop_ClerkIntroText_Placeholder:
	.string "…sigh… I moved here, but I can't sell my\n"
	.string "BICYCLES. Why is that?$"

GoldenrodBikeShop_BicycleText:
	.string "It's a shiny new BICYCLE!$"
@ END ditto:import_crystal_events
