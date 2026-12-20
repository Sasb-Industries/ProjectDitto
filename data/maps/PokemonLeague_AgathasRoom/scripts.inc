@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_AgathasRoom, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PokemonLeague_AgathasRoom_OnResume; MAP_SCRIPT_ON_LOAD PokemonLeague_AgathasRoom_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_AgathasRoom_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_AgathasRoom_OnFrame

PokemonLeague_AgathasRoom_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on FLAG_DEFEATED_AGATHA; FireRed PokemonLeague_AgathasRoom_EventScript_Agatha)
PokemonLeague_AgathasRoom_EventScript_Agatha::
	msgbox PokemonLeague_AgathasRoom_Text_PostBattle_Placeholder, MSGBOX_NPC
	end

PokemonLeague_AgathasRoom_Text_PostBattle_Placeholder:
	.string "You win!$"
@ END ditto:import_frlg_events
