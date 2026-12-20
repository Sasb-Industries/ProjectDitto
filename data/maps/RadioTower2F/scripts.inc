@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower2F, translated by tools/ditto/import_crystal_events.py.

RadioTower2F_MapScripts::
	.byte 0

RadioTower2F_SuperNerdScript::
	msgbox RadioTower2F_SuperNerdText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal RadioTower2FTeacherScript)
RadioTower2F_TeacherScript::
	msgbox RadioTower2F_TeacherText_Placeholder, MSGBOX_NPC
	end

RadioTower2F_TrainerGruntM4::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_4, RadioTower2F_GruntM4SeenText, RadioTower2F_GruntM4BeatenText
	msgbox RadioTower2F_GruntM4AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower2F_TrainerGruntM5::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_5, RadioTower2F_GruntM5SeenText, RadioTower2F_GruntM5BeatenText
	msgbox RadioTower2F_GruntM5AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower2F_TrainerGruntM6::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_6, RadioTower2F_GruntM6SeenText, RadioTower2F_GruntM6BeatenText
	msgbox RadioTower2F_GruntM6AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower2F_TrainerGruntF2::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_2, RadioTower2F_GruntF2SeenText, RadioTower2F_GruntF2BeatenText
	msgbox RadioTower2F_GruntF2AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower2F_BlackBelt1Script::
	msgbox RadioTower2F_BlackBelt1Text, MSGBOX_NPC
	end

RadioTower2F_BlackBelt2Script::
	msgbox RadioTower2F_BlackBelt2Text, MSGBOX_NPC
	end

RadioTower2F_RadioTowerJigglypuff::
	lock
	playmoncry SPECIES_JIGGLYPUFF, CRY_MODE_NORMAL
	msgbox RadioTower2F_RadioTowerJigglypuffText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special AskRememberPassword; Crystal Buena)
RadioTower2F_Buena::
	msgbox RadioTower2F_BuenaDoYouKnowPasswordText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special BuenaPrize; Crystal RadioTowerBuenaPrizeReceptionist)
RadioTower2F_RadioTowerBuenaPrizeReceptionist::
	msgbox RadioTower2F_BuenaReceptionistPointsForPrizesText_Placeholder, MSGBOX_NPC
	end

RadioTower2F_SalesSign::
	msgbox RadioTower2F_SalesSignText, MSGBOX_SIGN
	end

RadioTower2F_OaksPKMNTalkSign::
	msgbox RadioTower2F_OaksPKMNTalkSignText, MSGBOX_SIGN
	end

RadioTower2F_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

RadioTower2F_PokemonRadioSign::
	msgbox RadioTower2F_PokemonRadioSignText, MSGBOX_SIGN
	end

RadioTower2F_SuperNerdText:
	.string "You can listen to the radio anywhere.\n"
	.string "Tune in!$"

RadioTower2F_TeacherText_Placeholder:
	.string "Lullabies on the radio may make POKéMON\n"
	.string "sleep.$"

RadioTower2F_GruntM4SeenText:
	.string "Three years ago, TEAM ROCKET was\n"
	.string "forced to disband.\p"
	.string "But we're making a comeback here!$"

RadioTower2F_GruntM4BeatenText:
	.string "Gwah! Don't get cute!$"

RadioTower2F_GruntM4AfterBattleText:
	.string "We won't let you ruin our plans for our\n"
	.string "comeback!$"

RadioTower2F_GruntM5SeenText:
	.string "We're TEAM ROCKET, the exploiters of\n"
	.string "POKéMON!\p"
	.string "We love being evil! Scared?$"

RadioTower2F_GruntM5BeatenText:
	.string "You think you're a hero?$"

RadioTower2F_GruntM5AfterBattleText:
	.string "We're not always evil. We just do\n"
	.string "whatever we like.$"

RadioTower2F_GruntM6SeenText:
	.string "Hey, hey! Keep out of our way!$"

RadioTower2F_GruntM6BeatenText:
	.string "Arggh. I give up.$"

RadioTower2F_GruntM6AfterBattleText:
	.string "Our EXECUTIVES are trying to take this\n"
	.string "place over.\p"
	.string "They have some big plan. I wonder what\n"
	.string "that is?$"

RadioTower2F_GruntF2SeenText:
	.string "Hahaha!\p"
	.string "How boring. It was far too easy to take\n"
	.string "over this place!\p"
	.string "Come on, keep me amused!$"

RadioTower2F_GruntF2BeatenText:
	.string "Wh-who are you?$"

RadioTower2F_GruntF2AfterBattleText:
	.string "You beat me, and I won't forget it!$"

RadioTower2F_BlackBelt1Text:
	.string "Sorry. Authorized personnel only\n"
	.string "beyond this point.\p"
	.string "It wasn't that way before.\p"
	.string "There's something wrong with the\n"
	.string "DIRECTOR…$"

RadioTower2F_BlackBelt2Text:
	.string "Feel free to look around anywhere.\p"
	.string "The DIRECTOR is nice again, just as he\n"
	.string "was before.$"

RadioTower2F_RadioTowerJigglypuffText:
	.string "JIGGLYPUFF: Jiggly…$"

RadioTower2F_BuenaDoYouKnowPasswordText_Placeholder:
	.string "BUENA: Hi! Did you tune in to my radio\n"
	.string "show?$"

RadioTower2F_BuenaReceptionistPointsForPrizesText_Placeholder:
	.string "You can cash in your saved points for a\n"
	.string "lovely prize of your choice!$"

RadioTower2F_SalesSignText:
	.string "2F SALES$"

RadioTower2F_OaksPKMNTalkSignText:
	.string "PROF.OAK'S POKéMON TALK The Hottest\n"
	.string "Show on the Air!$"

RadioTower2F_PokemonRadioSignText:
	.string "Anywhere, Anytime POKéMON Radio$"
@ END ditto:import_crystal_events
