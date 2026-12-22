@ Project Ditto: the cable counter works; the wireless ones are closed.
CinnabarIsland_PokemonCenter_2F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CableClub_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CableClub_OnWarp
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad
	.byte 0

CinnabarIsland_PokemonCenter_2F_Common_EventScript_UnionRoomAttendant::
	msgbox DittoLink_Text_UnionRoom, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_2F_Common_EventScript_WirelessClubAttendant::
	msgbox DittoLink_Text_Wireless, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_2F_Common_EventScript_DirectCornerAttendant::
	call CableClub_EventScript_DirectCornerAttendant
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonCenter_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE CableClub_OnFrame; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE CableClub_OnWarp; MAP_SCRIPT_ON_LOAD CableClub_OnLoad; MAP_SCRIPT_ON_TRANSITION CableClub_OnTransition
@ END ditto:import_frlg_events
