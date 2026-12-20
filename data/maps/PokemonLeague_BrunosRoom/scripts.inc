@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_BrunosRoom, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PokemonLeague_BrunosRoom_OnResume; MAP_SCRIPT_ON_LOAD PokemonLeague_BrunosRoom_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_BrunosRoom_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_BrunosRoom_OnFrame

PokemonLeague_BrunosRoom_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on FLAG_DEFEATED_BRUNO; FireRed PokemonLeague_BrunosRoom_EventScript_Bruno)
PokemonLeague_BrunosRoom_EventScript_Bruno::
	msgbox PokemonLeague_BrunosRoom_Text_PostBattle_Placeholder, MSGBOX_NPC
	end

PokemonLeague_BrunosRoom_Text_PostBattle_Placeholder:
	.string "My job is done.\n"
	.string "Go face your next challenge.$"
@ END ditto:import_frlg_events
