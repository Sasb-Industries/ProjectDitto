@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_10F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_10F_OnLoad

SilphCo_10F_MapScripts::
	.byte 0

SilphCo_10F_EventScript_Travis::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_TRAVIS, SilphCo_10F_Text_TravisIntro, SilphCo_10F_Text_TravisDefeat
	msgbox SilphCo_10F_Text_TravisPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_ge; FireRed SilphCo_10F_EventScript_WorkerF)
SilphCo_10F_EventScript_WorkerF::
	msgbox SilphCo_10F_Text_WaaaImScared_Placeholder, MSGBOX_NPC
	end

SilphCo_10F_EventScript_Grunt::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_39, SilphCo_10F_Text_GruntIntro, SilphCo_10F_Text_GruntDefeat
	msgbox SilphCo_10F_Text_GruntPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_10F_EventScript_ItemCarbos::
	finditem ITEM_CARBOS
	end

SilphCo_10F_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end

SilphCo_10F_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed SilphCo_10F_EventScript_Door)
SilphCo_10F_EventScript_Door::
	msgbox SilphCo_10F_Text_TheDoorIsOpen_Placeholder, MSGBOX_SIGN
	end

SilphCo_10F_EventScript_FloorSign::
	msgbox SilphCo_10F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_10F_Text_TravisIntro:
	.string "Enough of your silly games!$"

SilphCo_10F_Text_TravisDefeat:
	.string "No continues left!$"

SilphCo_10F_Text_TravisPostBattle:
	.string "Are you satisfied with beating me?\n"
	.string "Then go on home!$"

SilphCo_10F_Text_WaaaImScared_Placeholder:
	.string "Waaaaa!\n"
	.string "I'm scared!$"

SilphCo_10F_Text_GruntIntro:
	.string "Welcome to 10F!\n"
	.string "So good of you to join me!$"

SilphCo_10F_Text_GruntDefeat:
	.string "I'm stunned!$"

SilphCo_10F_Text_GruntPostBattle:
	.string "Nice try, but the boardroom is up\n"
	.string "one more floor.$"

SilphCo_10F_Text_TheDoorIsOpen_Placeholder:
	.string "The door is open…$"

SilphCo_10F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "10F$"
@ END ditto:import_frlg_events
