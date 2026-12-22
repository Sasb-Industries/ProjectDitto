@ Project Ditto: hand-scripted from FireRed. SELPHY, lost in the cave: a battle, then she is taken home.
FiveIsland_LostCave_Room10_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_LostCave_Room10_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FiveIsland_LostCave_Room10_OnFrame
	.byte 0

FiveIsland_LostCave_Room10_OnTransition::
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_KANTO_HIDE_LOST_CAVE_SELPHY, FiveIsland_LostCave_Room10_EventScript_TransitionEnd
	setvar VAR_TEMP_1, 0
FiveIsland_LostCave_Room10_EventScript_TransitionEnd::
	end

FiveIsland_LostCave_Room10_OnFrame::
	map_script_2 VAR_TEMP_1, 0, FiveIsland_LostCave_Room10_EventScript_FindSelphyScene
	.2byte 0

FiveIsland_LostCave_Room10_EventScript_FindSelphyScene::
	lockall
	applymovement LOCALID_LOST_CAVE_SELPHY, FiveIsland_LostCave_Room10_Movement_SelphyWander
	waitmovement 0
	delay 100
	applymovement LOCALID_LOST_CAVE_SELPHY, FiveIsland_LostCave_Room10_Movement_SelphyApproach
	waitmovement 0
	msgbox FiveIsland_LostCave_Room10_Text_SelphyIntro
	trainerbattle_no_intro TRAINER_KANTO_LADY_SELPHY, FiveIsland_LostCave_Room10_Text_SelphyDefeat
	msgbox FiveIsland_LostCave_Room10_Text_MayIAskYouToTakeMeHome
	closemessage
	setflag FLAG_KANTO_HIDE_LOST_CAVE_SELPHY
	clearflag FLAG_KANTO_HIDE_RESORT_GORGEOUS_SELPHY
	setvar VAR_TEMP_1, 1
	warp MAP_FIVE_ISLAND_RESORT_GORGEOUS, 39, 10
	waitstate
	releaseall
	end

FiveIsland_LostCave_Room10_Movement_SelphyWander:
	walk_left
	delay_16
	walk_right
	delay_16
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_down
	step_end

FiveIsland_LostCave_Room10_Movement_SelphyApproach:
	walk_down
	walk_down
	step_end

FiveIsland_LostCave_Room10_Text_SelphyIntro:
    .string "W-what do you intend to do with\n"
    .string "me?$"

FiveIsland_LostCave_Room10_Text_SelphyDefeat:
    .string "Oh… I was afraid that you meant to\n"
    .string "harm me.$"

FiveIsland_LostCave_Room10_Text_MayIAskYouToTakeMeHome:
    .string "I am so glad that you happened\n"
    .string "here.\p"
    .string "I grew rather bored of walking,\n"
    .string "and I am feeling fatigued.\p"
    .string "May I ask you to take me home\n"
    .string "from here?$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FiveIsland_LostCave_Room10, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME FiveIsland_LostCave_Room10_OnResume; MAP_SCRIPT_ON_FRAME_TABLE FiveIsland_LostCave_Room10_OnFrame

FiveIsland_LostCave_Room10_EventScript_ItemSilkScarf::
	finditem ITEM_SILK_SCARF
	end
@ END ditto:import_frlg_events
