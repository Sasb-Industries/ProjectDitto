@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PalletTown_PlayersHouse_1F, translated by tools/ditto/import_frlg_events.py.

PalletTown_PlayersHouse_1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (heals the party: special HealPlayerParty; FireRed PalletTown_PlayersHouse_1F_EventScript_Mom)
PalletTown_PlayersHouse_1F_EventScript_Mom::
	msgbox PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_eq; FireRed PalletTown_PlayersHouse_1F_EventScript_TV)
PalletTown_PlayersHouse_1F_EventScript_TV::
	msgbox PalletTown_PlayersHouse_1F_Text_OopsWrongSide_Placeholder, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest_Placeholder:
	.string "MOM: {PLAYER}!\n"
	.string "You should take a quick rest.$"

PalletTown_PlayersHouse_1F_Text_OopsWrongSide_Placeholder:
	.string "Oops, wrong side…$"
@ END ditto:import_frlg_events
