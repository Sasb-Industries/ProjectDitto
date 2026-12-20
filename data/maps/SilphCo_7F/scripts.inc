@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_7F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_7F_OnLoad; MAP_SCRIPT_ON_TRANSITION SilphCo_7F_OnTransition
@ FireRed trigger not placed: (2, 4) VAR_MAP_SCENE_SILPH_CO_7F == 0 -> SilphCo_7F_EventScript_RivalTriggerTop
@ FireRed trigger not placed: (2, 5) VAR_MAP_SCENE_SILPH_CO_7F == 0 -> SilphCo_7F_EventScript_RivalTriggerBottom

SilphCo_7F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed SilphCo_7F_EventScript_LaprasGuy)
SilphCo_7F_EventScript_LaprasGuy::
	msgbox SilphCo_7F_Text_HaveMonForSavingUs_Placeholder, MSGBOX_NPC
	end

SilphCo_7F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_33, SilphCo_7F_Text_Grunt1Intro, SilphCo_7F_Text_Grunt1Defeat
	msgbox SilphCo_7F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_7F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_34, SilphCo_7F_Text_Grunt2Intro, SilphCo_7F_Text_Grunt2Defeat
	msgbox SilphCo_7F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_7F_EventScript_Grunt3::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_35, SilphCo_7F_Text_Grunt3Intro, SilphCo_7F_Text_Grunt3Defeat
	msgbox SilphCo_7F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_7F_EventScript_WorkerF)
SilphCo_7F_EventScript_WorkerF::
	msgbox SilphCo_7F_Text_ReallyDangerousHere_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_7F_EventScript_WorkerM1)
SilphCo_7F_EventScript_WorkerM1::
	msgbox SilphCo_7F_Text_RocketsAfterMasterBall_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_7F_EventScript_WorkerM2)
SilphCo_7F_EventScript_WorkerM2::
	msgbox SilphCo_7F_Text_BadIfTeamRocketTookOver_Placeholder, MSGBOX_NPC
	end

SilphCo_7F_EventScript_Joshua::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_JOSHUA, SilphCo_7F_Text_JoshuaIntro, SilphCo_7F_Text_JoshuaDefeat
	msgbox SilphCo_7F_Text_JoshuaPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_7F_EventScript_ItemCalcium::
	finditem ITEM_CALCIUM
	end

SilphCo_7F_EventScript_ItemTM08::
	finditem ITEM_TM08
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_7F_EventScript_Door1)
SilphCo_7F_EventScript_Door1::
	msgbox SilphCo_7F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_7F_EventScript_Door2)
SilphCo_7F_EventScript_Door2::
	msgbox SilphCo_7F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_7F_EventScript_Door3)
SilphCo_7F_EventScript_Door3::
	msgbox SilphCo_7F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_7F_EventScript_FloorSign::
	msgbox SilphCo_7F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_7F_Text_HaveMonForSavingUs_Placeholder:
	.string "Oh! Hi! You're not a ROCKET!\n"
	.string "You came to save us?\l"
	.string "Why, thank you!$"

SilphCo_7F_Text_Grunt1Intro:
	.string "I am one of the four ROCKET\n"
	.string "BROTHERS!$"

SilphCo_7F_Text_Grunt1Defeat:
	.string "Aack!\n"
	.string "Brothers, I lost!$"

SilphCo_7F_Text_Grunt1PostBattle:
	.string "Doesn't matter.\n"
	.string "My brothers will repay the favor!$"

SilphCo_7F_Text_Grunt2Intro:
	.string "A child intruder?\n"
	.string "That must be you!$"

SilphCo_7F_Text_Grunt2Defeat:
	.string "Fine!\n"
	.string "I lost!$"

SilphCo_7F_Text_Grunt2PostBattle:
	.string "Go on home before my BOSS gets\n"
	.string "ticked off!$"

SilphCo_7F_Text_Grunt3Intro:
	.string "Uh-oh!\n"
	.string "I smell a little mouse!$"

SilphCo_7F_Text_Grunt3Defeat:
	.string "Lights out!$"

SilphCo_7F_Text_Grunt3PostBattle:
	.string "You won't find my BOSS by just\n"
	.string "scurrying around!$"

SilphCo_7F_Text_ReallyDangerousHere_Placeholder:
	.string "You!\n"
	.string "It's really dangerous here!$"

SilphCo_7F_Text_RocketsAfterMasterBall_Placeholder:
	.string "TEAM ROCKET was after the MASTER\n"
	.string "BALL, which catches any POKéMON.$"

SilphCo_7F_Text_BadIfTeamRocketTookOver_Placeholder:
	.string "It would be bad if TEAM ROCKET\n"
	.string "took over SILPH or our POKéMON.$"

SilphCo_7F_Text_JoshuaIntro:
	.string "Heheh!\p"
	.string "You mistook me for a SILPH worker?$"

SilphCo_7F_Text_JoshuaDefeat:
	.string "I'm done!$"

SilphCo_7F_Text_JoshuaPostBattle:
	.string "Despite your age, you are a\n"
	.string "skilled TRAINER!$"

SilphCo_7F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_7F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "7F$"
@ END ditto:import_frlg_events
