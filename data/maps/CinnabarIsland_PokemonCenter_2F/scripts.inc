@ Project Ditto: no link service here (design.md, open question on link features).
CinnabarIsland_PokemonCenter_2F_Common_EventScript_UnionRoomAttendant::
	msgbox DittoLink_Text_UnionRoom, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_2F_Common_EventScript_WirelessClubAttendant::
	msgbox DittoLink_Text_Wireless, MSGBOX_NPC
	end

CinnabarIsland_PokemonCenter_2F_Common_EventScript_DirectCornerAttendant::
	msgbox DittoLink_Text_DirectCorner, MSGBOX_NPC
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonCenter_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE CableClub_OnFrame; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE CableClub_OnWarp; MAP_SCRIPT_ON_LOAD CableClub_OnLoad; MAP_SCRIPT_ON_TRANSITION CableClub_OnTransition

CinnabarIsland_PokemonCenter_2F_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
