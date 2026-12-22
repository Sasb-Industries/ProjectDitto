@ Project Ditto: area 4. The ITEMFINDER man gives QUICK CLAW if the player already owns an ITEMFINDER (the
@ substitute Kanto uses). The radio is flavour text (no radio in this game).
EcruteakItemfinderHouse_EcruteakItemfinderGuy::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_ITEMFINDER_GIFT, EcruteakItemfinderHouse_Explain
	msgbox EcruteakItemfinderHouse_Text_Adventure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EcruteakItemfinderHouse_No
	msgbox EcruteakItemfinderHouse_Text_TrueSpirit, MSGBOX_DEFAULT
	checkitem ITEM_ITEMFINDER
	goto_if_eq VAR_RESULT, TRUE, EcruteakItemfinderHouse_Claw
	checkitemspace ITEM_ITEMFINDER
	goto_if_eq VAR_RESULT, FALSE, EcruteakItemfinderHouse_BagFull
	giveitem ITEM_ITEMFINDER
	setflag FLAG_JOHTO_STORY_GOT_ITEMFINDER_GIFT
	goto EcruteakItemfinderHouse_Explain

EcruteakItemfinderHouse_Claw:
	checkitemspace ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, FALSE, EcruteakItemfinderHouse_BagFull
	giveitem ITEM_QUICK_CLAW
	setflag FLAG_JOHTO_STORY_GOT_ITEMFINDER_GIFT
EcruteakItemfinderHouse_Explain:
	msgbox EcruteakItemfinderHouse_Text_Explain, MSGBOX_DEFAULT
	release
	end

EcruteakItemfinderHouse_No:
	msgbox EcruteakItemfinderHouse_Text_ToEach, MSGBOX_DEFAULT
	release
	end

EcruteakItemfinderHouse_BagFull:
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

EcruteakItemfinderHouse_EcruteakHistoryBook::
	lock
	msgbox EcruteakItemfinderHouse_Text_HistoryBook, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EcruteakItemfinderHouse_CloseBook
	msgbox EcruteakItemfinderHouse_Text_TwoTowers, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EcruteakItemfinderHouse_CloseBook
	msgbox EcruteakItemfinderHouse_Text_ThreeMon, MSGBOX_DEFAULT
EcruteakItemfinderHouse_CloseBook:
	release
	end

EcruteakItemfinderHouse_ItemFinderHouseRadio::
	msgbox EcruteakItemfinderHouse_Text_Radio, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review (no radio shows in this game)
EcruteakItemfinderHouse_Text_Radio:
	.string "It's a radio. It's only playing static.$"

EcruteakItemfinderHouse_Text_Adventure:
	.string "Ah. You're on an adventure with your\n"
	.string "POKéMON?\p"
	.string "Well, what's an adventure without\n"
	.string "treasure hunting?\p"
	.string "Am I right, or am I right?$"

EcruteakItemfinderHouse_Text_TrueSpirit:
	.string "Good! You understand the true spirit\n"
	.string "of adventure.\p"
	.string "I like that! Take this with you.$"

@ Project Ditto: NEW LINE for Sasha's review (covers both the ITEMFINDER and the QUICK CLAW substitute)
EcruteakItemfinderHouse_Text_Explain:
	.string "There are many items lying about that\n"
	.string "aren't obvious.\p"
	.string "An ITEMFINDER can tell you if there\n"
	.string "is one near you.\p"
	.string "Oh yeah--I heard there are items in\n"
	.string "ECRUTEAK's BURNED TOWER.$"

EcruteakItemfinderHouse_Text_ToEach:
	.string "Oh… To each his own, I suppose…$"

EcruteakItemfinderHouse_Text_HistoryBook:
	.string "HISTORY OF ECRUTEAK\p"
	.string "Want to read it?$"

EcruteakItemfinderHouse_Text_TwoTowers:
	.string "In ECRUTEAK, there were two towers.\p"
	.string "Each tower was the roost of powerful\n"
	.string "flying POKéMON.\p"
	.string "But one of the towers burned to the\n"
	.string "ground.\p"
	.string "The two POKéMON haven't been seen\n"
	.string "since…\p"
	.string "Keep reading?$"

EcruteakItemfinderHouse_Text_ThreeMon:
	.string "ECRUTEAK was also home to three\n"
	.string "POKéMON that raced around the town.\p"
	.string "They were said to have been born of\n"
	.string "water, lightning and fire.\p"
	.string "But they could not contain their\n"
	.string "excessive power.\p"
	.string "So they say the three ran like the\n"
	.string "wind off into the grassland.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakItemfinderHouse, translated by tools/ditto/import_crystal_events.py.

EcruteakItemfinderHouse_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
