
@ The sign lady: FireRed's scene assumed a new TRAINER and a move aside; she now says her
@ lines where she is. The TRAINER TIPS sign is FireRed's.
PalletTown_EventScript_SignLady::
	lock
	faceplayer
	msgbox PalletTown_Text_SignHmm, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PalletTown_Text_SignOhLook, MSGBOX_DEFAULT
	msgbox PalletTown_Text_SignsAreUseful, MSGBOX_DEFAULT
	release
	end

PalletTown_EventScript_TrainerTips::
	msgbox PalletTown_Text_TrainerTips, MSGBOX_SIGN
	end

PalletTown_Text_SignHmm:
	.string "Hmm…\n"
	.string "Is that right…$"

PalletTown_Text_SignOhLook:
	.string "Oh!\n"
	.string "Look, look!$"

PalletTown_Text_SignsAreUseful:
	.string "Signs are useful, aren't they?$"

PalletTown_Text_TrainerTips:
	.string "TRAINER TIPS\p"
	.string "Press START to open the MENU!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PalletTown, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION PalletTown_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE PalletTown_OnFrame
@ FireRed trigger not placed: (12, 1) VAR_MAP_SCENE_PALLET_TOWN_OAK == 0 -> PalletTown_EventScript_OakTriggerLeft
@ FireRed trigger not placed: (13, 1) VAR_MAP_SCENE_PALLET_TOWN_OAK == 0 -> PalletTown_EventScript_OakTriggerRight
@ FireRed trigger not placed: (13, 2) VAR_TEMP_2 == 1 -> PalletTown_EventScript_SignLadyTrigger

PalletTown_MapScripts::
	.byte 0

PalletTown_EventScript_FatMan::
	msgbox PalletTown_Text_CanStoreItemsAndMonsInPC, MSGBOX_NPC
	end

PalletTown_EventScript_OaksLabSign::
	lockall
	msgbox PalletTown_Text_OakPokemonResearchLab
	releaseall
	end

PalletTown_EventScript_PlayersHouseSign::
	msgbox PalletTown_Text_PlayersHouse, MSGBOX_SIGN
	end

PalletTown_EventScript_RivalsHouseSign::
	msgbox PalletTown_Text_RivalsHouse, MSGBOX_SIGN
	end

PalletTown_EventScript_TownSign::
	msgbox PalletTown_Text_TownSign, MSGBOX_SIGN
	end

PalletTown_Text_CanStoreItemsAndMonsInPC:
	.string "Technology is incredible!\p"
	.string "You can now store and recall items\n"
	.string "and POKéMON as data via PC.$"

PalletTown_Text_OakPokemonResearchLab:
	.string "OAK POKéMON RESEARCH LAB$"

PalletTown_Text_PlayersHouse:
	.string "{PLAYER}'s house$"

PalletTown_Text_RivalsHouse:
	.string "{KANTO_RIVAL}'s house$"

PalletTown_Text_TownSign:
	.string "PALLET TOWN\n"
	.string "Shades of your journey await!$"
@ END ditto:import_frlg_events
