@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_8F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_8F_OnLoad

SilphCo_8F_MapScripts::
	.byte 0

SilphCo_8F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_32, SilphCo_8F_Text_Grunt1Intro, SilphCo_8F_Text_Grunt1Defeat
	msgbox SilphCo_8F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_8F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_36, SilphCo_8F_Text_Grunt2Intro, SilphCo_8F_Text_Grunt2Defeat
	msgbox SilphCo_8F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_8F_EventScript_Parker::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_PARKER, SilphCo_8F_Text_ParkerIntro, SilphCo_8F_Text_ParkerDefeat
	msgbox SilphCo_8F_Text_ParkerPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_8F_EventScript_WorkerM)
SilphCo_8F_EventScript_WorkerM::
	msgbox SilphCo_8F_Text_WonderIfSilphIsFinished_Placeholder, MSGBOX_NPC
	end

SilphCo_8F_EventScript_ItemIron::
	finditem ITEM_IRON
	end

SilphCo_8F_EventScript_Scientist::
	lock
	faceplayer
	msgbox SilphCo_8F_Text_ToRocketBossMonsAreTools
	release
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_8F_EventScript_Door)
SilphCo_8F_EventScript_Door::
	msgbox SilphCo_8F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_8F_EventScript_FloorSign::
	msgbox SilphCo_8F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_8F_Text_Grunt1Intro:
	.string "That's as far as you'll go!$"

SilphCo_8F_Text_Grunt1Defeat:
	.string "Not enough grit!$"

SilphCo_8F_Text_Grunt1PostBattle:
	.string "If you don't turn back…\n"
	.string "I'll call for backup!$"

SilphCo_8F_Text_Grunt2Intro:
	.string "I am one of the four ROCKET\n"
	.string "BROTHERS!$"

SilphCo_8F_Text_Grunt2Defeat:
	.string "Whoo!\n"
	.string "Oh, Brothers!$"

SilphCo_8F_Text_Grunt2PostBattle:
	.string "I'll leave you up to my brothers.$"

SilphCo_8F_Text_ParkerIntro:
	.string "You're causing us problems!$"

SilphCo_8F_Text_ParkerDefeat:
	.string "Huh?\n"
	.string "I lost?$"

SilphCo_8F_Text_ParkerPostBattle:
	.string "So, what do you think of SILPH\n"
	.string "BUILDING's maze?$"

SilphCo_8F_Text_WonderIfSilphIsFinished_Placeholder:
	.string "I wonder if SILPH is finished…$"

SilphCo_8F_Text_ToRocketBossMonsAreTools:
	.string "TEAM ROCKET's BOSS is terribly\n"
	.string "cruel!\p"
	.string "To him, POKéMON are just tools to\n"
	.string "be used.\p"
	.string "What will happen if that tyrant\n"
	.string "takes over our company…$"

SilphCo_8F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_8F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "8F$"
@ END ditto:import_frlg_events
