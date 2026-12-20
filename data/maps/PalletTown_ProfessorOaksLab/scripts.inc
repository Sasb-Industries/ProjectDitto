@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PalletTown_ProfessorOaksLab, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION PalletTown_ProfessorOaksLab_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PalletTown_ProfessorOaksLab_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PalletTown_ProfessorOaksLab_OnFrame
@ FireRed trigger not placed: (5, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 2 -> PalletTown_ProfessorOaksLab_EventScript_LeaveStarterSceneTrigger
@ FireRed trigger not placed: (6, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 2 -> PalletTown_ProfessorOaksLab_EventScript_LeaveStarterSceneTrigger
@ FireRed trigger not placed: (7, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 2 -> PalletTown_ProfessorOaksLab_EventScript_LeaveStarterSceneTrigger
@ FireRed trigger not placed: (5, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 3 -> PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerLeft
@ FireRed trigger not placed: (6, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 3 -> PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerMid
@ FireRed trigger not placed: (7, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 3 -> PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerRight

PalletTown_ProfessorOaksLab_MapScripts::
	.byte 0

PalletTown_ProfessorOaksLab_EventScript_Aide1::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_Aide1GameClear
	msgbox PalletTown_ProfessorOaksLab_Text_StudyAsOaksAide
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide1GameClear::
	msgbox PalletTown_ProfessorOaksLab_Text_OakIsGoingToHaveRadioShow
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide3::
	lock
	faceplayer
	msgbox PalletTown_ProfessorOaksLab_Text_OakIsAuthorityOnMons
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide2::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_Aide2GameClear
	msgbox PalletTown_ProfessorOaksLab_Text_StudyAsOaksAide
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide2GameClear::
	msgbox PalletTown_ProfessorOaksLab_Text_DaisyWillGroomMons
	release
	end

@ Project Ditto placeholder: needs hand script (depends on SHOWED_OAK_COMPLETE_DEX; FireRed PalletTown_ProfessorOaksLab_EventScript_ProfOak)
PalletTown_ProfessorOaksLab_EventScript_ProfOak::
	msgbox PalletTown_ProfessorOaksLab_Text_OakWhichOneWillYouChoose_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed PalletTown_ProfessorOaksLab_EventScript_BulbasaurBall)
PalletTown_ProfessorOaksLab_EventScript_BulbasaurBall::
	msgbox PalletTown_ProfessorOaksLab_Text_ThoseArePokeBalls_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed PalletTown_ProfessorOaksLab_EventScript_SquirtleBall)
PalletTown_ProfessorOaksLab_EventScript_SquirtleBall::
	msgbox PalletTown_ProfessorOaksLab_Text_ThoseArePokeBalls_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed PalletTown_ProfessorOaksLab_EventScript_CharmanderBall)
PalletTown_ProfessorOaksLab_EventScript_CharmanderBall::
	msgbox PalletTown_ProfessorOaksLab_Text_ThoseArePokeBalls_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_eq; FireRed PalletTown_ProfessorOaksLab_EventScript_Rival)
PalletTown_ProfessorOaksLab_EventScript_Rival::
	msgbox PalletTown_ProfessorOaksLab_Text_RivalGrampsIsntAround_Placeholder, MSGBOX_NPC
	end

PalletTown_ProfessorOaksLab_EventScript_Pokedex::
	msgbox PalletTown_ProfessorOaksLab_Text_BlankEncyclopedia, MSGBOX_NPC
	end

PalletTown_ProfessorOaksLab_EventScript_Computer::
	msgbox PalletTown_ProfessorOaksLab_Text_EmailMessage, MSGBOX_SIGN
	end

PalletTown_ProfessorOaksLab_EventScript_LeftSign::
	msgbox PalletTown_ProfessorOaksLab_Text_PressStartToOpenMenu, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed PalletTown_ProfessorOaksLab_EventScript_RightSign)
PalletTown_ProfessorOaksLab_EventScript_RightSign::
	msgbox PalletTown_ProfessorOaksLab_Text_SaveOptionInMenu_Placeholder, MSGBOX_SIGN
	end

PalletTown_ProfessorOaksLab_Text_StudyAsOaksAide:
	.string "I study POKéMON as PROF. OAK's\n"
	.string "AIDE.$"

PalletTown_ProfessorOaksLab_Text_OakIsGoingToHaveRadioShow:
	.string "PROF. OAK is going to have his own\n"
	.string "radio show soon.\p"
	.string "The program will be called PROF.\n"
	.string "OAK's POKéMON SEMINAR.$"

PalletTown_ProfessorOaksLab_Text_OakIsAuthorityOnMons:
	.string "PROF. OAK may not look like much,\n"
	.string "but he's the authority on POKéMON.\p"
	.string "Many POKéMON TRAINERS hold him in\n"
	.string "high regard.$"

PalletTown_ProfessorOaksLab_Text_DaisyWillGroomMons:
	.string "Hi, {PLAYER}. I bet you've become\n"
	.string "good friends with your POKéMON.\p"
	.string "By the way, did you know about\n"
	.string "DAISY?\p"
	.string "If you show DAISY your POKéMON,\n"
	.string "she can tell how much it likes you.\p"
	.string "Occasionally, she will even groom\n"
	.string "a POKéMON for you.\p"
	.string "This is a secret, so please don't\n"
	.string "tell anyone.$"

PalletTown_ProfessorOaksLab_Text_OakWhichOneWillYouChoose_Placeholder:
	.string "OAK: Now, {PLAYER}.$"

PalletTown_ProfessorOaksLab_Text_ThoseArePokeBalls_Placeholder:
	.string "Those are POKé BALLS.\n"
	.string "They contain POKéMON!$"

PalletTown_ProfessorOaksLab_Text_RivalGrampsIsntAround_Placeholder:
	.string "{KANTO_RIVAL}: What, it's only {PLAYER}?\n"
	.string "Gramps isn't around.$"

PalletTown_ProfessorOaksLab_Text_BlankEncyclopedia:
	.string "It's like an encyclopedia, but the\n"
	.string "pages are blank.$"

PalletTown_ProfessorOaksLab_Text_EmailMessage:
	.string "There's an e-mail message here.\p"
	.string "…\p"
	.string "Finally!\n"
	.string "The ultimate TRAINERS of the\l"
	.string "POKéMON LEAGUE are ready to\l"
	.string "take on all comers!\p"
	.string "Bring your best POKéMON and see\n"
	.string "how you rate as a TRAINER!\p"
	.string "POKéMON LEAGUE HQ\n"
	.string "INDIGO PLATEAU\p"
	.string "PROF. OAK, please visit us!\n"
	.string "…$"

PalletTown_ProfessorOaksLab_Text_PressStartToOpenMenu:
	.string "Press START to open the MENU!$"

PalletTown_ProfessorOaksLab_Text_SaveOptionInMenu_Placeholder:
	.string "The SAVE option is on the MENU.\n"
	.string "Use it regularly.$"
@ END ditto:import_frlg_events
