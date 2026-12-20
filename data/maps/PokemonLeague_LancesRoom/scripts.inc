@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_LancesRoom, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PokemonLeague_LancesRoom_OnResume; MAP_SCRIPT_ON_LOAD PokemonLeague_LancesRoom_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_LancesRoom_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_LancesRoom_OnFrame

PokemonLeague_LancesRoom_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on FLAG_DEFEATED_LANCE; FireRed PokemonLeague_LancesRoom_EventScript_Lance)
PokemonLeague_LancesRoom_EventScript_Lance::
	msgbox PokemonLeague_LancesRoom_Text_PostBattle_Placeholder, MSGBOX_NPC
	end

PokemonLeague_LancesRoom_Text_PostBattle_Placeholder:
	.string "I still can't believe my dragons\n"
	.string "lost to you, {PLAYER}.$"
@ END ditto:import_frlg_events
