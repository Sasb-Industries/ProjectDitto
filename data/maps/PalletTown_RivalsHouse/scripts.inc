@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PalletTown_RivalsHouse, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION PalletTown_RivalsHouse_OnTransition

PalletTown_RivalsHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (party menu service: special ChoosePartyMon; FireRed PalletTown_RivalsHouse_EventScript_Daisy)
PalletTown_RivalsHouse_EventScript_Daisy::
	msgbox PalletTown_RivalsHouse_Text_HiBrothersAtLab_Placeholder, MSGBOX_NPC
	end

PalletTown_RivalsHouse_EventScript_TownMap::
	msgbox PalletTown_RivalsHouse_Text_ItsBigMapOfKanto, MSGBOX_NPC
	end

PalletTown_RivalsHouse_EventScript_Bookshelf::
	msgbox PalletTown_RivalsHouse_Text_ShelvesCrammedFullOfBooks, MSGBOX_SIGN
	end

PalletTown_RivalsHouse_EventScript_Picture::
	msgbox PalletTown_RivalsHouse_Text_LovelyAndSweetClefairy, MSGBOX_SIGN
	end

PalletTown_RivalsHouse_Text_HiBrothersAtLab_Placeholder:
	.string "DAISY: Hi, {PLAYER}!$"

PalletTown_RivalsHouse_Text_ItsBigMapOfKanto:
	.string "It's a big map of the KANTO region.\n"
	.string "Now this would be useful!$"

PalletTown_RivalsHouse_Text_ShelvesCrammedFullOfBooks:
	.string "The shelves are crammed full of\n"
	.string "books on POKéMON.$"

PalletTown_RivalsHouse_Text_LovelyAndSweetClefairy:
	.string "“The lovely and sweet\n"
	.string "CLEFAIRY”$"
@ END ditto:import_frlg_events
