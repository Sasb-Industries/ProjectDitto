@ Hand-written (Project Ditto, Johto area 7). Buena's password show is text only (design.md): no BLUE CARD,
@ no points, no prizes.
RadioTower2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RadioTower2F_OnTransition
	.byte 0

RadioTower2F_OnTransition::
	call RadioTower_EventScript_SetObjects
	end

RadioTower2F_TeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower2F_EventScript_TeacherNormal
	goto_if_set FLAG_JOHTO_STORY_ROCKET_TAKEOVER, RadioTower2F_EventScript_TeacherRockets
RadioTower2F_EventScript_TeacherNormal::
	msgbox RadioTower2F_Text_RadioTower2FTeacherText, MSGBOX_DEFAULT
	release
	end

RadioTower2F_EventScript_TeacherRockets::
	msgbox RadioTower2F_Text_RadioTower2FTeacherText_Rockets, MSGBOX_DEFAULT
	release
	end

RadioTower2F_Buena::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower2F_EventScript_BuenaShow
	goto_if_set FLAG_JOHTO_STORY_ROCKET_TAKEOVER, RadioTower2F_EventScript_BuenaHelp
RadioTower2F_EventScript_BuenaShow::
	msgbox RadioTower2F_Text_Buena, MSGBOX_DEFAULT
	release
	end

RadioTower2F_EventScript_BuenaHelp::
	msgbox RadioTower2F_Text_RadioTower2FBuenaPasswordIsHelpText, MSGBOX_DEFAULT
	release
	end

RadioTower2F_RadioTowerBuenaPrizeReceptionist::
	msgbox RadioTower2F_Text_BuenaReceptionist, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
RadioTower2F_Text_Buena:
	.string "BUENA: Hi! I'm BUENA!\p"
	.string "Tune in to my PASSWORD SHOW!$"

@ Project Ditto: NEW LINE for Sasha's review
RadioTower2F_Text_BuenaReceptionist:
	.string "The PASSWORD SHOW is all about fun.\n"
	.string "We don't give out prizes these days.$"

RadioTower2F_Text_RadioTower2FTeacherText:
	.string "Lullabies on the radio may make POKéMON\n"
	.string "sleep.$"

RadioTower2F_Text_RadioTower2FTeacherText_Rockets:
	.string "Why would they want to take over the\n"
	.string "RADIO TOWER?$"

RadioTower2F_Text_RadioTower2FBuenaPasswordIsHelpText:
	.string "BUENA: Huh? Today's password?\p"
	.string "HELP, of course!$"

RadioTower2F_TrainerGruntM4::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_4, RadioTower2F_GruntM4SeenText, RadioTower2F_GruntM4BeatenText
	msgbox RadioTower2F_GruntM4AfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto: NEW LINE for Sasha's review (TEAM ROCKET has only just lost at SILPH CO.)
RadioTower2F_GruntM4SeenText:
	.string "They say TEAM ROCKET was finished at\n"
	.string "SILPH CO.\p"
	.string "But we're making a comeback here!$"

RadioTower2F_GruntM4BeatenText:
	.string "Gwah! Don't get cute!$"

RadioTower2F_GruntM4AfterBattleText:
	.string "We won't let you ruin our plans for our\n"
	.string "comeback!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower2F, translated by tools/ditto/import_crystal_events.py.

RadioTower2F_SuperNerdScript::
	msgbox RadioTower2F_SuperNerdText, MSGBOX_NPC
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

RadioTower2F_SalesSignText:
	.string "2F SALES$"

RadioTower2F_OaksPKMNTalkSignText:
	.string "PROF.OAK'S POKéMON TALK\p"
	.string "The Hottest Show on the Air!$"

RadioTower2F_PokemonRadioSignText:
	.string "Anywhere, Anytime POKéMON Radio$"
@ END ditto:import_crystal_events
