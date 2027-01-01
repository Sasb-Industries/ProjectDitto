@ Project Ditto: the Secret House attendant (Sasha, 2026-12-30). FireRed's prize is HM03 SURF, which this
@ player has from Hoenn. Here the fabulous prize is the WARDEN's lost GOLD TEETH; he gives STRENGTH for them.
@ FLAG_KANTO_GOT_HM03 means "prize given". In a save from before the quest it may be set with no teeth given,
@ so whoever has neither the teeth nor STRENGTH gets the teeth anyway; and whoever picked the teeth up
@ outside, where they used to lie, gets 3 PP UPs instead.
SafariZone_SecretHouse_EventScript_Attendant::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_HM03, SafariZone_SecretHouse_EventScript_PrizeGiven
	msgbox SafariZone_SecretHouse_Text_CongratsYouveWon
	checkitem ITEM_GOLD_TEETH
	goto_if_eq VAR_RESULT, TRUE, SafariZone_SecretHouse_EventScript_GivePPUps
	checkpcitem ITEM_GOLD_TEETH
	goto_if_eq VAR_RESULT, TRUE, SafariZone_SecretHouse_EventScript_GivePPUps
SafariZone_SecretHouse_EventScript_GiveTeeth::
	checkitemspace ITEM_GOLD_TEETH
	goto_if_eq VAR_RESULT, FALSE, SafariZone_SecretHouse_EventScript_NoRoomForPrize
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox SafariZone_SecretHouse_Text_BeholdPrize
	giveitem ITEM_GOLD_TEETH
	setflag FLAG_KANTO_GOT_HM03
	msgbox SafariZone_SecretHouse_Text_FoundInGrass
	release
	end

SafariZone_SecretHouse_EventScript_PrizeGiven::
	checkitem ITEM_GOLD_TEETH
	goto_if_eq VAR_RESULT, TRUE, SafariZone_SecretHouse_EventScript_AlreadyGotPrize
	checkpcitem ITEM_GOLD_TEETH
	goto_if_eq VAR_RESULT, TRUE, SafariZone_SecretHouse_EventScript_AlreadyGotPrize
	checkitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, SafariZone_SecretHouse_EventScript_AlreadyGotPrize
	checkpcitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, SafariZone_SecretHouse_EventScript_AlreadyGotPrize
	goto SafariZone_SecretHouse_EventScript_GiveTeeth

SafariZone_SecretHouse_EventScript_GivePPUps::
	checkitemspace ITEM_PP_UP, 3
	goto_if_eq VAR_RESULT, FALSE, SafariZone_SecretHouse_EventScript_NoRoomForPrize
	giveitem ITEM_PP_UP, 3
	setflag FLAG_KANTO_GOT_HM03
SafariZone_SecretHouse_EventScript_AlreadyGotPrize::
	msgbox SafariZone_SecretHouse_Text_LuckyForWinning
	release
	end

SafariZone_SecretHouse_EventScript_NoRoomForPrize::
	msgbox SafariZone_SecretHouse_Text_DontHaveRoomForPrize
	release
	end

SafariZone_SecretHouse_Text_CongratsYouveWon:
	.string "Ah! Finally!\p"
	.string "You're the first person to reach\n"
	.string "the SECRET HOUSE!\p"
	.string "Although I made a campaign\n"
	.string "for our grand opening,\p"
	.string "I was getting worried that no one\n"
	.string "would win our campaign prize.\p"
	.string "Congratulations!\n"
	.string "You have won!$"

SafariZone_SecretHouse_Text_BeholdPrize:
	.string "Behold! Our fabulous prize!$"

SafariZone_SecretHouse_Text_FoundInGrass:
	.string "Aren't they gorgeous? Solid gold!\p"
	.string "I found them lying in the grass,\n"
	.string "smiling right at me.\p"
	.string "Who would ever lose something\n"
	.string "like that?$"

SafariZone_SecretHouse_Text_LuckyForWinning:
	.string "You're super lucky for winning this\n"
	.string "fabulous prize!$"

SafariZone_SecretHouse_Text_DontHaveRoomForPrize:
	.string "You don't have room for this\n"
	.string "fabulous prize!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SafariZone_SecretHouse, translated by tools/ditto/import_frlg_events.py.

SafariZone_SecretHouse_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
