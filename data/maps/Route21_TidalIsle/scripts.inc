Route21_TidalIsle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route21_TidalIsle_OnTransition
	.byte 0

@ Coming out of Tidal Hollow here means the player has crossed from Hoenn into Kanto by sea.
Route21_TidalIsle_OnTransition:
	setflag FLAG_DITTO_SEA_LINK_VISITED
	end

Route21_TidalIsle_EventScript_Sign::
	msgbox Route21_TidalIsle_Text_Sign, MSGBOX_SIGN
	end

Route21_TidalIsle_Text_Sign:
	.string "TIDAL HOLLOW\n"
	.string "Sea passage to the HOENN region$"
