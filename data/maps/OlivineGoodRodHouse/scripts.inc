@ Project Ditto: the Good Rod guru, hand-scripted from Crystal (johto_scripting.md, area 5).
@ A player who already owns a GOOD ROD or SUPER ROD gets 10 NET BALLs instead (as in Fuchsia's house,
@ substitution, listed for review).
OlivineGoodRodHouse_GoodRodGuru::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_GOOD_ROD_GIFT, OlivineGoodRodHouse_AlreadyGot
	msgbox OlivineGoodRodHouse_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OlivineGoodRodHouse_DontWant
	msgbox OlivineGoodRodHouse_Text_Give, MSGBOX_DEFAULT
	checkitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, TRUE, OlivineGoodRodHouse_Substitute
	checkitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, TRUE, OlivineGoodRodHouse_Substitute
	checkitemspace ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, OlivineGoodRodHouse_NoRoom
	giveitem ITEM_GOOD_ROD
	setflag FLAG_JOHTO_STORY_GOT_GOOD_ROD_GIFT
	msgbox OlivineGoodRodHouse_Text_Gave, MSGBOX_DEFAULT
	release
	end

OlivineGoodRodHouse_Substitute::
	checkitemspace ITEM_NET_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, OlivineGoodRodHouse_NoRoom
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox OlivineGoodRodHouse_Text_AlreadyHaveARod, MSGBOX_DEFAULT
	giveitem ITEM_NET_BALL, 10
	setflag FLAG_JOHTO_STORY_GOT_GOOD_ROD_GIFT
	msgbox OlivineGoodRodHouse_Text_Gave, MSGBOX_DEFAULT
	release
	end

OlivineGoodRodHouse_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

OlivineGoodRodHouse_DontWant::
	msgbox OlivineGoodRodHouse_Text_DontWant, MSGBOX_DEFAULT
	release
	end

OlivineGoodRodHouse_AlreadyGot::
	msgbox OlivineGoodRodHouse_Text_Have, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
OlivineGoodRodHouse_Text_AlreadyHaveARod:
	.string "You have a fine ROD already!\p"
	.string "Then take these NET BALLS. They're just\n"
	.string "the thing for water POKéMON.$"

OlivineGoodRodHouse_Text_Offer:
	.string "OLIVINE is on the sea!\p"
	.string "And if it's on the sea, there are bound\n"
	.string "to be fish!\p"
	.string "I've fished here for 30 years.\p"
	.string "Would you like to face the sea and fish?$"

OlivineGoodRodHouse_Text_Give:
	.string "Ah, hahah! We have ourselves a new\n"
	.string "angler!$"

OlivineGoodRodHouse_Text_Gave:
	.string "Fish aren't found in the sea alone.\p"
	.string "They go wherever there is water.$"

OlivineGoodRodHouse_Text_DontWant:
	.string "Whaaat? You don't like to fish!?\n"
	.string "Incomprehensible!$"

OlivineGoodRodHouse_Text_Have:
	.string "How are things? Land the big one?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineGoodRodHouse, translated by tools/ditto/import_crystal_events.py.

OlivineGoodRodHouse_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
