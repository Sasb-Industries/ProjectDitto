@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_LoreleisRoom, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PokemonLeague_LoreleisRoom_OnResume; MAP_SCRIPT_ON_LOAD PokemonLeague_LoreleisRoom_OnLoad; MAP_SCRIPT_ON_TRANSITION PokemonLeague_LoreleisRoom_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_LoreleisRoom_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_LoreleisRoom_OnFrame

PokemonLeague_LoreleisRoom_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on FLAG_DEFEATED_LORELEI; FireRed PokemonLeague_LoreleisRoom_EventScript_Lorelei)
PokemonLeague_LoreleisRoom_EventScript_Lorelei::
	msgbox PokemonLeague_LoreleisRoom_Text_PostBattle_Placeholder, MSGBOX_NPC
	end

PokemonLeague_LoreleisRoom_Text_PostBattle_Placeholder:
	.string "You're better than I thought.\n"
	.string "Go on ahead.$"
@ END ditto:import_frlg_events
