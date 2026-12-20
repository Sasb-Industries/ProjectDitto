@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_3F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_3F_OnLoad

SilphCo_3F_MapScripts::
	.byte 0

SilphCo_3F_EventScript_Grunt::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_25, SilphCo_3F_Text_GruntIntro, SilphCo_3F_Text_GruntDefeat
	msgbox SilphCo_3F_Text_GruntPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_3F_EventScript_WorkerM)
SilphCo_3F_EventScript_WorkerM::
	msgbox SilphCo_3F_Text_WhatAmIToDo_Placeholder, MSGBOX_NPC
	end

SilphCo_3F_EventScript_Jose::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_JOSE, SilphCo_3F_Text_JoseIntro, SilphCo_3F_Text_JoseDefeat
	msgbox SilphCo_3F_Text_JosePostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_3F_EventScript_ItemHyperPotion::
	finditem ITEM_HYPER_POTION
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_3F_EventScript_Door1)
SilphCo_3F_EventScript_Door1::
	msgbox SilphCo_3F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_3F_EventScript_Door2)
SilphCo_3F_EventScript_Door2::
	msgbox SilphCo_3F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_3F_EventScript_FloorSign::
	msgbox SilphCo_3F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_3F_Text_GruntIntro:
	.string "Quit messing with us, kid!$"

SilphCo_3F_Text_GruntDefeat:
	.string "I give up!$"

SilphCo_3F_Text_GruntPostBattle:
	.string "A hint? You can open doors with\n"
	.string "a CARD KEY!$"

SilphCo_3F_Text_WhatAmIToDo_Placeholder:
	.string "I work for SILPH CO.\n"
	.string "What am I to do?$"

SilphCo_3F_Text_JoseIntro:
	.string "I support TEAM ROCKET more than\n"
	.string "I support SILPH CO.!$"

SilphCo_3F_Text_JoseDefeat:
	.string "You really got me!$"

SilphCo_3F_Text_JosePostBattle:
	.string "Humph…\p"
	.string "TEAM ROCKET said that if I helped\n"
	.string "them, they'd let me study POKéMON.$"

SilphCo_3F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_3F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "3F$"
@ END ditto:import_frlg_events
