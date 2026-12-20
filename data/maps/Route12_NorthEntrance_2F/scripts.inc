@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route12_NorthEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route12_NorthEntrance_2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed Route12_NorthEntrance_2F_EventScript_Lass)
Route12_NorthEntrance_2F_EventScript_Lass::
	msgbox Route12_NorthEntrance_2F_Text_ExplainTM27_Placeholder, MSGBOX_NPC
	end

Route12_NorthEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route12_NorthEntrance_2F_Text_TheresManFishing, MSGBOX_SIGN
	end

Route12_NorthEntrance_2F_EventScript_RightBinoculars::
	msgbox Route12_NorthEntrance_2F_Text_ItsPokemonTower, MSGBOX_SIGN
	end

Route12_NorthEntrance_2F_Text_ExplainTM27_Placeholder:
	.string "TM27 is a move called RETURN…$"

Route12_NorthEntrance_2F_Text_TheresManFishing:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "There's a man fishing!$"

Route12_NorthEntrance_2F_Text_ItsPokemonTower:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "It's POKéMON TOWER!$"
@ END ditto:import_frlg_events
