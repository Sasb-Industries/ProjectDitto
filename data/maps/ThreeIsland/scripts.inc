@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_OnTransition
@ FireRed trigger not placed: (7, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (8, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (9, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (10, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (7, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerLeft
@ FireRed trigger not placed: (8, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerMidLeft
@ FireRed trigger not placed: (9, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerMid
@ FireRed trigger not placed: (11, 27) VAR_MAP_SCENE_THREE_ISLAND == 2 -> ThreeIsland_EventScript_BikerBossIntroTrigger
@ FireRed trigger not placed: (10, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerMidRight
@ FireRed trigger not placed: (11, 26) VAR_MAP_SCENE_THREE_ISLAND == 3 -> ThreeIsland_EventScript_BattleBikersTriggerRight

ThreeIsland_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed ThreeIsland_EventScript_AntiBiker1)
ThreeIsland_EventScript_AntiBiker1::
	msgbox ThreeIsland_Text_YouveGotImpressiveMons_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed ThreeIsland_EventScript_AntiBiker2)
ThreeIsland_EventScript_AntiBiker2::
	msgbox ThreeIsland_Text_LostelleWentOffTowardsBondBridge_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed ThreeIsland_EventScript_Biker)
ThreeIsland_EventScript_Biker::
	msgbox ThreeIsland_Text_GoBackToKanto_Placeholder, MSGBOX_NPC
	end

ThreeIsland_EventScript_ItemZinc::
	finditem ITEM_ZINC
	end

ThreeIsland_EventScript_Woman::
	msgbox ThreeIsland_Text_WouldntWantToSeeBikersHereAgain, MSGBOX_NPC
	end

ThreeIsland_EventScript_LittleBoy::
	msgbox ThreeIsland_Text_WhenDodouEvolvesGoingToPlayGame, MSGBOX_NPC
	end

ThreeIsland_EventScript_Doduo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
	msgbox ThreeIsland_Text_Doduo
	waitmoncry
	release
	end

ThreeIsland_EventScript_Biker6::
	msgbox ThreeIsland_Text_IslandBelongsToUs, MSGBOX_NPC
	end

ThreeIsland_EventScript_IslandSign::
	msgbox ThreeIsland_Text_IslandSign, MSGBOX_SIGN
	end

ThreeIsland_Text_YouveGotImpressiveMons_Placeholder:
	.string "You've got seriously impressive\n"
	.string "POKéMON with you.$"

ThreeIsland_Text_LostelleWentOffTowardsBondBridge_Placeholder:
	.string "It'd be fantastic if someone as\n"
	.string "strong as you lived here.$"

ThreeIsland_Text_GoBackToKanto_Placeholder:
	.string "We don't need you people bringing\n"
	.string "your noise and trouble here!$"

ThreeIsland_Text_WouldntWantToSeeBikersHereAgain:
	.string "THREE ISLAND is actually the most\n"
	.string "populous of the islands here.\p"
	.string "Still, it could be less sleepy.\p"
	.string "But I wouldn't want to see goons\n"
	.string "like those BIKERS here again.$"

ThreeIsland_Text_WhenDodouEvolvesGoingToPlayGame:
	.string "I'm going to train my DODUO in the\n"
	.string "BERRY FOREST.\p"
	.string "When it evolves, I'm going to play\n"
	.string "a game on TWO ISLAND.$"

ThreeIsland_Text_Doduo:
	.string "DODUO: Gigiih!$"

ThreeIsland_Text_IslandBelongsToUs:
	.string "Hyahoo!\p"
	.string "From this day on, this island\n"
	.string "belongs to us!$"

ThreeIsland_Text_IslandSign:
	.string "THREE ISLAND\n"
	.string "Kin Island of Family Bonding$"
@ END ditto:import_frlg_events
