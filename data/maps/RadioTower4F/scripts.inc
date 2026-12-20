@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower4F, translated by tools/ditto/import_crystal_events.py.

RadioTower4F_MapScripts::
	.byte 0

RadioTower4F_FisherScript::
	msgbox RadioTower4F_FisherText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal RadioTower4FDJMaryScript)
RadioTower4F_DJMaryScript::
	msgbox RadioTower4F_DJMaryText_Placeholder, MSGBOX_NPC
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

RadioTower4F_DJMaryText_Placeholder:
	.string "MARY: Why? Why do I have to suffer\n"
	.string "through this?$"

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
