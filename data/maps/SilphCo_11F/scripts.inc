@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_11F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_11F_OnLoad
@ FireRed trigger not placed: (5, 15) VAR_MAP_SCENE_SILPH_CO_11F == 0 -> SilphCo_11F_EventScript_GiovanniTriggerLeft
@ FireRed trigger not placed: (6, 15) VAR_MAP_SCENE_SILPH_CO_11F == 0 -> SilphCo_11F_EventScript_GiovanniTriggerRight

SilphCo_11F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed SilphCo_11F_EventScript_President)
SilphCo_11F_EventScript_President::
	msgbox SilphCo_11F_Text_ThatsOurSecretPrototype_Placeholder, MSGBOX_NPC
	end

SilphCo_11F_EventScript_Secretary::
	msgbox SilphCo_11F_Text_ThanksForRescuingUs, MSGBOX_NPC
	end

SilphCo_11F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_40, SilphCo_11F_Text_Grunt1Intro, SilphCo_11F_Text_Grunt1Defeat
	msgbox SilphCo_11F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_11F_EventScript_ItemZinc::
	finditem ITEM_ZINC
	end

SilphCo_11F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_41, SilphCo_11F_Text_Grunt2Intro, SilphCo_11F_Text_Grunt2Defeat
	msgbox SilphCo_11F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_11F_EventScript_Door)
SilphCo_11F_EventScript_Door::
	msgbox SilphCo_11F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_11F_EventScript_FloorSign::
	msgbox SilphCo_11F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_11F_Text_ThatsOurSecretPrototype_Placeholder:
	.string "PRESIDENT: You can't buy that\n"
	.string "anywhere.$"

SilphCo_11F_Text_ThanksForRescuingUs:
	.string "SECRETARY: Thank you for rescuing\n"
	.string "all of us.\p"
	.string "We, from the PRESIDENT down,\n"
	.string "are indebted to you.$"

SilphCo_11F_Text_Grunt1Intro:
	.string "Halt! Do you have an appointment\n"
	.string "with my BOSS?$"

SilphCo_11F_Text_Grunt1Defeat:
	.string "Gaah!\n"
	.string "Demolished!$"

SilphCo_11F_Text_Grunt1PostBattle:
	.string "Watch your step…\n"
	.string "My BOSS likes his POKéMON tough!$"

SilphCo_11F_Text_Grunt2Intro:
	.string "Stop right there!\n"
	.string "Don't you move!$"

SilphCo_11F_Text_Grunt2Defeat:
	.string "Don't…\n"
	.string "Please!$"

SilphCo_11F_Text_Grunt2PostBattle:
	.string "So, you want to see my BOSS?$"

SilphCo_11F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_11F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "11F$"
@ END ditto:import_frlg_events
