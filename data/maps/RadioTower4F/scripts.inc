@ Hand-written (Project Ditto, Johto area 7). DJ MARY's PINK BOW has no Gen 3 form: a SILK SCARF, as for
@ Tuscany's (area 1).
RadioTower4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RadioTower4F_OnTransition
	.byte 0

RadioTower4F_OnTransition::
	call RadioTower_EventScript_SetObjects
	end

RadioTower4F_DJMaryScript::
	lock
	faceplayer
	@ Project Ditto: her wish for Jirachi, once her present is given.
	goto_if_unset FLAG_JOHTO_A7_GOT_PINK_BOW, RadioTower4F_EventScript_MaryBeforeGift
	goto_if_set FLAG_JOHTO_WISH_STARTED, DittoWish_EventScript_Mary
	goto RadioTower4F_EventScript_MaryAfter

RadioTower4F_EventScript_MaryBeforeGift::
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower4F_EventScript_MaryReward
	msgbox RadioTower4F_Text_RadioTower4FDJMaryText, MSGBOX_DEFAULT
	release
	end

RadioTower4F_EventScript_MaryReward::
	msgbox RadioTower4F_Text_RadioTower4FDJMaryText_ClearedRockets, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, RadioTower4F_EventScript_MaryNoRoom
	setflag FLAG_JOHTO_A7_GOT_PINK_BOW
	msgbox RadioTower4F_Text_RadioTower4FDJMaryText_GivePinkBow, MSGBOX_DEFAULT
RadioTower4F_EventScript_MaryNoRoom::
	release
	end

RadioTower4F_EventScript_MaryAfter::
	msgbox RadioTower4F_Text_RadioTower4FDJMaryText_After, MSGBOX_DEFAULT
	release
	end

RadioTower4F_Text_RadioTower4FDJMaryText:
	.string "MARY: Why? Why do I have to suffer\n"
	.string "through this?\p"
	.string "MEOWTH, help me!$"

RadioTower4F_Text_RadioTower4FDJMaryText_ClearedRockets:
	.string "MARY: Oh! You're my little savior!\p"
	.string "Will you take this as my thanks?$"

RadioTower4F_Text_RadioTower4FDJMaryText_GivePinkBow:
	.string "MARY: It's just right for POKéMON that\n"
	.string "know normal-type moves.$"

RadioTower4F_Text_RadioTower4FDJMaryText_After:
	.string "MARY: Please tune into me on PROF.\p"
	.string "OAK'S POKéMON TALK show.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower4F, translated by tools/ditto/import_crystal_events.py.

RadioTower4F_FisherScript::
	msgbox RadioTower4F_FisherText, MSGBOX_NPC
	end

RadioTower4F_RadioTowerMeowth::
	lock
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox RadioTower4F_RadioTowerMeowthText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

RadioTower4F_TrainerGruntM10::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_10, RadioTower4F_GruntM10SeenText, RadioTower4F_GruntM10BeatenText
	msgbox RadioTower4F_GruntM10AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower4F_TrainerExecutivem2::
	trainerbattle_single TRAINER_JOHTO_EXECUTIVEM_2, RadioTower4F_Executivem2SeenText, RadioTower4F_Executivem2BeatenText
	msgbox RadioTower4F_Executivem2AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower4F_TrainerGruntF4::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_4, RadioTower4F_GruntF4SeenText, RadioTower4F_GruntF4BeatenText
	msgbox RadioTower4F_GruntF4AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower4F_TrainerScientistRich::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_RICH, RadioTower4F_ScientistRichSeenText, RadioTower4F_ScientistRichBeatenText
	msgbox RadioTower4F_ScientistRichAfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower4F_ProductionSign::
	msgbox RadioTower4F_ProductionSignText, MSGBOX_SIGN
	end

RadioTower4F_Studio2Sign::
	msgbox RadioTower4F_Studio2SignText, MSGBOX_SIGN
	end

RadioTower4F_FisherText:
	.string "I listened to the radio while I was at\n"
	.string "the RUINS.\p"
	.string "I heard a strange broadcast there.$"

RadioTower4F_RadioTowerMeowthText:
	.string "MEOWTH: Meowth…$"

RadioTower4F_GruntM10SeenText:
	.string "You plan to rescue the DIRECTOR?\p"
	.string "That won't be possible because I'm\n"
	.string "going to beat you!$"

RadioTower4F_GruntM10BeatenText:
	.string "No! Unbelievable!$"

RadioTower4F_GruntM10AfterBattleText:
	.string "I don't believe it! I was beaten!$"

RadioTower4F_Executivem2SeenText:
	.string "Stop! I'm known as the TEAM ROCKET\n"
	.string "fortress!\p"
	.string "You're not taking another step!$"

RadioTower4F_Executivem2BeatenText:
	.string "The fortress came down!$"

RadioTower4F_Executivem2AfterBattleText:
	.string "You've earned my respect, so here's\n"
	.string "some advice.\p"
	.string "It's not too late. You can still turn\n"
	.string "back.$"

RadioTower4F_GruntF4SeenText:
	.string "Don't I think POKéMON are cute?\p"
	.string "I'll think my POKéMON are cute-- after\n"
	.string "they beat yours!$"

RadioTower4F_GruntF4BeatenText:
	.string "Oh, no! They're so useless!$"

RadioTower4F_GruntF4AfterBattleText:
	.string "I love my beautiful self!\p"
	.string "Who cares about POKéMON?$"

RadioTower4F_ScientistRichSeenText:
	.string "Most excellent.\p"
	.string "This RADIO TOWER will fulfill our grand\n"
	.string "design.$"

RadioTower4F_ScientistRichBeatenText:
	.string "Hmmm…\p"
	.string "All grand plans come with snags.$"

RadioTower4F_ScientistRichAfterBattleText:
	.string "Do you honestly believe you can stop\n"
	.string "TEAM ROCKET?$"

RadioTower4F_ProductionSignText:
	.string "4F PRODUCTION$"

RadioTower4F_Studio2SignText:
	.string "4F STUDIO 2$"
@ END ditto:import_crystal_events
