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

FastShipB1F_TrainerSailorJeff::
	trainerbattle_single TRAINER_JOHTO_SAILOR_JEFF, FastShipB1F_SailorJeffSeenText, FastShipB1F_SailorJeffBeatenText
	msgbox FastShipB1F_SailorJeffAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerPicnickerDebra::
	trainerbattle_single TRAINER_JOHTO_PICNICKER_DEBRA, FastShipB1F_PicnickerDebraSeenText, FastShipB1F_PicnickerDebraBeatenText
	msgbox FastShipB1F_PicnickerDebraAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerJugglerFritz::
	trainerbattle_single TRAINER_JOHTO_JUGGLER_FRITZ, FastShipB1F_JugglerFritzSeenText, FastShipB1F_JugglerFritzBeatenText
	msgbox FastShipB1F_JugglerFritzAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerSailorGarrett::
	trainerbattle_single TRAINER_JOHTO_SAILOR_GARRETT, FastShipB1F_SailorGarrettSeenText, FastShipB1F_SailorGarrettBeatenText
	msgbox FastShipB1F_SailorGarrettAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerFisherJonah::
	trainerbattle_single TRAINER_JOHTO_FISHER_JONAH, FastShipB1F_FisherJonahSeenText, FastShipB1F_FisherJonahBeatenText
	msgbox FastShipB1F_FisherJonahAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerBlackbeltWai::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_WAI, FastShipB1F_BlackbeltWaiSeenText, FastShipB1F_BlackbeltWaiBeatenText
	msgbox FastShipB1F_BlackbeltWaiAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerSailorKenneth::
	trainerbattle_single TRAINER_JOHTO_SAILOR_KENNETH, FastShipB1F_SailorKennethSeenText, FastShipB1F_SailorKennethBeatenText
	msgbox FastShipB1F_SailorKennethAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerTeacherShirley::
	trainerbattle_single TRAINER_JOHTO_TEACHER_SHIRLEY, FastShipB1F_TeacherShirleySeenText, FastShipB1F_TeacherShirleyBeatenText
	msgbox FastShipB1F_TeacherShirleyAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerSchoolboyNate::
	trainerbattle_single TRAINER_JOHTO_SCHOOLBOY_NATE, FastShipB1F_SchoolboyNateSeenText, FastShipB1F_SchoolboyNateBeatenText
	msgbox FastShipB1F_SchoolboyNateAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_TrainerSchoolboyRicky::
	trainerbattle_single TRAINER_JOHTO_SCHOOLBOY_RICKY, FastShipB1F_SchoolboyRickySeenText, FastShipB1F_SchoolboyRickyBeatenText
	msgbox FastShipB1F_SchoolboyRickyAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipB1F_Trashcan::
	goto DittoJohto_EventScript_TrashCan

FastShipB1F_OnDutySailorText_Placeholder:
	.string "Hey, kid. Could I get you to look for my\n"
	.string "buddy?$"

FastShipB1F_SailorJeffSeenText:
	.string "Nothing beats a battle when I'm on my\n"
	.string "break.$"

FastShipB1F_SailorJeffBeatenText:
	.string "Win or lose, my break's over!$"

FastShipB1F_SailorJeffAfterBattleText:
	.string "I guess I can't win if I don't get\n"
	.string "serious.$"

FastShipB1F_PicnickerDebraSeenText:
	.string "I'm so bored. Want to battle?$"

FastShipB1F_PicnickerDebraBeatenText:
	.string "Yow! You're too strong!$"

FastShipB1F_PicnickerDebraAfterBattleText:
	.string "SAFFRON, CELADON… I hear there are\n"
	.string "many big cities in KANTO.$"

FastShipB1F_JugglerFritzSeenText:
	.string "Urrf… I'm seasick!$"

FastShipB1F_JugglerFritzBeatenText:
	.string "I can't move anymore…$"

FastShipB1F_JugglerFritzAfterBattleText:
	.string "No more ships for me. Next time, I'm\n"
	.string "taking the MAGNET TRAIN.$"

FastShipB1F_SailorGarrettSeenText:
	.string "This is where we sailors work!$"

FastShipB1F_SailorGarrettBeatenText:
	.string "I lost on my home field…$"

FastShipB1F_SailorGarrettAfterBattleText:
	.string "We get different passengers from\n"
	.string "VERMILION CITY to OLIVINE CITY.$"

FastShipB1F_FisherJonahSeenText:
	.string "Even though we're out on the sea, I\n"
	.string "can't fish!\p"
	.string "This is boring! Let's battle!$"

FastShipB1F_FisherJonahBeatenText:
	.string "I… I'm not bored anymore…$"

FastShipB1F_FisherJonahAfterBattleText:
	.string "I plan to fish off VERMILION's pier.$"

FastShipB1F_BlackbeltWaiSeenText:
	.string "I'm building up my legs by bracing\n"
	.string "against the ship's rocking!$"

FastShipB1F_BlackbeltWaiBeatenText:
	.string "Rocked and rolled over!$"

FastShipB1F_BlackbeltWaiAfterBattleText:
	.string "I couldn't find the KARATE KING in\n"
	.string "JOHTO.\p"
	.string "He's supposed to be training in a cave\n"
	.string "somewhere.$"

FastShipB1F_SailorKennethSeenText:
	.string "I'm a sailor man!\p"
	.string "But I'm training POKéMON, so I can\n"
	.string "become the CHAMP!$"

FastShipB1F_SailorKennethBeatenText:
	.string "My lack of training is obvious…$"

FastShipB1F_SailorKennethAfterBattleText:
	.string "Eight BADGES! They must prove that\n"
	.string "you've beaten GYM LEADERS.\p"
	.string "No wonder you're so good!$"

FastShipB1F_TeacherShirleySeenText:
	.string "Don't lay a finger on my students!$"

FastShipB1F_TeacherShirleyBeatenText:
	.string "Aaack!$"

FastShipB1F_TeacherShirleyAfterBattleText:
	.string "We're on a field trip to the RUINS\n"
	.string "outside VIOLET.$"

FastShipB1F_SchoolboyNateSeenText:
	.string "Do you know the RUINS OF ALPH?$"

FastShipB1F_SchoolboyNateBeatenText:
	.string "Yaargh!$"

FastShipB1F_SchoolboyNateAfterBattleText:
	.string "Radios pick up strange signals inside\n"
	.string "the RUINS.$"

FastShipB1F_SchoolboyRickySeenText:
	.string "There are some odd stone panels in the\n"
	.string "RUINS OF ALPH.$"

FastShipB1F_SchoolboyRickyBeatenText:
	.string "I was done in!$"

FastShipB1F_SchoolboyRickyAfterBattleText:
	.string "I read that there are four of those\n"
	.string "stone panels.$"
@ END ditto:import_crystal_events
