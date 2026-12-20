RadioTower1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower1F, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal RadioTower1FReceptionistScript)
RadioTower1F_ReceptionistScript::
	msgbox RadioTower1F_ReceptionistWelcomeText_Placeholder, MSGBOX_NPC
	end

RadioTower1F_LassScript::
	msgbox RadioTower1F_LassText, MSGBOX_NPC
	end

RadioTower1F_YoungsterScript::
	msgbox RadioTower1F_YoungsterText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM3)
RadioTower1F_TrainerGruntM3::
	msgbox RadioTower1F_GruntM3SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special CheckLuckyNumberShowFlag; Crystal RadioTower1FLuckyNumberManScript)
RadioTower1F_LuckyNumberManScript::
	msgbox RadioTower1F_LuckyNumberManAskToPlayText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: playsound; Crystal RadioTower1FRadioCardWomanScript)
RadioTower1F_RadioCardWomanScript::
	msgbox RadioTower1F_RadioCardWomanOfferQuizText_Placeholder, MSGBOX_NPC
	end

RadioTower1F_Directory::
	msgbox RadioTower1F_DirectoryText, MSGBOX_SIGN
	end

RadioTower1F_LuckyChannelSign::
	msgbox RadioTower1F_LuckyChannelSignText, MSGBOX_SIGN
	end

RadioTower1F_ReceptionistWelcomeText_Placeholder:
	.string "Welcome!$"

RadioTower1F_LassText:
	.string "BEN is a fabulous DJ.\p"
	.string "His sweet voice makes me melt!$"

RadioTower1F_YoungsterText:
	.string "I love MARY, from POKéMON TALK.\p"
	.string "I only know what she sounds like,\n"
	.string "though.$"

RadioTower1F_GruntM3SeenText_Placeholder:
	.string "We've finally taken over the RADIO\n"
	.string "TOWER!$"

RadioTower1F_LuckyNumberManAskToPlayText_Placeholder:
	.string "Hi, are you here for the LUCKY NUM-BER\n"
	.string "SHOW?$"

RadioTower1F_RadioCardWomanOfferQuizText_Placeholder:
	.string "We have a special quiz campaign on right\n"
	.string "now.$"

RadioTower1F_DirectoryText:
	.string "1F RECEPTION 2F SALES\p"
	.string "3F PERSONNEL 4F PRODUCTION\p"
	.string "5F DIRECTOR'S OFFICE$"

RadioTower1F_LuckyChannelSignText:
	.string "LUCKY CHANNEL!\p"
	.string "Win with POKéMON ID numbers!\p"
	.string "Trade your POKéMON to collect\n"
	.string "differ-ent ID numbers!$"
@ END ditto:import_crystal_events
