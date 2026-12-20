Route21_TidalIsle_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route21_TidalIsle_OnTransition
	.byte 0

@ Coming out of Tidal Hollow here means the player has crossed from Hoenn into Kanto by sea.
@ The first arrival also makes the player's house in Pallet Town the respawn point, so a
@ blackout before any Kanto POKéMON CENTER is used wakes them at home, as in FireRed. Every
@ Kanto center sets its own respawn on entry, replacing it. Later visits leave the respawn
@ alone (the flag is already set).
Route21_TidalIsle_OnTransition:
	call_if_unset FLAG_DITTO_SEA_LINK_VISITED, Route21_TidalIsle_EventScript_SetHomeRespawn
	setflag FLAG_DITTO_SEA_LINK_VISITED
	end

Route21_TidalIsle_EventScript_SetHomeRespawn::
	setrespawn HEAL_LOCATION_PALLET_TOWN_PLAYERS_HOUSE
	return

Route21_TidalIsle_EventScript_Sign::
	msgbox Route21_TidalIsle_Text_Sign, MSGBOX_SIGN
	end

Route21_TidalIsle_Text_Sign:
	.string "TIDAL HOLLOW\n"
	.string "Sea passage to the HOENN region$"
