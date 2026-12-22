@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FiveIsland_RocketWarehouse, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD FiveIsland_RocketWarehouse_OnLoad; MAP_SCRIPT_ON_TRANSITION FiveIsland_RocketWarehouse_OnTransition
@ FireRed trigger not placed: (22, 11) VAR_MAP_SCENE_ROCKET_WAREHOUSE == 0 -> FiveIsland_RocketWarehouse_EventScript_Admin2Trigger
@ FireRed trigger not placed: (23, 11) VAR_MAP_SCENE_ROCKET_WAREHOUSE == 0 -> FiveIsland_RocketWarehouse_EventScript_Admin2Trigger
@ FireRed trigger not placed: (24, 11) VAR_MAP_SCENE_ROCKET_WAREHOUSE == 0 -> FiveIsland_RocketWarehouse_EventScript_Admin2Trigger

FiveIsland_RocketWarehouse_MapScripts::
	.byte 0

FiveIsland_RocketWarehouse_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_47, FiveIsland_RocketWarehouse_Text_Grunt2Intro, FiveIsland_RocketWarehouse_Text_Grunt2Defeat
	msgbox FiveIsland_RocketWarehouse_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_RocketWarehouse_EventScript_Grunt3::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_48, FiveIsland_RocketWarehouse_Text_Grunt3Intro, FiveIsland_RocketWarehouse_Text_Grunt3Defeat
	msgbox FiveIsland_RocketWarehouse_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed FiveIsland_RocketWarehouse_EventScript_Admin1)
FiveIsland_RocketWarehouse_EventScript_Admin1::
	msgbox FiveIsland_RocketWarehouse_Text_Admin1Intro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed FiveIsland_RocketWarehouse_EventScript_Admin2)
FiveIsland_RocketWarehouse_EventScript_Admin2::
	msgbox FiveIsland_RocketWarehouse_Text_Admin2Intro_Placeholder, MSGBOX_NPC
	end

FiveIsland_RocketWarehouse_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_42, FiveIsland_RocketWarehouse_Text_Grunt1Intro, FiveIsland_RocketWarehouse_Text_Grunt1Defeat
	msgbox FiveIsland_RocketWarehouse_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed FiveIsland_RocketWarehouse_EventScript_Gideon)
FiveIsland_RocketWarehouse_EventScript_Gideon::
	msgbox FiveIsland_RocketWarehouse_Text_GideonIntro_Placeholder, MSGBOX_NPC
	end

FiveIsland_RocketWarehouse_EventScript_ItemBigPearl::
	finditem ITEM_BIG_PEARL
	end

FiveIsland_RocketWarehouse_EventScript_ItemTM36::
	finditem ITEM_TM36
	end

FiveIsland_RocketWarehouse_EventScript_ItemPearl::
	finditem ITEM_PEARL
	end

FiveIsland_RocketWarehouse_EventScript_ItemUpGrade::
	finditem ITEM_UP_GRADE
	end

@ Project Ditto placeholder: needs hand script (depends on FLAG_DEFEATED_ROCKETS_IN_WAREHOUSE; FireRed FiveIsland_RocketWarehouse_EventScript_Cage)
FiveIsland_RocketWarehouse_EventScript_Cage::
	msgbox FiveIsland_RocketWarehouse_Text_ManyMonsLockedInPen_Placeholder, MSGBOX_SIGN
	end

FiveIsland_RocketWarehouse_EventScript_Computer::
	msgbox FiveIsland_RocketWarehouse_Text_ReportWithGraphsAndText, MSGBOX_SIGN
	end

FiveIsland_RocketWarehouse_Text_Grunt2Intro:
	.string "Did you come here knowing it's\n"
	.string "TEAM ROCKET's WAREHOUSE?$"

FiveIsland_RocketWarehouse_Text_Grunt2Defeat:
	.string "What do you think you're doing?!$"

FiveIsland_RocketWarehouse_Text_Grunt2PostBattle:
	.string "TEAM ROCKET broke up?\n"
	.string "What planet are you from?$"

FiveIsland_RocketWarehouse_Text_Grunt3Intro:
	.string "I got word about you from the\n"
	.string "others.\p"
	.string "But there's no way a kid like you'd\n"
	.string "know our BOSS GIOVANNI!$"

FiveIsland_RocketWarehouse_Text_Grunt3Defeat:
	.string "Don't…you…dare…laugh…$"

FiveIsland_RocketWarehouse_Text_Grunt3PostBattle:
	.string "Don't mess in the doings of adults,\n"
	.string "you jumped-up pip-squeak!$"

FiveIsland_RocketWarehouse_Text_Admin1Intro_Placeholder:
	.string "I don't know or care if what I'm\n"
	.string "doing is right or wrong…$"

FiveIsland_RocketWarehouse_Text_Admin2Intro_Placeholder:
	.string "That's quite enough of you \n"
	.string "playing the hero, kid.$"

FiveIsland_RocketWarehouse_Text_Grunt1Intro:
	.string "Oh, now your POKéMON look strong.\n"
	.string "You're willing to sell them?\p"
	.string "Oh?\n"
	.string "You wanted to battle?$"

FiveIsland_RocketWarehouse_Text_Grunt1Defeat:
	.string "Oh, but…\n"
	.string "Too much!$"

FiveIsland_RocketWarehouse_Text_Grunt1PostBattle:
	.string "We can give you a great price.\n"
	.string "Sell us your POKéMON!$"

FiveIsland_RocketWarehouse_Text_GideonIntro_Placeholder:
	.string "I almost managed to sell the\n"
	.string "SAPPHIRE for huge money…$"

FiveIsland_RocketWarehouse_Text_ManyMonsLockedInPen_Placeholder:
	.string "There are many POKéMON locked\n"
	.string "away in the pen…$"

FiveIsland_RocketWarehouse_Text_ReportWithGraphsAndText:
	.string "A report with graphs and text is on\n"
	.string "the PC monitor.\p"
	.string "“The Influence of Magnetic Waves\n"
	.string "on POKéMON Evolution”…\p"
	.string "… … … … … …\p"
	.string "It's too difficult to understand…$"
@ END ditto:import_frlg_events
