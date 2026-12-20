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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM4)
RadioTower2F_TrainerGruntM4::
	msgbox RadioTower2F_GruntM4SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM5)
RadioTower2F_TrainerGruntM5::
	msgbox RadioTower2F_GruntM5SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM6)
RadioTower2F_TrainerGruntM6::
	msgbox RadioTower2F_GruntM6SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntF2)
RadioTower2F_TrainerGruntF2::
	msgbox RadioTower2F_GruntF2SeenText_Placeholder, MSGBOX_NPC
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

RadioTower2F_GruntM4SeenText_Placeholder:
	.string "Three years ago, TEAM ROCKET was\n"
	.string "forced to disband.$"

RadioTower2F_GruntM5SeenText_Placeholder:
	.string "We're TEAM ROCKET, the exploiters of\n"
	.string "POKéMON!$"

RadioTower2F_GruntM6SeenText_Placeholder:
	.string "Hey, hey! Keep out of our way!$"

RadioTower2F_GruntF2SeenText_Placeholder:
	.string "Hahaha!$"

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
