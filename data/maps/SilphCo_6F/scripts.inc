@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_6F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_6F_OnLoad

SilphCo_6F_MapScripts::
	.byte 0

SilphCo_6F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_30, SilphCo_6F_Text_Grunt1Intro, SilphCo_6F_Text_Grunt1Defeat
	msgbox SilphCo_6F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_6F_EventScript_WorkerM1)
SilphCo_6F_EventScript_WorkerM1::
	msgbox SilphCo_6F_Text_HelpMePlease_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_6F_EventScript_WorkerF1)
SilphCo_6F_EventScript_WorkerF1::
	msgbox SilphCo_6F_Text_ThatManIsSuchACoward_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_6F_EventScript_WorkerM2)
SilphCo_6F_EventScript_WorkerM2::
	msgbox SilphCo_6F_Text_TargetedSilphForOurMonProducts_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_6F_EventScript_WorkerM3)
SilphCo_6F_EventScript_WorkerM3::
	msgbox SilphCo_6F_Text_RocketsTookOverBuilding_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_6F_EventScript_WorkerF2)
SilphCo_6F_EventScript_WorkerF2::
	msgbox SilphCo_6F_Text_RocketsTryingToConquerWorld_Placeholder, MSGBOX_NPC
	end

SilphCo_6F_EventScript_Taylor::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_TAYLOR, SilphCo_6F_Text_TaylorIntro, SilphCo_6F_Text_TaylorDefeat
	msgbox SilphCo_6F_Text_TaylorPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_6F_EventScript_ItemHPUp::
	finditem ITEM_HP_UP
	end

SilphCo_6F_EventScript_ItemXSpecial::
	finditem ITEM_X_SPECIAL
	end

SilphCo_6F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_31, SilphCo_6F_Text_Grunt2Intro, SilphCo_6F_Text_Grunt2Defeat
	msgbox SilphCo_6F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_6F_EventScript_Door)
SilphCo_6F_EventScript_Door::
	msgbox SilphCo_6F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_6F_EventScript_FloorSign::
	msgbox SilphCo_6F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_6F_Text_Grunt1Intro:
	.string "I am one of the four ROCKET\n"
	.string "BROTHERS!$"

SilphCo_6F_Text_Grunt1Defeat:
	.string "Flame out!$"

SilphCo_6F_Text_Grunt1PostBattle:
	.string "No matter!\n"
	.string "My brothers will avenge me!$"

SilphCo_6F_Text_HelpMePlease_Placeholder:
	.string "Oh dear, oh dear.\n"
	.string "Help me, please!$"

SilphCo_6F_Text_ThatManIsSuchACoward_Placeholder:
	.string "That man next to me…\n"
	.string "He's such a coward!$"

SilphCo_6F_Text_TargetedSilphForOurMonProducts_Placeholder:
	.string "They must have targeted SILPH for\n"
	.string "our POKéMON products.$"

SilphCo_6F_Text_RocketsTookOverBuilding_Placeholder:
	.string "The ROCKETS came and took over\n"
	.string "the building!$"

SilphCo_6F_Text_RocketsTryingToConquerWorld_Placeholder:
	.string "TEAM ROCKET is trying to conquer\n"
	.string "the world with POKéMON.$"

SilphCo_6F_Text_TaylorIntro:
	.string "That rotten PRESIDENT!\p"
	.string "Serves him right for shipping me\n"
	.string "off to the TIKSI BRANCH!\p"
	.string "That's why TEAM ROCKET came after\n"
	.string "us, I'm sure of it!$"

SilphCo_6F_Text_TaylorDefeat:
	.string "Shoot!$"

SilphCo_6F_Text_TaylorPostBattle:
	.string "TIKSI BRANCH?\n"
	.string "It's in Russian no-man's-land!$"

SilphCo_6F_Text_Grunt2Intro:
	.string "You dare betray TEAM ROCKET?$"

SilphCo_6F_Text_Grunt2Defeat:
	.string "You traitor!$"

SilphCo_6F_Text_Grunt2PostBattle:
	.string "If you stand for justice, you\n"
	.string "betray us bad guys!$"

SilphCo_6F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_6F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "6F$"
@ END ditto:import_frlg_events
