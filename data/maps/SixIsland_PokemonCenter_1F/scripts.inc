@ Project Ditto: hand-scripted from FireRed: the rival's goodbye, once (it also ends the Four Island one).
SixIsland_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SixIsland_PokemonCenter_1F_OnFrame
	.byte 0

SixIsland_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_KANTO_SIX_ISLAND
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_KANTO_STORY_SIX_ISLAND_RIVAL, SixIsland_PokemonCenter_1F_EventScript_TransitionEnd
	clearflag FLAG_KANTO_HIDE_SIX_ISLAND_POKECENTER_RIVAL
	setvar VAR_TEMP_1, 0
SixIsland_PokemonCenter_1F_EventScript_TransitionEnd::
	end

SixIsland_PokemonCenter_1F_OnFrame::
	map_script_2 VAR_TEMP_1, 0, SixIsland_PokemonCenter_1F_EventScript_RivalScene
	.2byte 0

SixIsland_PokemonCenter_1F_EventScript_RivalScene::
	lockall
	applymovement LOCALID_SIX_ISLAND_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	applymovement LOCALID_SIX_ISLAND_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SIX_ISLAND_RIVAL, Common_Movement_Delay48
	waitmovement 0
	delay 25
	applymovement LOCALID_SIX_ISLAND_RIVAL, SixIsland_PokemonCenter_1F_Movement_RivalApproach
	waitmovement 0
	msgbox SixIsland_PokemonCenter_1F_Text_RivalImpossibleToGetAllMonsAroundHere
	closemessage
	applymovement LOCALID_PLAYER, SixIsland_PokemonCenter_1F_Movement_PlayerWatchRivalExit
	applymovement LOCALID_SIX_ISLAND_RIVAL, SixIsland_PokemonCenter_1F_Movement_RivalExit
	waitmovement 0
	fadedefaultbgm
	playse SE_EXIT
	delay 35
	removeobject LOCALID_SIX_ISLAND_RIVAL
	setflag FLAG_KANTO_STORY_SIX_ISLAND_RIVAL
	setflag FLAG_KANTO_STORY_FOUR_ISLAND_RIVAL
	setvar VAR_TEMP_1, 1
	releaseall
	end

SixIsland_PokemonCenter_1F_Movement_RivalApproach:
	walk_right
	walk_right
	walk_down
	walk_down
	step_end

SixIsland_PokemonCenter_1F_Text_RivalImpossibleToGetAllMonsAroundHere:
    .string "{KANTO_RIVAL}: Hey, {PLAYER}!\n"
    .string "How's your POKéDEX filling up?\p"
    .string "It looks like it's impossible to get\n"
    .string "all the POKéMON by hanging around\l"
    .string "just these parts.\p"
    .string "Maybe there are POKéMON we don't\n"
    .string "know about somewhere far away…\p"
    .string "… … …  … … …  … … …\p"
    .string "Well, if I can't do it, there's no\n"
    .string "way for you to get it done.\p"
    .string "I'm not going to get all desperate\n"
    .string "over this.\p"
    .string "I'll keep collecting POKéMON at my\n"
    .string "own pace while I train them.\p"
    .string "That's what I'll do.\n"
    .string "So there's no point staying here.\l"
    .string "I may as well leave for home.\p"
    .string "That's that, then!\n"
    .string "Smell ya later!$"

SixIsland_PokemonCenter_1F_Movement_PlayerWatchRivalExit:
	walk_left
	walk_in_place_faster_right
	step_end

SixIsland_PokemonCenter_1F_Movement_RivalExit:
	delay_16
	delay_4
	walk_down
	step_end

@ Project Ditto: hand-written so the line fits this game.
SixIsland_PokemonCenter_1F_EventScript_OldMan::
	msgbox SixIsland_PokemonCenter_1F_Text_NoTradeNeeded, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
SixIsland_PokemonCenter_1F_Text_NoTradeNeeded:
	.string "You have heard of POKéMON that\n"
	.string "evolve only upon trading, yes?\p"
	.string "Here, they need no trade at all.\p"
	.string "For some, use the item on them that\n"
	.string "they would have held.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SixIsland_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SixIsland_PokemonCenter_1F_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE SixIsland_PokemonCenter_1F_OnFrame

SixIsland_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_SIX_ISLAND_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SixIsland_PokemonCenter_1F_EventScript_Hiker::
	msgbox SixIsland_PokemonCenter_1F_Text_SomethingHiddenOnThisIsland, MSGBOX_NPC
	end

SixIsland_PokemonCenter_1F_Text_SomethingHiddenOnThisIsland:
	.string "For ten years, I've searched for\n"
	.string "RUINS.\p"
	.string "No, make that twenty years.\p"
	.string "I get this feeling that there's\n"
	.string "something hidden on this island.$"
@ END ditto:import_frlg_events
