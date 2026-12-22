@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for OneIsland_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION OneIsland_PokemonCenter_1F_OnTransition; MAP_SCRIPT_ON_LOAD OneIsland_PokemonCenter_1F_OnLoad; MAP_SCRIPT_ON_FRAME_TABLE OneIsland_PokemonCenter_1F_OnFrame
@ FireRed trigger not placed: (12, 6) VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F == 2 -> OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerTop
@ FireRed trigger not placed: (12, 7) VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F == 2 -> OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerMidTop
@ FireRed trigger not placed: (12, 8) VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F == 2 -> OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerMidBottom
@ FireRed trigger not placed: (12, 9) VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F == 2 -> OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerBottom

OneIsland_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_PokemonCenter_1F_OnTransition_Respawn
	.byte 0

OneIsland_PokemonCenter_1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_KANTO_ONE_ISLAND
	end

OneIsland_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_ONE_ISLAND_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed OneIsland_PokemonCenter_1F_EventScript_Bill)
OneIsland_PokemonCenter_1F_EventScript_Bill::
	msgbox OneIsland_PokemonCenter_1F_Text_HmmHowAboutLikeThis_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed OneIsland_PokemonCenter_1F_EventScript_Celio)
OneIsland_PokemonCenter_1F_EventScript_Celio::
	msgbox OneIsland_PokemonCenter_1F_Text_SorryForBeingPoorHost_Placeholder, MSGBOX_NPC
	end

OneIsland_PokemonCenter_1F_EventScript_LittleBoy::
	msgbox OneIsland_PokemonCenter_1F_Text_CameFromPalletDontKnowIt, MSGBOX_NPC
	end

OneIsland_PokemonCenter_1F_EventScript_Hiker::
	msgbox OneIsland_PokemonCenter_1F_Text_EnormousVolcanoOnIsland, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on FLAG_SYS_CAN_LINK_WITH_RS; FireRed OneIsland_PokemonCenter_1F_EventScript_CrushGirl)
OneIsland_PokemonCenter_1F_EventScript_CrushGirl::
	msgbox OneIsland_PokemonCenter_1F_Text_WishICouldTradeWithBoyfriend_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on FLAG_SYS_CAN_LINK_WITH_RS; FireRed OneIsland_PokemonCenter_1F_EventScript_NetworkMachine)
OneIsland_PokemonCenter_1F_EventScript_NetworkMachine::
	msgbox OneIsland_PokemonCenter_1F_Text_MachineUnderAdjustment_Placeholder, MSGBOX_SIGN
	end

OneIsland_PokemonCenter_1F_Text_HmmHowAboutLikeThis_Placeholder:
	.string "Hmm…$"

OneIsland_PokemonCenter_1F_Text_SorryForBeingPoorHost_Placeholder:
	.string "I'm sorry for taking up so much of\n"
	.string "BILL's time.$"

OneIsland_PokemonCenter_1F_Text_CameFromPalletDontKnowIt:
	.string "Oh, you're a stranger here!\n"
	.string "Hi! Where did you come from?\p"
	.string "…PALLET TOWN?\n"
	.string "I don't know it!$"

OneIsland_PokemonCenter_1F_Text_EnormousVolcanoOnIsland:
	.string "On this island, there's an enormous\n"
	.string "volcano.\p"
	.string "It hasn't erupted lately, so why\n"
	.string "not enjoy a hike?$"

OneIsland_PokemonCenter_1F_Text_WishICouldTradeWithBoyfriend_Placeholder:
	.string "I wish I could trade POKéMON with\n"
	.string "my boyfriend who lives far away…$"

OneIsland_PokemonCenter_1F_Text_MachineUnderAdjustment_Placeholder:
	.string "Network Machine\n"
	.string "Link Level 0$"
@ END ditto:import_frlg_events
