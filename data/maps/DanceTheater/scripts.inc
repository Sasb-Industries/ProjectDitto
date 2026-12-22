@ Project Ditto: the Dance Theater (area 4). The five KIMONO GIRLS are ordinary trainer scripts; once all are
@ beaten the old man gives a reward. Crystal's is HM03 SURF, which the player holds: SHELL BELL instead.
DanceTheater_SurfGuy::
	lock
	faceplayer
	msgbox DanceTheater_Text_NeverScratch, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_STORY_GOT_SURF_SUBSTITUTE, DanceTheater_AlreadyGave
	goto_if_not_defeated TRAINER_JOHTO_KIMONO_GIRL_NAOKO, DanceTheater_Unbeaten
	goto_if_not_defeated TRAINER_JOHTO_KIMONO_GIRL_SAYO, DanceTheater_Unbeaten
	goto_if_not_defeated TRAINER_JOHTO_KIMONO_GIRL_ZUKI, DanceTheater_Unbeaten
	goto_if_not_defeated TRAINER_JOHTO_KIMONO_GIRL_KUNI, DanceTheater_Unbeaten
	goto_if_not_defeated TRAINER_JOHTO_KIMONO_GIRL_MIKI, DanceTheater_Unbeaten
	msgbox DanceTheater_Text_LikeADance, MSGBOX_DEFAULT
	checkitemspace ITEM_SHELL_BELL
	goto_if_eq VAR_RESULT, FALSE, DanceTheater_BagFull
	giveitem ITEM_SHELL_BELL
	setflag FLAG_JOHTO_STORY_GOT_SURF_SUBSTITUTE
	msgbox DanceTheater_Text_Explanation, MSGBOX_DEFAULT
	release
	end

DanceTheater_Unbeaten:
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, DanceTheater_UnbeatenLassie
	msgbox DanceTheater_Text_LadGift, MSGBOX_DEFAULT
	release
	end

DanceTheater_UnbeatenLassie:
	msgbox DanceTheater_Text_LassieGift, MSGBOX_DEFAULT
	release
	end

DanceTheater_AlreadyGave:
	msgbox DanceTheater_Text_Elegant, MSGBOX_DEFAULT
	release
	end

DanceTheater_BagFull:
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

DanceTheater_Text_NeverScratch:
	.string "Not only are the KIMONO GIRLS great\n"
	.string "dancers, they're also skilled at\l"
	.string "POKéMON.\p"
	.string "I always challenge them, but I've never\n"
	.string "even left a scratch…$"

DanceTheater_Text_LadGift:
	.string "Lad! If you can defeat all the KIMONO\n"
	.string "GIRLS, I'll give you a gift.$"

DanceTheater_Text_LassieGift:
	.string "Lassie, if you can defeat all the\n"
	.string "KIMONO GIRLS, I'll give you a gift.$"

DanceTheater_Text_LikeADance:
	.string "The way you battled, it was like\n"
	.string "watching a dance.\p"
	.string "It was a rare treat to see!\p"
	.string "I want you to have this. Don't worry\n"
	.string "--take it!$"

@ Project Ditto: NEW LINE for Sasha's review (replaces Crystal's SURF speech; the reward is a SHELL BELL)
DanceTheater_Text_Explanation:
	.string "That's a SHELL BELL.\p"
	.string "A POKéMON holding it heals a little\n"
	.string "whenever it lands a blow.$"

DanceTheater_Text_Elegant:
	.string "I wish my POKéMON were as elegant as\n"
	.string "the KIMONO GIRLS…$"

@ Project Ditto: Jirachi's wishes (data/scripts/ditto_wishes.inc).
DanceTheater_DittoWishKimono::
	goto DittoWish_EventScript_Kimono

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DanceTheater, translated by tools/ditto/import_crystal_events.py.

DanceTheater_MapScripts::
	.byte 0

DanceTheater_TrainerKimonoGirlNaoko::
	trainerbattle_single TRAINER_JOHTO_KIMONO_GIRL_NAOKO, DanceTheater_KimonoGirlNaokoSeenText, DanceTheater_KimonoGirlNaokoBeatenText
	msgbox DanceTheater_KimonoGirlNaokoAfterBattleText, MSGBOX_AUTOCLOSE
	end

DanceTheater_TrainerKimonoGirlSayo::
	trainerbattle_single TRAINER_JOHTO_KIMONO_GIRL_SAYO, DanceTheater_KimonoGirlSayoSeenText, DanceTheater_KimonoGirlSayoBeatenText
	msgbox DanceTheater_KimonoGirlSayoAfterBattleText, MSGBOX_AUTOCLOSE
	end

DanceTheater_TrainerKimonoGirlZuki::
	trainerbattle_single TRAINER_JOHTO_KIMONO_GIRL_ZUKI, DanceTheater_KimonoGirlZukiSeenText, DanceTheater_KimonoGirlZukiBeatenText
	msgbox DanceTheater_KimonoGirlZukiAfterBattleText, MSGBOX_AUTOCLOSE
	end

DanceTheater_TrainerKimonoGirlKuni::
	trainerbattle_single TRAINER_JOHTO_KIMONO_GIRL_KUNI, DanceTheater_KimonoGirlKuniSeenText, DanceTheater_KimonoGirlKuniBeatenText
	msgbox DanceTheater_KimonoGirlKuniAfterBattleText, MSGBOX_AUTOCLOSE
	end

DanceTheater_TrainerKimonoGirlMiki::
	trainerbattle_single TRAINER_JOHTO_KIMONO_GIRL_MIKI, DanceTheater_KimonoGirlMikiSeenText, DanceTheater_KimonoGirlMikiBeatenText
	msgbox DanceTheater_KimonoGirlMikiAfterBattleText, MSGBOX_AUTOCLOSE
	end

DanceTheater_Rhydon::
	lock
	playmoncry SPECIES_RHYDON, CRY_MODE_NORMAL
	msgbox DanceTheater_RhydonText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

DanceTheater_CooltrainerMScript::
	msgbox DanceTheater_CooltrainerMText, MSGBOX_NPC
	end

DanceTheater_GrannyScript::
	msgbox DanceTheater_GrannyText, MSGBOX_NPC
	end

DanceTheater_FancyPanel::
	msgbox DanceTheater_FancyPanelText, MSGBOX_SIGN
	end

DanceTheater_KimonoGirlNaokoSeenText:
	.string "You have lovely POKéMON. May I see them\n"
	.string "in battle?$"

DanceTheater_KimonoGirlNaokoBeatenText:
	.string "Oh, you are very strong.$"

DanceTheater_KimonoGirlNaokoAfterBattleText:
	.string "I enjoyed that bout. I would like to see\n"
	.string "you again.$"

DanceTheater_KimonoGirlSayoSeenText:
	.string "I always dance with my POKéMON.\p"
	.string "Of course, I also train them.$"

DanceTheater_KimonoGirlSayoBeatenText:
	.string "Oh, so close! I almost had you.$"

DanceTheater_KimonoGirlSayoAfterBattleText:
	.string "Rhythm is important for both dancing\n"
	.string "and POKé MON.$"

DanceTheater_KimonoGirlZukiSeenText:
	.string "Isn't my barrette pretty?\p"
	.string "Oh. A POKéMON battle?$"

DanceTheater_KimonoGirlZukiBeatenText:
	.string "I don't have any POKéMON left…$"

DanceTheater_KimonoGirlZukiAfterBattleText:
	.string "I put a different flower in my barrette\n"
	.string "every month.$"

DanceTheater_KimonoGirlKuniSeenText:
	.string "Oh, you're a cute trainer. Would you like\n"
	.string "to battle?$"

DanceTheater_KimonoGirlKuniBeatenText:
	.string "You're stronger than you look.$"

DanceTheater_KimonoGirlKuniAfterBattleText:
	.string "I trained a lot, so I thought I was a\n"
	.string "capable trainer. I guess I'm not.$"

DanceTheater_KimonoGirlMikiSeenText:
	.string "Do you like my dancing? I'm good at\n"
	.string "POKéMON too.$"

DanceTheater_KimonoGirlMikiBeatenText:
	.string "Ooh, you're good at POKéMON too.$"

DanceTheater_KimonoGirlMikiAfterBattleText:
	.string "I can keep dancing because there are\n"
	.string "people who enjoy what I do.\p"
	.string "My POKéMON keep my spirits up too.$"

DanceTheater_RhydonText:
	.string "RHYDON: Gugooh gugogooh!$"

DanceTheater_CooltrainerMText:
	.string "That man's always with his RHYDON.\p"
	.string "Says he wants a POKéMON that can SURF\n"
	.string "and dance.\p"
	.string "Is he trying to make a synchronized\n"
	.string "swimming POKéMON?$"

DanceTheater_GrannyText:
	.string "The KIMONO GIRLS are so beautiful…\p"
	.string "But they have to go through rigorous\n"
	.string "training.\p"
	.string "And they have to learn to follow\n"
	.string "customs before appearing in public.\p"
	.string "But if you love something, anything is\n"
	.string "possible.$"

DanceTheater_FancyPanelText:
	.string "It's a fancy panel that's decorated\n"
	.string "with flowers.$"
@ END ditto:import_crystal_events
