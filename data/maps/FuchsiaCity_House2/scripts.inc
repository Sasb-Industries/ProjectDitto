@ Project Ditto: the Fishing Guru's other brother, hand-scripted from FireRed (kanto_scripting.md, area 5).
@ FireRed gives the GOOD ROD. A player who already owns a GOOD ROD or a SUPER ROD gets 10 NET BALLs
@ instead (substitution). The once-only flag is FireRed's FLAG_KANTO_GOT_GOOD_ROD.
FuchsiaCity_House2_EventScript_FishingGurusBrother::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_GOOD_ROD, FuchsiaCity_House2_EventScript_AlreadyGotGoodRod
	msgbox FuchsiaCity_House2_Text_DoYouLikeToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FuchsiaCity_House2_EventScript_GiveGoodRod
	msgbox FuchsiaCity_House2_Text_OhThatsDisappointing
	release
	end

FuchsiaCity_House2_EventScript_AlreadyGotGoodRod::
	msgbox FuchsiaCity_House2_Text_HowAreTheFishBiting
	release
	end

FuchsiaCity_House2_EventScript_GiveGoodRod::
	msgbox FuchsiaCity_House2_Text_LikeYourStyleTakeThis
	checkitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_House2_EventScript_GiveSubstitute
	checkitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_House2_EventScript_GiveSubstitute
	checkitemspace ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_House2_EventScript_NoRoomForGoodRod
	giveitem ITEM_GOOD_ROD
	setflag FLAG_KANTO_GOT_GOOD_ROD
	msgbox FuchsiaCity_House2_Text_GoodRodCanCatchBetterMons
	release
	end

FuchsiaCity_House2_EventScript_GiveSubstitute::
	checkitemspace ITEM_NET_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_House2_EventScript_NoRoomForGoodRod
	msgbox FuchsiaCity_House2_Text_AlreadyHaveARod
	giveitem ITEM_NET_BALL, 10
	setflag FLAG_KANTO_GOT_GOOD_ROD
	msgbox FuchsiaCity_House2_Text_HowAreTheFishBiting
	release
	end

FuchsiaCity_House2_EventScript_NoRoomForGoodRod::
	msgbox FuchsiaCity_House2_Text_YouHaveNoRoomForGift
	release
	end

FuchsiaCity_House2_Text_AlreadyHaveARod:
	.string "But you already have a fine ROD\n"
	.string "of your own!\p"
	.string "Then take these NET BALLS instead.\n"
	.string "They're perfect for the water.$"

FuchsiaCity_House2_Text_DoYouLikeToFish:
	.string "I'm the FISHING GURU's older\n"
	.string "brother.\p"
	.string "I simply looove fishing!\n"
	.string "I can't bear to go without.\p"
	.string "Tell me, do you like to fish?$"

FuchsiaCity_House2_Text_LikeYourStyleTakeThis:
	.string "Grand! I like your style.\n"
	.string "I think we can be friends.\p"
	.string "Take this and fish, young friend!$"

FuchsiaCity_House2_Text_GoodRodCanCatchBetterMons:
	.string "Fishing is a way of life!\n"
	.string "It is like the finest poetry.\p"
	.string "A crummy OLD ROD could only catch\n"
	.string "MAGIKARP, yes?\p"
	.string "But with a GOOD ROD, you can\n"
	.string "catch much better POKéMON.$"

FuchsiaCity_House2_Text_OhThatsDisappointing:
	.string "Oh…\n"
	.string "That's so disappointing…$"

FuchsiaCity_House2_Text_HowAreTheFishBiting:
	.string "Hello there, {PLAYER}!\p"
	.string "How are the fish biting?$"

FuchsiaCity_House2_Text_YouHaveNoRoomForGift:
	.string "Oh, no!\p"
	.string "I had a gift for you, but you have\n"
	.string "no room for it!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity_House2, translated by tools/ditto/import_frlg_events.py.

FuchsiaCity_House2_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
