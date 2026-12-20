@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonTower_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (17, 5) VAR_MAP_SCENE_POKEMON_TOWER_2F == 0 -> PokemonTower_2F_EventScript_RivalTriggerRight
@ FireRed trigger not placed: (16, 6) VAR_MAP_SCENE_POKEMON_TOWER_2F == 0 -> PokemonTower_2F_EventScript_RivalTriggerDown

PokemonTower_2F_MapScripts::
	.byte 0

PokemonTower_2F_EventScript_Channeler::
	msgbox PokemonTower_2F_Text_SilphScopeCouldUnmaskGhosts, MSGBOX_NPC
	end

PokemonTower_2F_Text_SilphScopeCouldUnmaskGhosts:
	.string "Even we could not identify the\n"
	.string "wayward ghosts.\p"
	.string "A SILPH SCOPE might be able to\n"
	.string "unmask them.$"
@ END ditto:import_frlg_events
