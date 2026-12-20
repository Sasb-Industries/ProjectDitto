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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM10)
RadioTower4F_TrainerGruntM10::
	msgbox RadioTower4F_GruntM10SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerExecutivem2)
RadioTower4F_TrainerExecutivem2::
	msgbox RadioTower4F_Executivem2SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntF4)
RadioTower4F_TrainerGruntF4::
	msgbox RadioTower4F_GruntF4SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerScientistRich)
RadioTower4F_TrainerScientistRich::
	msgbox RadioTower4F_ScientistRichSeenText_Placeholder, MSGBOX_NPC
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

RadioTower4F_GruntM10SeenText_Placeholder:
	.string "You plan to rescue the DIRECTOR?$"

RadioTower4F_Executivem2SeenText_Placeholder:
	.string "Stop! I'm known as the TEAM ROCKET\n"
	.string "fortress!$"

RadioTower4F_GruntF4SeenText_Placeholder:
	.string "Don't I think POKéMON are cute?$"

RadioTower4F_ScientistRichSeenText_Placeholder:
	.string "Most excellent.$"

RadioTower4F_ProductionSignText:
	.string "4F PRODUCTION$"

RadioTower4F_Studio2SignText:
	.string "4F STUDIO 2$"
@ END ditto:import_crystal_events
