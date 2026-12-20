@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_4F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_4F_OnLoad

SilphCo_4F_MapScripts::
	.byte 0

SilphCo_4F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_27, SilphCo_4F_Text_Grunt2Intro, SilphCo_4F_Text_Grunt2Defeat
	msgbox SilphCo_4F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_4F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_26, SilphCo_4F_Text_Grunt1Intro, SilphCo_4F_Text_Grunt1Defeat
	msgbox SilphCo_4F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_4F_EventScript_Rodney::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_RODNEY, SilphCo_4F_Text_RodneyIntro, SilphCo_4F_Text_RodneyDefeat
	msgbox SilphCo_4F_Text_RodneyPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_4F_EventScript_WorkerM)
SilphCo_4F_EventScript_WorkerM::
	msgbox SilphCo_4F_Text_CantYouSeeImHiding_Placeholder, MSGBOX_NPC
	end

SilphCo_4F_EventScript_ItemMaxRevive::
	finditem ITEM_MAX_REVIVE
	end

SilphCo_4F_EventScript_ItemEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	end

SilphCo_4F_EventScript_ItemFullHeal::
	finditem ITEM_FULL_HEAL
	end

SilphCo_4F_EventScript_ItemTM41::
	finditem ITEM_TM41
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_4F_EventScript_Door1)
SilphCo_4F_EventScript_Door1::
	msgbox SilphCo_4F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_4F_EventScript_Door2)
SilphCo_4F_EventScript_Door2::
	msgbox SilphCo_4F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_4F_EventScript_FloorSign::
	msgbox SilphCo_4F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_4F_Text_Grunt2Intro:
	.string "Intruder spotted!$"

SilphCo_4F_Text_Grunt2Defeat:
	.string "Who are you?$"

SilphCo_4F_Text_Grunt2PostBattle:
	.string "I better tell the BOSS on 11F!$"

SilphCo_4F_Text_Grunt1Intro:
	.string "TEAM ROCKET has taken control\n"
	.string "of SILPH CO.!$"

SilphCo_4F_Text_Grunt1Defeat:
	.string "Arrgh!$"

SilphCo_4F_Text_Grunt1PostBattle:
	.string "Fwahahaha!\n"
	.string "My BOSS has been after this place!$"

SilphCo_4F_Text_RodneyIntro:
	.string "My POKéMON is my loyal servant.$"

SilphCo_4F_Text_RodneyDefeat:
	.string "Darn!\n"
	.string "You weak POKéMON!$"

SilphCo_4F_Text_RodneyPostBattle:
	.string "The doors are electronically\n"
	.string "locked.\p"
	.string "It takes a CARD KEY to open the\n"
	.string "doors here.$"

SilphCo_4F_Text_CantYouSeeImHiding_Placeholder:
	.string "Sssh!\n"
	.string "Can't you see I'm hiding?$"

SilphCo_4F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_4F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "4F$"
@ END ditto:import_frlg_events
