@ Project Ditto: the FISHING GURU. FireRed gives the OLD ROD; a player who already owns one gets a
@ MYSTIC WATER instead (FLAG_KANTO_GOT_OLD_ROD is set either way).
VermilionCity_House1_EventScript_FishingGuru::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_OLD_ROD, VermilionCity_House1_EventScript_AlreadyGotOldRod
	msgbox VermilionCity_House1_Text_ImFishingGuruDoYouLikeToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, VermilionCity_House1_EventScript_GiveOldRod
	msgbox VermilionCity_House1_Text_OhThatsSoDisappointing
	release
	end

VermilionCity_House1_EventScript_AlreadyGotOldRod::
	msgbox VermilionCity_House1_Text_HowAreTheFishBiting
	release
	end

VermilionCity_House1_EventScript_GiveOldRod::
	checkitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_House1_EventScript_GiveMysticWater
	checkitemspace ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_House1_EventScript_NoRoomForOldRod
	msgbox VermilionCity_House1_Text_TakeThisAndFish
	giveitem ITEM_OLD_ROD
	setflag FLAG_KANTO_GOT_OLD_ROD
	msgbox VermilionCity_House1_Text_FishingIsAWayOfLife
	release
	end

VermilionCity_House1_EventScript_GiveMysticWater::
	checkitemspace ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, VermilionCity_House1_EventScript_NoRoomForOldRod
	msgbox VermilionCity_House1_Text_AlreadyHaveARod
	giveitem ITEM_MYSTIC_WATER
	setflag FLAG_KANTO_GOT_OLD_ROD
	msgbox VermilionCity_House1_Text_FishingIsAWayOfLife
	release
	end

VermilionCity_House1_EventScript_NoRoomForOldRod::
	msgbox VermilionCity_House1_Text_NoRoomForNiceGift
	release
	end

VermilionCity_House1_Text_ImFishingGuruDoYouLikeToFish:
	.string "I'm the FISHING GURU!\p"
	.string "I simply looove fishing!\n"
	.string "I can't bear to go without.\p"
	.string "Tell me, do you like to fish?$"

VermilionCity_House1_Text_TakeThisAndFish:
	.string "Grand! I like your style.\n"
	.string "I think we can be friends.\p"
	.string "Take this and fish, young friend!$"

VermilionCity_House1_Text_FishingIsAWayOfLife:
	.string "Fishing is a way of life!\n"
	.string "It is like the finest poetry.\p"
	.string "From the seas to rivers, go out\n"
	.string "and land the big one, my friend.$"

VermilionCity_House1_Text_OhThatsSoDisappointing:
	.string "Oh…\n"
	.string "That's so disappointing…$"

VermilionCity_House1_Text_HowAreTheFishBiting:
	.string "Hello there, {PLAYER}!\p"
	.string "How are the fish biting?$"

VermilionCity_House1_Text_NoRoomForNiceGift:
	.string "Oh, no!\p"
	.string "I had a nice gift for you, but you\n"
	.string "have no room for it!$"

VermilionCity_House1_Text_AlreadyHaveARod:
	.string "Grand! I like your style.\n"
	.string "I see you carry a rod already!\p"
	.string "Then take this instead, young\n"
	.string "friend!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VermilionCity_House1, translated by tools/ditto/import_frlg_events.py.

VermilionCity_House1_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
