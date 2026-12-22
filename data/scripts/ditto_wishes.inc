@ Project Ditto: Jirachi's seven wishes (docs/ditto/design.md, "Jirachi's seven wishes"). The
@ STARGAZER in Rustboro hands out the STAR CHART, whose list is src/ditto_wishes.c. The wish givers
@ only speak of their wishes once FLAG_JOHTO_WISH_STARTED is set, no wish expires and any order works.
@ The letter, the flowers and the bell are flags, not items, so the key item pocket only holds the CHART.
@ Flags: include/constants/ditto_johto_story.h. Text is generated with the wording below.

@ Jumps to \dest unless every wish is granted.
	.macro goto_if_wishes_left dest:req
	goto_if_unset FLAG_JOHTO_WISH_DONE_TREE, \dest
	goto_if_unset FLAG_JOHTO_WISH_DONE_LETTER, \dest
	goto_if_unset FLAG_JOHTO_WISH_DONE_FLOWERS, \dest
	goto_if_unset FLAG_JOHTO_WISH_DONE_BATTLE, \dest
	goto_if_unset FLAG_JOHTO_WISH_DONE_BELL, \dest
	goto_if_unset FLAG_JOHTO_WISH_DONE_SONG, \dest
	goto_if_unset FLAG_JOHTO_WISH_DONE_SKIES, \dest
	.endm

@ ---- The STARGAZER ----

DittoWish_EventScript_Stargazer::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_WISH_CAUGHT_JIRACHI, DittoWish_EventScript_GazerAfter
	goto_if_set FLAG_JOHTO_WISH_STARTED, DittoWish_EventScript_GazerStarted
	msgbox DittoWish_Text_Gazer_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoWish_EventScript_GazerNo
	msgbox DittoWish_Text_Gazer_Yes, MSGBOX_DEFAULT
	giveitem ITEM_STAR_CHART
	setflag FLAG_JOHTO_WISH_STARTED
	msgbox DittoWish_Text_Gazer_Explain, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_GazerNo::
	msgbox DittoWish_Text_Gazer_No, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_GazerStarted::
	goto_if_wishes_left DittoWish_EventScript_GazerRemind
	msgbox DittoWish_Text_Gazer_AllDone, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_GazerRemind::
	msgbox DittoWish_Text_Gazer_Remind, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_GazerAfter::
	msgbox DittoWish_Text_Gazer_After, MSGBOX_DEFAULT
	release
	end

@ ---- The STAR CHART ----

DittoWish_EventScript_UseChart::
	lockall
	msgbox DittoWish_Text_Chart_Open, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_CAUGHT_JIRACHI, DittoWish_EventScript_ChartMet
	goto_if_wishes_left DittoWish_EventScript_ChartList
	msgbox DittoWish_Text_Chart_AllDone, MSGBOX_DEFAULT
	goto DittoWish_EventScript_ChartList

DittoWish_EventScript_ChartMet::
	msgbox DittoWish_Text_Chart_Met, MSGBOX_DEFAULT
DittoWish_EventScript_ChartList::
	closemessage
	special DittoShowWishList
	switch VAR_RESULT
	case 0, DittoWish_EventScript_Chart1
	case 1, DittoWish_EventScript_Chart2
	case 2, DittoWish_EventScript_Chart3
	case 3, DittoWish_EventScript_Chart4
	case 4, DittoWish_EventScript_Chart5
	case 5, DittoWish_EventScript_Chart6
	case 6, DittoWish_EventScript_Chart7
	releaseall
	end

DittoWish_EventScript_Chart1::
	msgbox DittoWish_Text_Hint1, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_DONE_TREE, DittoWish_EventScript_ChartGranted
	goto DittoWish_EventScript_ChartWaiting

DittoWish_EventScript_Chart2::
	msgbox DittoWish_Text_Hint2, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_DONE_LETTER, DittoWish_EventScript_ChartGranted
	goto DittoWish_EventScript_ChartWaiting

DittoWish_EventScript_Chart3::
	msgbox DittoWish_Text_Hint3, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_DONE_FLOWERS, DittoWish_EventScript_ChartGranted
	goto DittoWish_EventScript_ChartWaiting

DittoWish_EventScript_Chart4::
	msgbox DittoWish_Text_Hint4, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_DONE_BATTLE, DittoWish_EventScript_ChartGranted
	goto DittoWish_EventScript_ChartWaiting

DittoWish_EventScript_Chart5::
	msgbox DittoWish_Text_Hint5, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_DONE_BELL, DittoWish_EventScript_ChartGranted
	goto DittoWish_EventScript_ChartWaiting

DittoWish_EventScript_Chart6::
	msgbox DittoWish_Text_Hint6, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_DONE_SONG, DittoWish_EventScript_ChartGranted
	goto DittoWish_EventScript_ChartWaiting

DittoWish_EventScript_Chart7::
	msgbox DittoWish_Text_Hint7, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_WISH_DONE_SKIES, DittoWish_EventScript_ChartGranted
	goto DittoWish_EventScript_ChartWaiting

DittoWish_EventScript_ChartGranted::
	msgbox DittoWish_Text_Chart_Done, MSGBOX_DEFAULT
	goto DittoWish_EventScript_ChartList

DittoWish_EventScript_ChartWaiting::
	msgbox DittoWish_Text_Chart_Waiting, MSGBOX_DEFAULT
	goto DittoWish_EventScript_ChartList

@ ---- Wish 1: the flower shop owner (Route104_PrettyPetalFlowerShop jumps here once started) ----

DittoWish_EventScript_Flower::
	goto_if_set FLAG_JOHTO_WISH_DONE_TREE, DittoWish_EventScript_FlowerThanks
	goto_if_set FLAG_JOHTO_WISH_TREE_ASKED, DittoWish_EventScript_FlowerCheck
	msgbox DittoWish_Text_Flower_Ask, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_TREE_ASKED
	checkitem ITEM_PINK_APRICORN
	goto_if_eq VAR_RESULT, TRUE, DittoWish_EventScript_FlowerPlant
	goto DittoWish_EventScript_FlowerShop

@ Before her berry talk is over she just goes back to her flowers; after, she still sells.
DittoWish_EventScript_FlowerShop::
	goto_if_set FLAG_TEMP_1, Route104_PrettyPetalFlowerShop_EventScript_SellDecorations
	release
	end

DittoWish_EventScript_FlowerCheck::
	checkitem ITEM_PINK_APRICORN
	goto_if_eq VAR_RESULT, TRUE, DittoWish_EventScript_FlowerPlant
	msgbox DittoWish_Text_Flower_Remind, MSGBOX_DEFAULT
	goto DittoWish_EventScript_FlowerShop

DittoWish_EventScript_FlowerPlant::
	msgbox DittoWish_Text_Flower_Plant, MSGBOX_DEFAULT
	removeitem ITEM_PINK_APRICORN
	msgbox DittoWish_Text_Flower_Planted, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	delay 40
	playse SE_M_GRASSWHISTLE
	delay 60
	fadescreen FADE_FROM_BLACK
	setflag FLAG_JOHTO_WISH_DONE_TREE
	msgbox DittoWish_Text_Flower_Grown, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_FlowerThanks::
	msgbox DittoWish_Text_Flower_Thanks, MSGBOX_DEFAULT
	goto Route104_PrettyPetalFlowerShop_EventScript_ShopOwnerNormal

@ The tree beside the shop: there once the wish is granted (Route104_OnTransition).
DittoWish_EventScript_Route104Tree::
	call_if_set FLAG_JOHTO_WISH_DONE_TREE, DittoWish_EventScript_ShowTree
	call_if_unset FLAG_JOHTO_WISH_DONE_TREE, DittoWish_EventScript_HideTree
	return

DittoWish_EventScript_ShowTree::
	clearflag FLAG_JOHTO_WISH_HIDE_TREE
	return

DittoWish_EventScript_HideTree::
	setflag FLAG_JOHTO_WISH_HIDE_TREE
	return

DittoWish_EventScript_Tree::
	msgbox DittoWish_Text_Tree, MSGBOX_SIGN
	end

@ ---- Wish 2: the letter ----

DittoWish_EventScript_Kid::
	lock
	faceplayer
	goto_if_unset FLAG_JOHTO_WISH_STARTED, DittoWish_EventScript_KidPlain
	goto_if_set FLAG_JOHTO_WISH_DONE_LETTER, DittoWish_EventScript_KidThanks
	goto_if_set FLAG_JOHTO_WISH_LETTER_ANSWERED, DittoWish_EventScript_KidAnswer
	goto_if_set FLAG_JOHTO_WISH_LETTER_CARRIED, DittoWish_EventScript_KidWaiting
	msgbox DittoWish_Text_Kid_Ask, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_LETTER_CARRIED
	playfanfare MUS_OBTAIN_ITEM
	msgbox DittoWish_Text_Kid_Gave, MSGBOX_DEFAULT
	waitfanfare
	release
	end

DittoWish_EventScript_KidPlain::
	msgbox DittoWish_Text_Kid_Plain, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_KidWaiting::
	msgbox DittoWish_Text_Kid_Waiting, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_KidAnswer::
	msgbox DittoWish_Text_Kid_Answer, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_DONE_LETTER
	release
	end

DittoWish_EventScript_KidThanks::
	msgbox DittoWish_Text_Kid_Thanks, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_Friend::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_WISH_DONE_LETTER, DittoWish_EventScript_FriendThanks
	goto_if_set FLAG_JOHTO_WISH_LETTER_ANSWERED, DittoWish_EventScript_FriendWaiting
	goto_if_unset FLAG_JOHTO_WISH_LETTER_CARRIED, DittoWish_EventScript_FriendPlain
	msgbox DittoWish_Text_Friend_Get, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_LETTER_ANSWERED
	playfanfare MUS_OBTAIN_ITEM
	msgbox DittoWish_Text_Friend_Gave, MSGBOX_DEFAULT
	waitfanfare
	release
	end

DittoWish_EventScript_FriendPlain::
	msgbox DittoWish_Text_Friend_Plain, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_FriendWaiting::
	msgbox DittoWish_Text_Friend_Waiting, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_FriendThanks::
	msgbox DittoWish_Text_Friend_Thanks, MSGBOX_DEFAULT
	release
	end

@ ---- Wish 3: MR. FUJI's flowers ----

@ Called by MR. FUJI's own script (Lavender's Volunteer House) once the POKé FLUTE has been given.
DittoWish_EventScript_Fuji::
	goto_if_set FLAG_JOHTO_WISH_DONE_FLOWERS, DittoWish_EventScript_FujiThanks
	goto_if_set FLAG_JOHTO_WISH_FLOWERS_ASKED, DittoWish_EventScript_FujiWaiting
	msgbox DittoWish_Text_Fuji_Ask, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_FLOWERS_ASKED
	playfanfare MUS_OBTAIN_ITEM
	msgbox DittoWish_Text_Fuji_Took, MSGBOX_DEFAULT
	waitfanfare
	release
	end

DittoWish_EventScript_FujiWaiting::
	msgbox DittoWish_Text_Fuji_Waiting, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_FujiThanks::
	msgbox DittoWish_Text_Fuji_Thanks, MSGBOX_DEFAULT
	release
	end

@ A grave at the top of Pokémon Tower.
DittoWish_EventScript_Grave::
	lockall
	goto_if_set FLAG_JOHTO_WISH_DONE_FLOWERS, DittoWish_EventScript_GraveAfter
	goto_if_unset FLAG_JOHTO_WISH_FLOWERS_ASKED, DittoWish_EventScript_GraveQuiet
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, DittoWish_EventScript_GraveDay
	msgbox DittoWish_Text_Grave_Lay, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_DONE_FLOWERS
	releaseall
	end

DittoWish_EventScript_GraveQuiet::
	msgbox DittoWish_Text_Grave_Quiet, MSGBOX_DEFAULT
	releaseall
	end

DittoWish_EventScript_GraveDay::
	msgbox DittoWish_Text_Grave_Day, MSGBOX_DEFAULT
	releaseall
	end

DittoWish_EventScript_GraveAfter::
	msgbox DittoWish_Text_Grave_After, MSGBOX_DEFAULT
	releaseall
	end

@ ---- Wish 4: the KIMONO GIRL ----

DittoWish_EventScript_Kimono::
	lock
	faceplayer
	goto_if_unset FLAG_JOHTO_WISH_STARTED, DittoWish_EventScript_KimonoPlain
	goto_if_set FLAG_JOHTO_WISH_DONE_BATTLE, DittoWish_EventScript_KimonoThanks
	msgbox DittoWish_Text_Kimono_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoWish_EventScript_KimonoNo
	closemessage
	trainerbattle_no_intro TRAINER_DITTO_KIMONO_WISH, DittoWish_Text_Kimono_Lose
	setflag FLAG_JOHTO_WISH_DONE_BATTLE
	msgbox DittoWish_Text_Kimono_Done, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_KimonoPlain::
	msgbox DittoWish_Text_Kimono_Plain, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_KimonoNo::
	msgbox DittoWish_Text_Kimono_No, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_KimonoThanks::
	msgbox DittoWish_Text_Kimono_Thanks, MSGBOX_DEFAULT
	release
	end

@ ---- Wish 5: the ship's bell ----

DittoWish_EventScript_Sailor::
	lock
	faceplayer
	goto_if_unset FLAG_JOHTO_WISH_STARTED, DittoWish_EventScript_SailorPlain
	goto_if_set FLAG_JOHTO_WISH_DONE_BELL, DittoWish_EventScript_SailorThanks
	goto_if_set FLAG_JOHTO_WISH_BELL_FOUND, DittoWish_EventScript_SailorRing
	goto_if_set FLAG_JOHTO_WISH_BELL_ASKED, DittoWish_EventScript_SailorWaiting
	msgbox DittoWish_Text_Sailor_Ask, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_BELL_ASKED
	release
	end

DittoWish_EventScript_SailorPlain::
	msgbox DittoWish_Text_Sailor_Plain, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_SailorWaiting::
	msgbox DittoWish_Text_Sailor_Waiting, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_SailorRing::
	playse SE_DING_DONG
	msgbox DittoWish_Text_Sailor_Ring, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_DONE_BELL
	release
	end

DittoWish_EventScript_SailorThanks::
	msgbox DittoWish_Text_Sailor_Thanks, MSGBOX_DEFAULT
	release
	end

@ The bell lies in the CAPTAIN's office only between the sailor's asking and finding it.
DittoWish_EventScript_SetBell::
	setflag FLAG_JOHTO_WISH_HIDE_BELL
	goto_if_unset FLAG_JOHTO_WISH_BELL_ASKED, DittoWish_EventScript_Return
	goto_if_set FLAG_JOHTO_WISH_BELL_FOUND, DittoWish_EventScript_Return
	clearflag FLAG_JOHTO_WISH_HIDE_BELL
DittoWish_EventScript_Return::
	return

DittoWish_EventScript_Bell::
	lock
	playfanfare MUS_OBTAIN_ITEM
	msgbox DittoWish_Text_Bell_Found, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_JOHTO_WISH_BELL_FOUND
	removeobject VAR_LAST_TALKED
	release
	end

@ ---- Wish 6: DJ MARY's lullaby ----

@ Called by MARY's script once started, the Rockets gone and her own present given.
DittoWish_EventScript_Mary::
	goto_if_set FLAG_JOHTO_WISH_DONE_SONG, DittoWish_EventScript_MaryThanks
	msgbox DittoWish_Text_Mary_Ask, MSGBOX_DEFAULT
	checkpartymove MOVE_SING
	goto_if_eq VAR_RESULT, PARTY_SIZE, DittoWish_EventScript_MaryNoSing
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	playse SE_M_SING
	msgbox DittoWish_Text_Mary_Sing, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_DONE_SONG
	release
	end

DittoWish_EventScript_MaryNoSing::
	msgbox DittoWish_Text_Mary_NoSing, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_MaryThanks::
	msgbox DittoWish_Text_Mary_Thanks, MSGBOX_DEFAULT
	release
	end

@ ---- Wish 7: the two skies ----

DittoWish_EventScript_MossGazer::
	lock
	faceplayer
	goto_if_unset FLAG_JOHTO_WISH_STARTED, DittoWish_EventScript_MossPlain
	goto_if_set FLAG_JOHTO_WISH_DONE_SKIES, DittoWish_EventScript_MossThanks
	goto_if_set FLAG_JOHTO_WISH_CHART_ASKED, DittoWish_EventScript_MossCheck
	msgbox DittoWish_Text_Moss_Ask, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_CHART_ASKED
	release
	end

DittoWish_EventScript_MossCheck::
	goto_if_unset FLAG_JOHTO_WISH_CHART_KANTO, DittoWish_EventScript_MossOne
	goto_if_unset FLAG_JOHTO_WISH_CHART_JOHTO, DittoWish_EventScript_MossOne
	msgbox DittoWish_Text_Moss_Done, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_DONE_SKIES
	release
	end

DittoWish_EventScript_MossOne::
	goto_if_set FLAG_JOHTO_WISH_CHART_KANTO, DittoWish_EventScript_MossHalf
	goto_if_set FLAG_JOHTO_WISH_CHART_JOHTO, DittoWish_EventScript_MossHalf
	msgbox DittoWish_Text_Moss_Waiting, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_MossHalf::
	msgbox DittoWish_Text_Moss_One, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_MossPlain::
	msgbox DittoWish_Text_Moss_Plain, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_MossThanks::
	msgbox DittoWish_Text_Moss_Thanks, MSGBOX_DEFAULT
	release
	end

@ The marked spots. VAR_0x8004: 0 Mt. Ember (Kanto), 1 Route 45 (Johto).
DittoWish_EventScript_KantoSpot::
	lockall
	goto_if_set FLAG_JOHTO_WISH_CHART_KANTO, DittoWish_EventScript_SpotAfter
	call DittoWish_EventScript_SpotCheck
	msgbox DittoWish_Text_Spot_Draw, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_CHART_KANTO
	releaseall
	end

DittoWish_EventScript_JohtoSpot::
	lockall
	goto_if_set FLAG_JOHTO_WISH_CHART_JOHTO, DittoWish_EventScript_SpotAfter
	call DittoWish_EventScript_SpotCheck
	msgbox DittoWish_Text_Spot_Draw, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_WISH_CHART_JOHTO
	releaseall
	end

DittoWish_EventScript_SpotCheck::
	goto_if_unset FLAG_JOHTO_WISH_CHART_ASKED, DittoWish_EventScript_SpotPlain
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, DittoWish_EventScript_SpotDay
	return

DittoWish_EventScript_SpotPlain::
	msgbox DittoWish_Text_Spot_Plain, MSGBOX_DEFAULT
	releaseall
	end

DittoWish_EventScript_SpotDay::
	msgbox DittoWish_Text_Spot_Day, MSGBOX_DEFAULT
	releaseall
	end

DittoWish_EventScript_SpotAfter::
	msgbox DittoWish_Text_Spot_After, MSGBOX_DEFAULT
	releaseall
	end

@ ---- The peak ----

@ JIRACHI is there at night, once every wish is granted, until it has been caught. Defeated or fled from,
@ it is back the next time the player comes at night.
DittoWish_EventScript_PeakTransition::
	setflag FLAG_JOHTO_WISH_HIDE_JIRACHI
	goto_if_set FLAG_JOHTO_WISH_CAUGHT_JIRACHI, DittoWish_EventScript_PeakTransitionEnd
	goto_if_wishes_left DittoWish_EventScript_PeakTransitionEnd
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, DittoWish_EventScript_PeakTransitionEnd
	clearflag FLAG_JOHTO_WISH_HIDE_JIRACHI
DittoWish_EventScript_PeakTransitionEnd::
	end

DittoWish_EventScript_PeakStone::
	lockall
	goto_if_set FLAG_JOHTO_WISH_CAUGHT_JIRACHI, DittoWish_EventScript_PeakStoneQuiet
	goto_if_wishes_left DittoWish_EventScript_PeakStoneQuiet
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, DittoWish_EventScript_PeakStoneDay
	msgbox DittoWish_Text_Peak_Ready, MSGBOX_DEFAULT
	releaseall
	end

DittoWish_EventScript_PeakStoneDay::
	msgbox DittoWish_Text_Peak_Day, MSGBOX_DEFAULT
	releaseall
	end

DittoWish_EventScript_PeakStoneQuiet::
	msgbox DittoWish_Text_Peak_Quiet, MSGBOX_DEFAULT
	releaseall
	end

DittoWish_EventScript_Jirachi::
	lock
	faceplayer
	msgbox DittoWish_Text_Peak_Meet, MSGBOX_DEFAULT
	waitse
	playmoncry SPECIES_JIRACHI, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	seteventmon SPECIES_JIRACHI, 85
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special StartRegiBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, DittoWish_EventScript_JirachiCaught
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	msgbox DittoWish_Text_Peak_Gone, MSGBOX_DEFAULT
	release
	end

DittoWish_EventScript_JirachiCaught::
	setflag FLAG_JOHTO_WISH_CAUGHT_JIRACHI
	removeobject VAR_LAST_TALKED
	release
	end

@ ---- Texts. Project Ditto: NEW LINE for Sasha's review (every DittoWish_Text_ below). ----

DittoWish_Text_Gazer_Intro:
	.string "Oh, hello, young one.\p"
	.string "I have watched the stars from this\n"
	.string "street for fifty years.\p"
	.string "Seven stars have gone dim of late.\n"
	.string "Seven wishes nobody has heard.\p"
	.string "When seven wishes are granted, the\n"
	.string "one who grants them may meet\l"
	.string "the wish-maker.\p"
	.string "My legs will not carry me so far.\n"
	.string "Will you listen to them for me?$"

DittoWish_Text_Gazer_No:
	.string "That is all right.\n"
	.string "The wishes will wait for you.$"

DittoWish_Text_Gazer_Yes:
	.string "Thank you. Then take this.\n"
	.string "I have marked all seven on it.$"

DittoWish_Text_Gazer_Explain:
	.string "Open the STAR CHART to read them.\p"
	.string "There is no hurry. A wish does not\n"
	.string "fade just because it waits.$"

DittoWish_Text_Gazer_Remind:
	.string "Open your STAR CHART, young one.\n"
	.string "It will show you the way.$"

DittoWish_Text_Gazer_AllDone:
	.string "All seven! I saw them light up,\n"
	.string "one by one.\p"
	.string "Above METEOR FALLS is a peak where\n"
	.string "the sky is very near.\p"
	.string "Climb to it from the cave mouth on\n"
	.string "ROUTE 114, with ROCK CLIMB,\l"
	.string "when night has fallen.$"

DittoWish_Text_Gazer_After:
	.string "You met it, didn't you? I can see\n"
	.string "it in your eyes.\p"
	.string "Thank you. I shall sleep well\n"
	.string "tonight.$"

DittoWish_Text_Chart_Open:
	.string "Seven wishes are written here.$"

DittoWish_Text_Chart_Done:
	.string "This wish has been granted.$"

DittoWish_Text_Chart_Waiting:
	.string "This wish is still waiting.$"

DittoWish_Text_Chart_AllDone:
	.string "All seven stars are shining.\p"
	.string "The peak above METEOR FALLS waits\n"
	.string "for night. Climb from the cave\l"
	.string "mouth on ROUTE 114.$"

DittoWish_Text_Chart_Met:
	.string "Seven stars shine, and the\n"
	.string "wish-maker has been found.$"

DittoWish_Text_Hint1:
	.string "“I wish a tree would grow.”\p"
	.string "The owner of the flower shop on\n"
	.string "ROUTE 104 longs for a tree\l"
	.string "that grows PINK APRICORNS.\p"
	.string "One such tree grows on JOHTO's\n"
	.string "ROUTE 42.$"

DittoWish_Text_Hint2:
	.string "“I wish to hear from a friend.”\p"
	.string "A child in FORTREE CITY wrote a\n"
	.string "letter to a friend in\l"
	.string "GOLDENROD CITY.$"

DittoWish_Text_Hint3:
	.string "“I wish to leave flowers.”\p"
	.string "MR. FUJI of LAVENDER TOWN can no\n"
	.string "longer climb POKéMON TOWER.\p"
	.string "Lay them at the top, at night.$"

DittoWish_Text_Hint4:
	.string "“I wish for one more battle.”\p"
	.string "A KIMONO GIRL at ECRUTEAK's\n"
	.string "DANCE THEATER is waiting.$"

DittoWish_Text_Hint5:
	.string "“I wish to ring that bell.”\p"
	.string "An old sailor in SLATEPORT CITY\n"
	.string "misses a ship's bell, left\l"
	.string "aboard the ABANDONED SHIP.$"

DittoWish_Text_Hint6:
	.string "“I wish to hear a lullaby.”\p"
	.string "DJ MARY at GOLDENROD's RADIO\n"
	.string "TOWER has trouble sleeping.\p"
	.string "Bring a POKéMON that knows SING.$"

DittoWish_Text_Hint7:
	.string "“I wish to see those skies.”\p"
	.string "A stargazer in MOSSDEEP CITY\n"
	.string "asks for two skies to be drawn:\l"
	.string "at night, from MT. EMBER's peak\l"
	.string "and from the heights of ROUTE 45.$"

DittoWish_Text_Flower_Ask:
	.string "A wish? Oh, I do have one.\p"
	.string "My grandmother kept a tree with\n"
	.string "pink fruit by the shop door.\p"
	.string "They are called APRICORNS, I\n"
	.string "believe, and grow in JOHTO.\p"
	.string "If I had one PINK APRICORN, I\n"
	.string "could grow it again.$"

DittoWish_Text_Flower_Remind:
	.string "A PINK APRICORN… I keep a little\n"
	.string "pot of soil ready for it.$"

DittoWish_Text_Flower_Plant:
	.string "Is that… a PINK APRICORN?\n"
	.string "Oh, may I?\p"
	.string "Let's plant it right now, beside\n"
	.string "the shop.$"

DittoWish_Text_Flower_Planted:
	.string "{PLAYER} handed over the\n"
	.string "PINK APRICORN.$"

DittoWish_Text_Flower_Grown:
	.string "Look outside! Grandma's tree is\n"
	.string "standing there again.\p"
	.string "Thank you, dear. Truly.$"

DittoWish_Text_Flower_Thanks:
	.string "The little tree is doing well.\n"
	.string "I water it every morning.$"

DittoWish_Text_Tree:
	.string "A young tree with pink APRICORNS.\n"
	.string "It smells faintly of spring.$"

DittoWish_Text_Kid_Plain:
	.string "I'm writing a letter. It's to a\n"
	.string "friend who moved far away.$"

DittoWish_Text_Kid_Ask:
	.string "My friend moved to GOLDENROD CITY.\n"
	.string "I wrote this letter ages ago…\p"
	.string "Will you take it there? My friend\n"
	.string "waits by the big road.$"

DittoWish_Text_Kid_Gave:
	.string "{PLAYER} took the letter.$"

DittoWish_Text_Kid_Waiting:
	.string "Did you find my friend in\n"
	.string "GOLDENROD CITY?$"

DittoWish_Text_Kid_Answer:
	.string "{PLAYER} handed over the answer.\p"
	.string "…\p"
	.string "My friend remembers me! And they\n"
	.string "say the KECLEON on the bridge\l"
	.string "should say hello to me!$"

DittoWish_Text_Kid_Thanks:
	.string "I keep the letter under my pillow.\n"
	.string "Thank you for carrying it.$"

DittoWish_Text_Friend_Plain:
	.string "I used to live in a town full of\n"
	.string "big trees. I miss it sometimes.$"

DittoWish_Text_Friend_Get:
	.string "A letter? From FORTREE?\p"
	.string "…\p"
	.string "Oh! I never knew they still thought\n"
	.string "of me. Wait, wait, I'll answer!$"

DittoWish_Text_Friend_Gave:
	.string "{PLAYER} took the answer.$"

DittoWish_Text_Friend_Waiting:
	.string "Please take my answer to FORTREE!$"

DittoWish_Text_Friend_Thanks:
	.string "We write every week now. It's like\n"
	.string "we never moved apart.$"

DittoWish_Text_Fuji_Ask:
	.string "MR. FUJI: A wish, at my age…\p"
	.string "I used to take flowers to the top\n"
	.string "of POKéMON TOWER at night.\p"
	.string "My knees will not let me now.\n"
	.string "Would you take them for me?$"

DittoWish_Text_Fuji_Took:
	.string "{PLAYER} took the white flowers.$"

DittoWish_Text_Fuji_Waiting:
	.string "MR. FUJI: At the top of the TOWER,\n"
	.string "by the far graves, at night.$"

DittoWish_Text_Fuji_Thanks:
	.string "MR. FUJI: The POKéMON at rest there\n"
	.string "will not feel alone.\p"
	.string "Thank you, {PLAYER}.$"

DittoWish_Text_Grave_Quiet:
	.string "A quiet grave.\n"
	.string "Someone has swept it with care.$"

DittoWish_Text_Grave_Day:
	.string "The flowers would wilt in the\n"
	.string "bright of day.\p"
	.string "Come back when night has fallen.$"

DittoWish_Text_Grave_Lay:
	.string "{PLAYER} laid the white flowers\n"
	.string "on the grave.\p"
	.string "The candles flickered, and the air\n"
	.string "felt warm for a moment.$"

DittoWish_Text_Grave_After:
	.string "White flowers rest on the grave.$"

DittoWish_Text_Kimono_Plain:
	.string "I still practice every evening,\n"
	.string "though the audience is small.$"

DittoWish_Text_Kimono_Ask:
	.string "One last dance, before I put my\n"
	.string "fans away for good…\p"
	.string "I wish for one more battle.\n"
	.string "Will you grant it?$"

DittoWish_Text_Kimono_No:
	.string "I will be here, practicing.$"

DittoWish_Text_Kimono_Lose:
	.string "Beautiful. I could not have asked\n"
	.string "for more.$"

DittoWish_Text_Kimono_Done:
	.string "Thank you. That was the finest\n"
	.string "dance I ever gave.$"

DittoWish_Text_Kimono_Thanks:
	.string "My fans are put away, and my heart\n"
	.string "is light. Thank you.$"

DittoWish_Text_Sailor_Plain:
	.string "Ah, the sea… I hear it even when\n"
	.string "I'm asleep.$"

DittoWish_Text_Sailor_Ask:
	.string "I was bell ringer on a ship that\n"
	.string "was left to the waves long ago.\p"
	.string "The ABANDONED SHIP, they call her.\p"
	.string "I wish I could hear her bell once\n"
	.string "more. Would you find it?$"

DittoWish_Text_Sailor_Waiting:
	.string "Her bell should be in the\n"
	.string "CAPTAIN's office.$"

DittoWish_Text_Sailor_Ring:
	.string "That bell! You found it!\p"
	.string "{PLAYER} handed over the bell.\p"
	.string "The old sailor rang it gently.\n"
	.string "Its note carried out to sea.\p"
	.string "There she is. I can see her again.$"

DittoWish_Text_Sailor_Thanks:
	.string "I ring it every evening, and the\n"
	.string "gulls answer back. Thank you.$"

DittoWish_Text_Bell_Found:
	.string "A small brass bell, green with\n"
	.string "salt. It bears the ship's name.\p"
	.string "{PLAYER} took the SHIP'S BELL.$"

DittoWish_Text_Mary_Ask:
	.string "MARY: A wish? Well… since the\n"
	.string "ROCKETS, I can't sleep a wink.\p"
	.string "What I'd love is a lullaby.\n"
	.string "Does a POKéMON of yours know SING?$"

DittoWish_Text_Mary_NoSing:
	.string "MARY: Bring me a POKéMON that\n"
	.string "knows SING, won't you?$"

DittoWish_Text_Mary_Sing:
	.string "{STR_VAR_1} sang a soft lullaby.\p"
	.string "…\p"
	.string "MARY: Zzz… Oh! I dozed off right\n"
	.string "at my desk!\p"
	.string "Thank you. I'll sleep tonight.$"

DittoWish_Text_Mary_Thanks:
	.string "MARY: I slept the whole night\n"
	.string "through! I feel wonderful!$"

DittoWish_Text_Moss_Plain:
	.string "I used to travel to see the stars.\n"
	.string "These days I only look up from\l"
	.string "my own door.$"

DittoWish_Text_Moss_Ask:
	.string "Is that a STAR CHART? Then you\n"
	.string "can help an old stargazer.\p"
	.string "There are two skies I never saw\n"
	.string "again: from the peak of MT. EMBER\l"
	.string "in KANTO, and from the heights\l"
	.string "of ROUTE 45 in JOHTO.\p"
	.string "Draw them for me, at night?$"

DittoWish_Text_Moss_Waiting:
	.string "MT. EMBER's peak and the heights\n"
	.string "of ROUTE 45, after nightfall.$"

DittoWish_Text_Moss_One:
	.string "You've drawn one sky already!\n"
	.string "The other still waits.$"

DittoWish_Text_Moss_Done:
	.string "{PLAYER} showed the STAR CHART.\p"
	.string "Oh… there's the hunter, just where\n"
	.string "I left him. And the little bear…\p"
	.string "Thank you. I can go to sleep and\n"
	.string "see them now.$"

DittoWish_Text_Moss_Thanks:
	.string "I've copied your drawings onto my\n"
	.string "ceiling. Good night, young one.$"

DittoWish_Text_Spot_Plain:
	.string "A flat rock, worn smooth.\n"
	.string "Someone sat here to watch the sky.$"

DittoWish_Text_Spot_Day:
	.string "A flat rock for watching the sky.\n"
	.string "The stars can't be seen by day.$"

DittoWish_Text_Spot_Draw:
	.string "{PLAYER} lay back on the rock and\n"
	.string "drew the sky on the STAR CHART.$"

DittoWish_Text_Spot_After:
	.string "The sky here is drawn on your\n"
	.string "STAR CHART already.$"

DittoWish_Text_Peak_Day:
	.string "The stars are not out yet.\n"
	.string "A wish would not carry by day.$"

DittoWish_Text_Peak_Quiet:
	.string "A smooth stone ringed with scratches.\n"
	.string "It looks like a place for wishing.$"

DittoWish_Text_Peak_Ready:
	.string "The stars are very bright.\n"
	.string "Something is stirring.$"

DittoWish_Text_Peak_Meet:
	.string "You have carried seven wishes.\n"
	.string "The star child opens its eyes…$"

DittoWish_Text_Peak_Gone:
	.string "JIRACHI drifted back into the sky.\p"
	.string "It may return on another night.$"
