@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_2F_OnLoad

SilphCo_2F_MapScripts::
	.byte 0

SilphCo_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_24, SilphCo_2F_Text_Grunt2Intro, SilphCo_2F_Text_Grunt2Defeat
	msgbox SilphCo_2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Jerry::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_JERRY, SilphCo_2F_Text_JerryIntro, SilphCo_2F_Text_JerryDefeat
	msgbox SilphCo_2F_Text_JerryPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_23, SilphCo_2F_Text_Grunt1Intro, SilphCo_2F_Text_Grunt1Defeat
	msgbox SilphCo_2F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Connor::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_CONNOR, SilphCo_2F_Text_ConnorIntro, SilphCo_2F_Text_ConnorDefeat
	msgbox SilphCo_2F_Text_ConnorPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed SilphCo_2F_EventScript_ThunderWaveTutor)
SilphCo_2F_EventScript_ThunderWaveTutor::
	msgbox SilphCo_2F_Text_ThunderWaveTeach_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_2F_EventScript_Door1)
SilphCo_2F_EventScript_Door1::
	msgbox SilphCo_2F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_2F_EventScript_Door2)
SilphCo_2F_EventScript_Door2::
	msgbox SilphCo_2F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_2F_EventScript_FloorSign::
	msgbox SilphCo_2F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_2F_Text_Grunt2Intro:
	.string "Hey, kid!\n"
	.string "What are you wandering here for?$"

SilphCo_2F_Text_Grunt2Defeat:
	.string "I goofed!$"

SilphCo_2F_Text_Grunt2PostBattle:
	.string "SILPH CO. will be associated with\n"
	.string "TEAM ROCKET!$"

SilphCo_2F_Text_JerryIntro:
	.string "It's off-limits here!\n"
	.string "Go home!$"

SilphCo_2F_Text_JerryDefeat:
	.string "You're good.$"

SilphCo_2F_Text_JerryPostBattle:
	.string "Can you solve the maze in here?\n"
	.string "It's not easy, I tell you!$"

SilphCo_2F_Text_Grunt1Intro:
	.string "No kids are allowed in here!$"

SilphCo_2F_Text_Grunt1Defeat:
	.string "Tough!$"

SilphCo_2F_Text_Grunt1PostBattle:
	.string "Diamond-shaped tiles are teleport\n"
	.string "blocks.\p"
	.string "They're transporters for this\n"
	.string "high-tech building.$"

SilphCo_2F_Text_ConnorIntro:
	.string "Help!\n"
	.string "I'm a SILPH employee.$"

SilphCo_2F_Text_ConnorDefeat:
	.string "How did you know\n"
	.string "I was a ROCKET?$"

SilphCo_2F_Text_ConnorPostBattle:
	.string "I work for both SILPH and TEAM\n"
	.string "ROCKET.$"

SilphCo_2F_Text_ThunderWaveTeach_Placeholder:
	.string "Eeek!\n"
	.string "No! Stop! Help!$"

SilphCo_2F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_2F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "2F$"
@ END ditto:import_frlg_events
