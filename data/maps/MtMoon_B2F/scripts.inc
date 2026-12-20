@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for MtMoon_B2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION MtMoon_B2F_OnTransition
@ FireRed trigger not placed: (14, 11) VAR_MAP_SCENE_MT_MOON_B2F == 0 -> MtMoon_B2F_EventScript_MiguelTrigger

MtMoon_B2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed MtMoon_B2F_EventScript_DomeFossil)
MtMoon_B2F_EventScript_DomeFossil::
	msgbox MtMoon_B2F_Text_YouWantDomeFossil_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed MtMoon_B2F_EventScript_HelixFossil)
MtMoon_B2F_EventScript_HelixFossil::
	msgbox MtMoon_B2F_Text_YouWantHelixFossil_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed MtMoon_B2F_EventScript_Miguel)
MtMoon_B2F_EventScript_Miguel::
	msgbox MtMoon_B2F_Text_LabOnCinnabarRegeneratesFossils_Placeholder, MSGBOX_NPC
	end

MtMoon_B2F_EventScript_Grunt4::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_4, MtMoon_B2F_Text_Grunt4Intro, MtMoon_B2F_Text_Grunt4Defeat
	msgbox MtMoon_B2F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT, MtMoon_B2F_Text_Grunt1Intro, MtMoon_B2F_Text_Grunt1Defeat
	msgbox MtMoon_B2F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_Grunt3::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_3, MtMoon_B2F_Text_Grunt3Intro, MtMoon_B2F_Text_Grunt3Defeat
	msgbox MtMoon_B2F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_2, MtMoon_B2F_Text_Grunt2Intro, MtMoon_B2F_Text_Grunt2Defeat
	msgbox MtMoon_B2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_B2F_EventScript_ItemStarPiece::
	finditem ITEM_STAR_PIECE
	end

MtMoon_B2F_EventScript_ItemTM46::
	finditem ITEM_TM46
	end

MtMoon_B2F_EventScript_ItemRevive::
	finditem ITEM_REVIVE
	end

MtMoon_B2F_EventScript_ItemAntidote::
	finditem ITEM_ANTIDOTE
	end

MtMoon_B2F_Text_YouWantDomeFossil_Placeholder:
	.string "Do you want the DOME FOSSIL?$"

MtMoon_B2F_Text_YouWantHelixFossil_Placeholder:
	.string "Do you want the HELIX FOSSIL?$"

MtMoon_B2F_Text_LabOnCinnabarRegeneratesFossils_Placeholder:
	.string "Far away, on CINNABAR ISLAND,\n"
	.string "there's a POKéMON LAB.$"

MtMoon_B2F_Text_Grunt4Intro:
	.string "Little kids shouldn't be messing\n"
	.string "around with grown-ups!\p"
	.string "It could be bad news!$"

MtMoon_B2F_Text_Grunt4Defeat:
	.string "I'm steamed!$"

MtMoon_B2F_Text_Grunt4PostBattle:
	.string "POKéMON lived here long before\n"
	.string "people came.$"

MtMoon_B2F_Text_Grunt1Intro:
	.string "We, TEAM ROCKET, shall find the\n"
	.string "fossils!\p"
	.string "Reviving POKéMON from them will\n"
	.string "earn us huge riches!$"

MtMoon_B2F_Text_Grunt1Defeat:
	.string "Urgh!\n"
	.string "Now I'm mad!$"

MtMoon_B2F_Text_Grunt1PostBattle:
	.string "You made me mad!\n"
	.string "TEAM ROCKET will blacklist you!$"

MtMoon_B2F_Text_Grunt3Intro:
	.string "We're pulling a big job here!\n"
	.string "Get lost, kid!$"

MtMoon_B2F_Text_Grunt3Defeat:
	.string "So, you are good…$"

MtMoon_B2F_Text_Grunt3PostBattle:
	.string "If you find a fossil, give it to me\n"
	.string "and scram!$"

MtMoon_B2F_Text_Grunt2Intro:
	.string "We, TEAM ROCKET, are POKéMON\n"
	.string "gangsters!\l"
	.string "We strike fear with our strength!$"

MtMoon_B2F_Text_Grunt2Defeat:
	.string "I blew it!$"

MtMoon_B2F_Text_Grunt2PostBattle:
	.string "Darn it all!\n"
	.string "My associates won't stand for this!$"
@ END ditto:import_frlg_events
