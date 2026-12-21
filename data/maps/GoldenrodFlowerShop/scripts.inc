@ Hand-written (Project Ditto, Johto area 3). Floria's sister gives the SQUIRTBOTTLE once the player has met
@ Floria on Route 36, talked to her here and holds the PLAINBADGE (Crystal's order). It is the key item
@ ITEM_SQUIRT_BOTTLE, which Route 36's Sudowoodo needs. The hide flags move Floria between here and the tree.

GoldenrodFlowerShop_FlowerShopTeacherScript::
	lock
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO, GoldenrodFlowerShop_EventScript_TeacherLalala
	goto_if_set FLAG_JOHTO_STORY_GOT_SQUIRT_BOTTLE, GoldenrodFlowerShop_EventScript_TeacherGotBottle
	goto_if_unset FLAG_JOHTO_STORY_MET_FLORIA, GoldenrodFlowerShop_EventScript_TeacherHaventMetFloria
	goto_if_unset FLAG_JOHTO_STORY_TALKED_TO_FLORIA_SHOP, GoldenrodFlowerShop_EventScript_TeacherLalala
	goto_if_unset FLAG_BADGE_JOHTO_3_GET, GoldenrodFlowerShop_EventScript_TeacherNoPlainBadge
	faceplayer
	msgbox GoldenrodFlowerShop_Text_HeresTheSquirtbottle, MSGBOX_DEFAULT
	checkitemspace ITEM_SQUIRT_BOTTLE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodFlowerShop_EventScript_NoRoom
	giveitem ITEM_SQUIRT_BOTTLE
	setflag FLAG_JOHTO_STORY_GOT_SQUIRT_BOTTLE
	@ Crystal: Floria goes back to the flower shop, away from the tree
	setflag FLAG_JOHTO_HIDE_FLORIA_AT_SUDOWOODO
	clearflag FLAG_JOHTO_HIDE_FLORIA_AT_FLOWER_SHOP
	release
	end

GoldenrodFlowerShop_EventScript_NoRoom::
	msgbox GoldenrodFlowerShop_Text_BagFull, MSGBOX_DEFAULT
	release
	end

GoldenrodFlowerShop_EventScript_TeacherLalala::
	applymovement 1, Common_Movement_FaceRight
	waitmovement 0
	msgbox GoldenrodFlowerShop_Text_Lalala, MSGBOX_DEFAULT
	release
	end

GoldenrodFlowerShop_EventScript_TeacherGotBottle::
	faceplayer
	msgbox GoldenrodFlowerShop_Text_DontDoAnythingDangerous, MSGBOX_DEFAULT
	release
	end

GoldenrodFlowerShop_EventScript_TeacherNoPlainBadge::
	faceplayer
	msgbox GoldenrodFlowerShop_Text_AskWantToBorrowBottle, MSGBOX_DEFAULT
	release
	end

GoldenrodFlowerShop_EventScript_TeacherHaventMetFloria::
	faceplayer
	msgbox GoldenrodFlowerShop_Text_SisterWentToSeeTree, MSGBOX_DEFAULT
	release
	end

GoldenrodFlowerShop_FlowerShopFloriaScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO, GoldenrodFlowerShop_EventScript_FloriaWasAMon
	goto_if_set FLAG_JOHTO_STORY_GOT_SQUIRT_BOTTLE, GoldenrodFlowerShop_EventScript_FloriaYouBeatWhitney
	msgbox GoldenrodFlowerShop_Text_FloriaWonderIfSisWillLend, MSGBOX_DEFAULT
	@ Crystal: she runs back to the tree to wait; she is not in the shop on the next visit
	setflag FLAG_JOHTO_STORY_TALKED_TO_FLORIA_SHOP
	setflag FLAG_JOHTO_HIDE_FLORIA_AT_FLOWER_SHOP
	clearflag FLAG_JOHTO_HIDE_FLORIA_AT_SUDOWOODO
	release
	end

GoldenrodFlowerShop_EventScript_FloriaYouBeatWhitney::
	msgbox GoldenrodFlowerShop_Text_FloriaYouBeatWhitney, MSGBOX_DEFAULT
	release
	end

GoldenrodFlowerShop_EventScript_FloriaWasAMon::
	msgbox GoldenrodFlowerShop_Text_FloriaItReallyWasAMon, MSGBOX_DEFAULT
	release
	end

GoldenrodFlowerShop_Text_BagFull:
	.string "Your BAG is full. Make some room and\n"
	.string "come back.$"
GoldenrodFlowerShop_Text_SisterWentToSeeTree:
	.string "Have you seen that wiggly tree that's\n"
	.string "growing on ROUTE 36?\p"
	.string "My little sister got all excited and\n"
	.string "went to see it…\p"
	.string "I'm worried… Isn't it dangerous?$"

GoldenrodFlowerShop_Text_AskWantToBorrowBottle:
	.string "Do you want to borrow the water bottle\n"
	.string "too? I don't want you doing anything\l"
	.string "dangerous with it.$"

GoldenrodFlowerShop_Text_HeresTheSquirtbottle:
	.string "Oh, you're better than WHITNEY…\p"
	.string "You'll be OK, then. Here's the\n"
	.string "SQUIRTBOTTLE!$"

GoldenrodFlowerShop_Text_DontDoAnythingDangerous:
	.string "Don't do anything too dangerous!$"

GoldenrodFlowerShop_Text_Lalala:
	.string "Lalala lalalala. Have plenty of water, my\n"
	.string "lovely!$"

GoldenrodFlowerShop_Text_FloriaWonderIfSisWillLend:
	.string "When I told my sis about the jiggly\n"
	.string "tree, she told me it's dangerous.\p"
	.string "If I beat WHITNEY, I wonder if she'll\n"
	.string "lend me her water bottle…$"

GoldenrodFlowerShop_Text_FloriaYouBeatWhitney:
	.string "Wow, you beat WHITNEY? Cool!$"

GoldenrodFlowerShop_Text_FloriaItReallyWasAMon:
	.string "So it really was a POKéMON!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodFlowerShop, translated by tools/ditto/import_crystal_events.py.

GoldenrodFlowerShop_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
