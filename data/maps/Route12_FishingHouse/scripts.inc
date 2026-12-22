@ Project Ditto: the Fishing Guru's brother, hand-scripted from FireRed (kanto_scripting.md, area 5).
@ FireRed gives the SUPER ROD. This game's player may already own one from Hoenn, so in that case
@ the brother gives a MYSTIC WATER instead (substitution). Either way the flag is set once.
Route12_FishingHouse_EventScript_FishingGuruBrother::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_SUPER_ROD, Route12_FishingHouse_EventScript_CheckMagikarp
	msgbox Route12_FishingHouse_Text_DoYouLikeToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route12_FishingHouse_EventScript_GiveReward
	msgbox Route12_FishingHouse_Text_OhThatsDisappointing
	release
	end

Route12_FishingHouse_EventScript_GiveReward::
	checkitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, TRUE, Route12_FishingHouse_EventScript_GiveSubstitute
	checkpcitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, TRUE, Route12_FishingHouse_EventScript_GiveSubstitute
	checkitemspace ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, FALSE, Route12_FishingHouse_EventScript_NoRoomForGift
	msgbox Route12_FishingHouse_Text_TakeThisAndFish
	giveitem ITEM_SUPER_ROD
	setflag FLAG_KANTO_GOT_SUPER_ROD
	msgbox Route12_FishingHouse_Text_IfYouCatchBigMagikarpShowMe
	release
	end

Route12_FishingHouse_EventScript_GiveSubstitute::
	checkitemspace ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, Route12_FishingHouse_EventScript_NoRoomForGift
	msgbox Route12_FishingHouse_Text_AlreadyHaveARod
	giveitem ITEM_MYSTIC_WATER
	setflag FLAG_KANTO_GOT_SUPER_ROD
	msgbox Route12_FishingHouse_Text_IfYouCatchBigMagikarpShowMe
	release
	end

Route12_FishingHouse_EventScript_NoRoomForGift::
	msgbox Route12_FishingHouse_Text_NoRoomForGift
	release
	end

Route12_FishingHouse_EventScript_CheckMagikarp::
	special DittoPartyHasMagikarp
	goto_if_eq VAR_RESULT, FALSE, Route12_FishingHouse_EventScript_NoMagikarp
	special GetMagikarpSizeRecordInfo
	msgbox Route12_FishingHouse_Text_OhMagikarpAllowMeToSee
	special ChoosePartyMon
	waitstate
	copyvar VAR_RESULT, VAR_0x8004
	goto_if_eq VAR_RESULT, PARTY_NOTHING_CHOSEN, Route12_FishingHouse_EventScript_Cancel
	special CompareMagikarpSize
	goto_if_eq VAR_RESULT, COMPARE_SIZE_INCORRECT_SPECIES, Route12_FishingHouse_EventScript_NotMagikarp
	goto_if_eq VAR_RESULT, COMPARE_SIZE_LARGER, Route12_FishingHouse_EventScript_NewRecord
	@ Smaller or tied: the first one he measures still earns the NET BALL, as in FireRed.
	goto_if_unset FLAG_KANTO_STORY_MAGIKARP_RECORD, Route12_FishingHouse_EventScript_NewRecord
	msgbox Route12_FishingHouse_Text_HmmXInchesDoesntMeasureUp
	release
	end

Route12_FishingHouse_EventScript_NewRecord::
	setflag FLAG_KANTO_STORY_MAGIKARP_RECORD
	msgbox Route12_FishingHouse_Text_WhoaXInchesTakeThis
	giveitem ITEM_NET_BALL
	goto_if_eq VAR_RESULT, FALSE, Route12_FishingHouse_EventScript_NoRoomForGift
	msgbox Route12_FishingHouse_Text_LookForwardToGreaterRecords
	release
	end

Route12_FishingHouse_EventScript_NoMagikarp::
	msgbox Route12_FishingHouse_Text_TryFishingBringMeMagikarp
	release
	end

Route12_FishingHouse_EventScript_Cancel::
	release
	end

Route12_FishingHouse_EventScript_NotMagikarp::
	msgbox Route12_FishingHouse_Text_DoesntLookLikeMagikarp
	release
	end

Route12_FishingHouse_EventScript_MagikarpRecordSign::
	lockall
	goto_if_set FLAG_KANTO_STORY_MAGIKARP_RECORD, Route12_FishingHouse_EventScript_RecordSet
	msgbox Route12_FishingHouse_Text_BlankChartOfSomeSort
	releaseall
	end

Route12_FishingHouse_EventScript_RecordSet::
	special GetMagikarpSizeRecordInfo
	msgbox Route12_FishingHouse_Text_MostGiganticMagikarpXInches
	releaseall
	end

Route12_FishingHouse_Text_AlreadyHaveARod:
	.string "Grand! I like your style.\n"
	.string "I think we can be friends.\p"
	.string "Ah, but you already carry a fine\n"
	.string "ROD of your own!\p"
	.string "Then take this instead, young\n"
	.string "friend!$"

Route12_FishingHouse_Text_DoYouLikeToFish:
	.string "I'm the FISHING GURU's younger\n"
	.string "brother.\p"
	.string "I simply looove fishing!\n"
	.string "I can't bear to go without.\p"
	.string "Tell me, do you like to fish?$"

Route12_FishingHouse_Text_OhThatsDisappointing:
	.string "Oh…\n"
	.string "That's so disappointing…$"

Route12_FishingHouse_Text_TakeThisAndFish:
	.string "Grand! I like your style.\n"
	.string "I think we can be friends.\p"
	.string "Take this and fish, young friend!$"

Route12_FishingHouse_Text_IfYouCatchBigMagikarpShowMe:
	.string "Fishing is a way of life!\n"
	.string "It is like the finest poetry.\p"
	.string "From the seas to rivers, go out\n"
	.string "and land the big one, my friend.\p"
	.string "Now, I have a request.\p"
	.string "If you catch a big MAGIKARP \n"
	.string "with that ROD, I want to see it.\p"
	.string "As much as I love to fish, I also\n"
	.string "love seeing gigantic MAGIKARP.$"

Route12_FishingHouse_Text_NoRoomForGift:
	.string "Oh, no!\p"
	.string "I had a gift for you, but you have\n"
	.string "no room for it.$"

Route12_FishingHouse_Text_BlankChartOfSomeSort:
	.string "It's a blank chart of some sort.\p"
	.string "It has spaces for writing in\n"
	.string "records of some kind.$"

Route12_FishingHouse_Text_TryFishingBringMeMagikarp:
	.string "Hello there, {PLAYER}!\n"
	.string "Have you been fishing?\p"
	.string "Try fishing with the SUPER ROD in\n"
	.string "any body of water.\p"
	.string "You'll find different POKéMON in\n"
	.string "different places.\p"
	.string "Oh, and don't forget to bring me\n"
	.string "gigantic MAGIKARP.$"

Route12_FishingHouse_Text_OhMagikarpAllowMeToSee:
	.string "Oh? {PLAYER}?\n"
	.string "Why, if it isn't a MAGIKARP!\p"
	.string "Allow me to see it, quick!$"

Route12_FishingHouse_Text_WhoaXInchesTakeThis:
	.string "… … …Whoa!\n"
	.string "{STR_VAR_2} inches!\p"
	.string "You have a rare appreciation for\n"
	.string "the fine, poetic aspects of fishing!\p"
	.string "You must take this.\n"
	.string "I insist!$"

Route12_FishingHouse_Text_LookForwardToGreaterRecords:
	.string "I'll look forward to seeing greater\n"
	.string "records from you!$"

Route12_FishingHouse_Text_HmmXInchesDoesntMeasureUp:
	.string "Hmm…\n"
	.string "This one is {STR_VAR_2} inches long.\p"
	.string "It doesn't measure up to the\n"
	.string "{STR_VAR_3}-inch one you brought before.$"

Route12_FishingHouse_Text_DoesntLookLikeMagikarp:
	.string "Uh… That doesn't look much like\n"
	.string "a MAGIKARP.$"

Route12_FishingHouse_Text_MostGiganticMagikarpXInches:
	.string "The most gigantic MAGIKARP\n"
	.string "I have ever witnessed…\p"
	.string "{STR_VAR_3} inches!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route12_FishingHouse, translated by tools/ditto/import_frlg_events.py.

Route12_FishingHouse_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
