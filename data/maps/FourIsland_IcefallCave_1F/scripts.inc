@ Project Ditto: FireRed's cracking ice (src/field_tasks.c): step twice on a patch and fall to B1F.
FourIsland_IcefallCave_1F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, FourIsland_IcefallCave_1F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, FourIsland_IcefallCave_1F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FourIsland_IcefallCave_1F_OnFrame
	.byte 0

FourIsland_IcefallCave_1F_OnResume::
	setstepcallback STEP_CB_DITTO_ICEFALL
	end

FourIsland_IcefallCave_1F_OnLoad::
	special DittoSetIcefallCrackedIce
	end

FourIsland_IcefallCave_1F_OnFrame::
	map_script_2 VAR_TEMP_1, 1, FourIsland_IcefallCave_1F_EventScript_FallDownHole
	.2byte 0

FourIsland_IcefallCave_1F_EventScript_FallDownHole::
	lockall
	delay 20
	applymovement LOCALID_PLAYER, FourIsland_IcefallCave_1F_Movement_SetInvisible
	waitmovement 0
	playse SE_FALL
	delay 60
	warphole MAP_FOUR_ISLAND_ICEFALL_CAVE_B1F
	waitstate
	releaseall
	end

FourIsland_IcefallCave_1F_Movement_SetInvisible:
	set_invisible
	step_end

@ Project Ditto: FireRed's HM07 ball. The player has Waterfall from the Sevii 1-3 reward.
FourIsland_IcefallCave_1F_EventScript_ItemHM07::
	finditem ITEM_RARE_CANDY
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FourIsland_IcefallCave_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME FourIsland_IcefallCave_1F_OnResume; MAP_SCRIPT_ON_LOAD FourIsland_IcefallCave_1F_OnLoad; MAP_SCRIPT_ON_FRAME_TABLE FourIsland_IcefallCave_1F_OnFrame

FourIsland_IcefallCave_1F_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end
@ END ditto:import_frlg_events
