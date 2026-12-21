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

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal DanceTheaterSurfGuy)
DanceTheater_SurfGuy::
	msgbox DanceTheater_SurfGuyNeverLeftAScratchText_Placeholder, MSGBOX_NPC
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

DanceTheater_SurfGuyNeverLeftAScratchText_Placeholder:
	.string "Not only are the KIMONO GIRLS great\n"
	.string "dancers, they're also skilled at\l"
	.string "POKéMON.$"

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
