@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_9F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_9F_OnLoad

SilphCo_9F_MapScripts::
	.byte 0

SilphCo_9F_EventScript_Ed::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_ED, SilphCo_9F_Text_EdIntro, SilphCo_9F_Text_EdDefeat
	msgbox SilphCo_9F_Text_EdPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_9F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_38, SilphCo_9F_Text_Grunt2Intro, SilphCo_9F_Text_Grunt2Defeat
	msgbox SilphCo_9F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (heals the party: special HealPlayerParty; FireRed SilphCo_9F_EventScript_HealWoman)
SilphCo_9F_EventScript_HealWoman::
	msgbox SilphCo_9F_Text_YouShouldTakeQuickNap_Placeholder, MSGBOX_NPC
	end

SilphCo_9F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_37, SilphCo_9F_Text_Grunt1Intro, SilphCo_9F_Text_Grunt1Defeat
	msgbox SilphCo_9F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_9F_EventScript_Door1)
SilphCo_9F_EventScript_Door1::
	msgbox SilphCo_9F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_9F_EventScript_Door2)
SilphCo_9F_EventScript_Door2::
	msgbox SilphCo_9F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_9F_EventScript_Door3)
SilphCo_9F_EventScript_Door3::
	msgbox SilphCo_9F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_9F_EventScript_Door4)
SilphCo_9F_EventScript_Door4::
	msgbox SilphCo_9F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_9F_EventScript_FloorSign::
	msgbox SilphCo_9F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_9F_Text_EdIntro:
	.string "Your POKéMON have weak points!\n"
	.string "I can nail them!$"

SilphCo_9F_Text_EdDefeat:
	.string "You hammered me!$"

SilphCo_9F_Text_EdPostBattle:
	.string "Exploiting weak spots does work.\n"
	.string "Think about type advantages.$"

SilphCo_9F_Text_Grunt2Intro:
	.string "I am one of the four ROCKET\n"
	.string "BROTHERS!$"

SilphCo_9F_Text_Grunt2Defeat:
	.string "Warg!\n"
	.string "Brothers, I lost!$"

SilphCo_9F_Text_Grunt2PostBattle:
	.string "My brothers will avenge me!$"

SilphCo_9F_Text_YouShouldTakeQuickNap_Placeholder:
	.string "You look tired.\n"
	.string "You should take a quick nap.$"

SilphCo_9F_Text_Grunt1Intro:
	.string "Your POKéMON seem to adore you,\n"
	.string "kid!$"

SilphCo_9F_Text_Grunt1Defeat:
	.string "Ghaaah!$"

SilphCo_9F_Text_Grunt1PostBattle:
	.string "If I had started as a TRAINER at\n"
	.string "your age…$"

SilphCo_9F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_9F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "9F$"
@ END ditto:import_frlg_events
