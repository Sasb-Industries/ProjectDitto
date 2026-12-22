@ The bedroom PC: FireRed opens straight into the player's PC (item storage, mailbox).
@ The screen-flicker effect is not ported: the Kanto PC tile is not Hoenn's.
PalletTown_PlayersHouse_2F_EventScript_PC::
	lockall
	playse SE_PC_ON
	msgbox PalletTown_PlayersHouse_2F_Text_PlayerBootedUpPC
	playse SE_PC_LOGIN
	special PlayerPC
	playse SE_PC_OFF
	releaseall
	end

PalletTown_PlayersHouse_2F_Text_PlayerBootedUpPC:
	.string "{PLAYER} booted up the PC.$"

PalletTown_PlayersHouse_2F_EventScript_Bed::
	goto DittoBed_EventScript_Bed
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PalletTown_PlayersHouse_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION PalletTown_PlayersHouse_2F_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PalletTown_PlayersHouse_2F_OnWarp

PalletTown_PlayersHouse_2F_MapScripts::
	.byte 0

PalletTown_PlayersHouse_2F_EventScript_NES::
	msgbox PalletTown_PlayersHouse_2F_Text_PlayedWithNES, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_EventScript_Sign::
	msgbox PalletTown_PlayersHouse_2F_Text_PressLRForHelp, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_Text_PlayedWithNES:
	.string "{PLAYER} played with the NES.\p"
	.string "…Okay!\n"
	.string "It's time to go!$"

PalletTown_PlayersHouse_2F_Text_PressLRForHelp:
	.string "It's a posted notice…\p"
	.string "If you're confused, ask for HELP!\n"
	.string "Press the L or R Button!$"
@ END ditto:import_frlg_events
