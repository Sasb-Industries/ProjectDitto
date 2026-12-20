@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for IndigoPlateau_PokemonCenter_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE CableClub_OnFrame; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE CableClub_OnWarp; MAP_SCRIPT_ON_LOAD CableClub_OnLoad; MAP_SCRIPT_ON_TRANSITION CableClub_OnTransition

IndigoPlateau_PokemonCenter_2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (link or Union Room: special CloseLink; FireRed Common_EventScript_UnionRoomAttendant)
IndigoPlateau_PokemonCenter_2F_Common_EventScript_UnionRoomAttendant::
	msgbox IndigoPlateau_PokemonCenter_2F_CableClub_Text_WelcomeUnionRoomEnter_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on a story flag: goto_if_unset; FireRed Common_EventScript_WirelessClubAttendant)
IndigoPlateau_PokemonCenter_2F_Common_EventScript_WirelessClubAttendant::
	msgbox IndigoPlateau_PokemonCenter_2F_CableClub_Text_AskAboutLinking_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (link or Union Room: special CloseLink; FireRed Common_EventScript_DirectCornerAttendant)
IndigoPlateau_PokemonCenter_2F_Common_EventScript_DirectCornerAttendant::
	msgbox IndigoPlateau_PokemonCenter_2F_CableClub_Text_WelcomeWhichDirectCornerRoom_Placeholder, MSGBOX_NPC
	end

IndigoPlateau_PokemonCenter_2F_CableClub_Text_WelcomeUnionRoomEnter_Placeholder:
	.string "Welcome to the POKéMON WIRELESS\n"
	.string "CLUB UNION ROOM.$"

IndigoPlateau_PokemonCenter_2F_CableClub_Text_AskAboutLinking_Placeholder:
	.string "Hello, {PLAYER}!$"

IndigoPlateau_PokemonCenter_2F_CableClub_Text_WelcomeWhichDirectCornerRoom_Placeholder:
	.string "Welcome to the POKéMON WIRELESS\n"
	.string "CLUB DIRECT CORNER.$"
@ END ditto:import_frlg_events
