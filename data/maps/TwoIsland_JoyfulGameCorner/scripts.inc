@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TwoIsland_JoyfulGameCorner, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION TwoIsland_JoyfulGameCorner_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE TwoIsland_JoyfulGameCorner_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE TwoIsland_JoyfulGameCorner_OnFrame; MAP_SCRIPT_ON_LOAD CableClub_OnLoad

TwoIsland_JoyfulGameCorner_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special HelpSystem_Disable; FireRed TwoIsland_JoyfulGameCorner_EventScript_LostellesDaddy)
TwoIsland_JoyfulGameCorner_EventScript_LostellesDaddy::
	msgbox TwoIsland_JoyfulGameCorner_Text_PleaseGoToThreeIsland_Placeholder, MSGBOX_NPC
	end

TwoIsland_JoyfulGameCorner_EventScript_Lostelle::
	lock
	faceplayer
	msgbox TwoIsland_JoyfulGameCorner_Text_PleaseShowMeYouBeingCool
	release
	end

@ Project Ditto placeholder: needs hand script (depends on a story flag: goto_if_set; FireRed TwoIsland_JoyfulGameCorner_EventScript_InfoMan)
TwoIsland_JoyfulGameCorner_EventScript_InfoMan::
	msgbox TwoIsland_JoyfulGameCorner_Text_NotRunningAnyGamesToday_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (FireRed special: special ShowPokemonJumpRecords; FireRed TwoIsland_JoyfulGameCorner_EventScript_ShowPokemonJumpRecords)
TwoIsland_JoyfulGameCorner_EventScript_ShowPokemonJumpRecords::
	end

@ Project Ditto placeholder: needs hand script (FireRed special: special ShowDodrioBerryPickingRecords; FireRed TwoIsland_JoyfulGameCorner_EventScript_ShowDodrioBerryPickingRecords)
TwoIsland_JoyfulGameCorner_EventScript_ShowDodrioBerryPickingRecords::
	end

TwoIsland_JoyfulGameCorner_Text_PleaseGoToThreeIsland_Placeholder:
	.string "Hey, but listen! I'm begging you,\n"
	.string "you have to go to THREE ISLAND.$"

TwoIsland_JoyfulGameCorner_Text_PleaseShowMeYouBeingCool:
	.string "Listen, listen!\p"
	.string "Please show me you being cool\n"
	.string "again!$"

TwoIsland_JoyfulGameCorner_Text_NotRunningAnyGamesToday_Placeholder:
	.string "I'm sorry.\n"
	.string "We're not running any games today.$"
@ END ditto:import_frlg_events
