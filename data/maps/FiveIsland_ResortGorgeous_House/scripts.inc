@ Project Ditto: hand-scripted from FireRed. SELPHY asks to see a species the player has seen; showing
@ it earns a gift. The request is one saved var (VAR_RESORT_GORGEOUS_REQUEST); FireRed's 250-step
@ time limit would need a second one and is left out.
FiveIsland_ResortGorgeous_House_EventScript_Selphy::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_2, FiveIsland_ResortGorgeous_House_EventScript_JustFulfilledRequest
	goto_if_ne VAR_RESORT_GORGEOUS_REQUEST, 0, FiveIsland_ResortGorgeous_House_EventScript_CheckForRequestedMon
	msgbox FiveIsland_ResortGorgeous_House_Text_PleaseHearMyWish
FiveIsland_ResortGorgeous_House_EventScript_RequestMon::
	special DittoSelphyRequestMon
	msgbox FiveIsland_ResortGorgeous_House_Text_WishToSeeMonPlease
	release
	end

FiveIsland_ResortGorgeous_House_EventScript_CheckForRequestedMon::
	specialvar VAR_RESULT, DittoSelphyPartyHasRequest
	goto_if_eq VAR_RESULT, TRUE, FiveIsland_ResortGorgeous_House_EventScript_ShowRequestedMon
	goto FiveIsland_ResortGorgeous_House_EventScript_RequestMon
	end

FiveIsland_ResortGorgeous_House_EventScript_ShowRequestedMon::
	special DittoSelphyRequestMon
	msgbox FiveIsland_ResortGorgeous_House_Text_MonYouCaughtForMeThankYou
	msgbox FiveIsland_ResortGorgeous_House_Text_ButlerYesMyLady
	applymovement LOCALID_RESORT_GORGEOUS_HOUSE_SELPHY, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox FiveIsland_ResortGorgeous_House_Text_SelphyGiveTokenOfAppreciation
	msgbox FiveIsland_ResortGorgeous_House_Text_ButlerIShallDoAsYouBid
	closemessage
	msgbox FiveIsland_ResortGorgeous_House_Text_ButlerPleaseAcceptThisAsHerThanks
	specialvar VAR_0x8008, DittoSelphyReward
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, FiveIsland_ResortGorgeous_House_EventScript_NoRoomForReward
	setflag FLAG_TEMP_2
	setvar VAR_RESORT_GORGEOUS_REQUEST, 0
	release
	end

FiveIsland_ResortGorgeous_House_EventScript_NoRoomForReward::
	msgbox FiveIsland_ResortGorgeous_House_Text_ButlerBagAppearsToBeFull
	msgbox FiveIsland_ResortGorgeous_House_Text_OhHowDisappointing
	setflag FLAG_TEMP_2
	setvar VAR_RESORT_GORGEOUS_REQUEST, 0
	release
	end

FiveIsland_ResortGorgeous_House_EventScript_JustFulfilledRequest::
	msgbox FiveIsland_ResortGorgeous_House_Text_SelphyWishYouBestOfLuck
	release
	end

FiveIsland_ResortGorgeous_House_Text_PleaseHearMyWish:
    .string "SELPHY: Oh?\n"
    .string "Do I know you from somewhere?\p"
    .string "Oh, but that doesn't matter.\p"
    .string "I am exquisitely bored.\n"
    .string "Please, hear my wish.$"

FiveIsland_ResortGorgeous_House_Text_WishToSeeMonPlease:
    .string "I wish to see a POKéMON.\n"
    .string "A darling {STR_VAR_1}.\p"
    .string "I want to see one right away.\n"
    .string "Please, make my wish come true.$"

FiveIsland_ResortGorgeous_House_Text_MonYouCaughtForMeThankYou:
    .string "SELPHY: Oh, hello, there.\p"
    .string "Oh, my gracious. That must be the\n"
    .string "{STR_VAR_1} you caught for me.\p"
    .string "Giggle…\n"
    .string "I see a resemblance to you.\p"
    .string "Thank you so kindly.\p"
    .string "… …  … …  … …\n"
    .string "Is something the matter?\p"
    .string "You may leave.\p"
    .string "… …  … …  … …\n"
    .string "Oh, fine. I understand now.\p"
    .string "SEBASTIAN!\n"
    .string "I need you here this instant!$"

FiveIsland_ResortGorgeous_House_Text_ButlerYesMyLady:
    .string "Butler: Yes, my lady.$"

FiveIsland_ResortGorgeous_House_Text_SelphyGiveTokenOfAppreciation:
    .string "SELPHY: See to it that this person\n"
    .string "is given a token of appreciation.$"

FiveIsland_ResortGorgeous_House_Text_ButlerIShallDoAsYouBid:
    .string "Butler: I shall do as you bid,\n"
    .string "my lady.$"

FiveIsland_ResortGorgeous_House_Text_ButlerPleaseAcceptThisAsHerThanks:
    .string "Butler: I sincerely thank you for\n"
    .string "pleasing Lady SELPHY.\p"
    .string "Please accept this as her thanks…$"

FiveIsland_ResortGorgeous_House_Text_ButlerBagAppearsToBeFull:
    .string "Butler: Your BAG appears to be\n"
    .string "unfortunately full.$"

FiveIsland_ResortGorgeous_House_Text_OhHowDisappointing:
    .string "Oh…\n"
    .string "How disappointing.$"

FiveIsland_ResortGorgeous_House_Text_SelphyWishYouBestOfLuck:
    .string "SELPHY: I wish you the best of\n"
    .string "luck.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FiveIsland_ResortGorgeous_House, translated by tools/ditto/import_frlg_events.py.

FiveIsland_ResortGorgeous_House_MapScripts::
	.byte 0

FiveIsland_ResortGorgeous_House_EventScript_Butler::
	msgbox FiveIsland_ResortGorgeous_House_Text_LadySelphySmileHasBrillianceOfSun, MSGBOX_NPC
	end

FiveIsland_ResortGorgeous_House_EventScript_PokemonJournal::
	lockall
	msgbox FiveIsland_ResortGorgeous_House_PokemonJournal_Text_SpecialFeatureBlaine
	releaseall
	end

FiveIsland_ResortGorgeous_House_Text_LadySelphySmileHasBrillianceOfSun:
	.string "Butler: The smile of Lady SELPHY\n"
	.string "has the brilliance of the sun.\p"
	.string "Please, I beg you to bring joy\n"
	.string "to Lady SELPHY.$"

FiveIsland_ResortGorgeous_House_PokemonJournal_Text_SpecialFeatureBlaine:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: CINNABAR GYM\n"
	.string "LEADER BLAINE!\p"
	.string "BLAINE is said to remove his dark\n"
	.string "shades only when he is thinking up\l"
	.string "new quiz questions.$"
@ END ditto:import_frlg_events
