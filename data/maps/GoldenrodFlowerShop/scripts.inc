@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodFlowerShop, translated by tools/ditto/import_crystal_events.py.

GoldenrodFlowerShop_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal FlowerShopTeacherScript)
GoldenrodFlowerShop_FlowerShopTeacherScript::
	msgbox GoldenrodFlowerShop_TeacherHeresTheSquirtbottleText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: setevent; Crystal FlowerShopFloriaScript)
GoldenrodFlowerShop_FlowerShopFloriaScript::
	msgbox GoldenrodFlowerShop_FloriaWonderIfSisWillLendWaterBottleText_Placeholder, MSGBOX_NPC
	end

GoldenrodFlowerShop_TeacherHeresTheSquirtbottleText_Placeholder:
	.string "Oh, you're better than WHITNEY…$"

GoldenrodFlowerShop_FloriaWonderIfSisWillLendWaterBottleText_Placeholder:
	.string "When I told my sis about the jiggly\n"
	.string "tree, she told me it's dangerous.$"
@ END ditto:import_crystal_events
