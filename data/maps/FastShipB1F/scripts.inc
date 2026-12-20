@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShipB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): FastShipB1FNoop1Scene, SCENE_FASTSHIPB1F_SAILOR_BLOCKS
@ Crystal scene script not ported (story state): FastShipB1FNoop2Scene, SCENE_FASTSHIPB1F_NOOP
@ Crystal trigger not placed: (30, 7) SCENE_FASTSHIPB1F_SAILOR_BLOCKS -> FastShipB1FSailorBlocksLeft
@ Crystal trigger not placed: (31, 7) SCENE_FASTSHIPB1F_SAILOR_BLOCKS -> FastShipB1FSailorBlocksRight

FastShipB1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (sets story state: setevent; Crystal FastShipB1FSailorScript)
FastShipB1F_SailorScript::
	msgbox FastShipB1F_OnDutySailorText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSailorJeff)
FastShipB1F_TrainerSailorJeff::
	msgbox FastShipB1F_SailorJeffSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPicnickerDebra)
FastShipB1F_TrainerPicnickerDebra::
	msgbox FastShipB1F_PicnickerDebraSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerJugglerFritz)
FastShipB1F_TrainerJugglerFritz::
	msgbox FastShipB1F_JugglerFritzSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSailorGarrett)
FastShipB1F_TrainerSailorGarrett::
	msgbox FastShipB1F_SailorGarrettSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherJonah)
FastShipB1F_TrainerFisherJonah::
	msgbox FastShipB1F_FisherJonahSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBlackbeltWai)
FastShipB1F_TrainerBlackbeltWai::
	msgbox FastShipB1F_BlackbeltWaiSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSailorKenneth)
FastShipB1F_TrainerSailorKenneth::
	msgbox FastShipB1F_SailorKennethSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTeacherShirley)
FastShipB1F_TrainerTeacherShirley::
	msgbox FastShipB1F_TeacherShirleySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSchoolboyNate)
FastShipB1F_TrainerSchoolboyNate::
	msgbox FastShipB1F_SchoolboyNateSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSchoolboyRicky)
FastShipB1F_TrainerSchoolboyRicky::
	msgbox FastShipB1F_SchoolboyRickySeenText_Placeholder, MSGBOX_NPC
	end

FastShipB1F_Trashcan::
	goto DittoJohto_EventScript_TrashCan

FastShipB1F_OnDutySailorText_Placeholder:
	.string "Hey, kid. Could I get you to look for my\n"
	.string "buddy?$"

FastShipB1F_SailorJeffSeenText_Placeholder:
	.string "Nothing beats a battle when I'm on my\n"
	.string "break.$"

FastShipB1F_PicnickerDebraSeenText_Placeholder:
	.string "I'm so bored. Want to battle?$"

FastShipB1F_JugglerFritzSeenText_Placeholder:
	.string "Urrf… I'm seasick!$"

FastShipB1F_SailorGarrettSeenText_Placeholder:
	.string "This is where we sailors work!$"

FastShipB1F_FisherJonahSeenText_Placeholder:
	.string "Even though we're out on the sea, I\n"
	.string "can't fish!$"

FastShipB1F_BlackbeltWaiSeenText_Placeholder:
	.string "I'm building up my legs by bracing\n"
	.string "against the ship's rocking!$"

FastShipB1F_SailorKennethSeenText_Placeholder:
	.string "I'm a sailor man!$"

FastShipB1F_TeacherShirleySeenText_Placeholder:
	.string "Don't lay a finger on my students!$"

FastShipB1F_SchoolboyNateSeenText_Placeholder:
	.string "Do you know the RUINS OF ALPH?$"

FastShipB1F_SchoolboyRickySeenText_Placeholder:
	.string "There are some odd stone panels in the\n"
	.string "RUINS OF ALPH.$"
@ END ditto:import_crystal_events
