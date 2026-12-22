@ Project Ditto: Burned Tower B1F, hand-scripted from Crystal (johto_scripting.md, area 4).
@ Stepping on (10,6) while VAR_JOHTO_RELEASE_SCENE is 0 plays Crystal's "release the beasts" scene: Raikou,
@ Entei and Suicune wake, run off in three directions, and the ladder at (7,15) appears. It sets
@ FLAG_JOHTO_STORY_BEASTS_RELEASED and the first step of VAR_JOHTO_SUICUNE_CHASE. Crystal then starts Raikou
@ and Entei roaming; here they do not roam and are not placed anywhere (Sasha places them later): after the
@ scene they are simply gone. Jumps ignore walls (as Crystal's fast_jump_step does).
@ The two sets of beast objects are Crystal's: the dormant ones (BEASTS_2, shown until the scene) are swapped
@ one by one for the awake ones (BEASTS_1) as each cries.

BurnedTowerB1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BurnedTowerB1F_OnTransition
	.byte 0

BurnedTowerB1F_OnTransition:
	call BurnedTowerB1F_ShowEntei
	goto_if_set FLAG_JOHTO_STORY_BEASTS_RELEASED, BurnedTowerB1F_AfterRelease
	clearflag FLAG_JOHTO_HIDE_BURNED_TOWER_B1F_BEASTS_2
	setmetatile 7, 15, 0x001, FALSE
	end

BurnedTowerB1F_AfterRelease::
	setflag FLAG_JOHTO_HIDE_BURNED_TOWER_B1F_BEASTS_2
	setvar VAR_JOHTO_RELEASE_SCENE, 1
	end

@ Project Ditto: ENTEI comes back to the basement (Sasha, 2026-12-21).
@ ENTEI is here once SUICUNE's battle at the Tin Tower is over, until it has been met; if it was not caught it
@ is back after the Hoenn league, as often as it takes.
BurnedTowerB1F_ShowEntei::
	setflag FLAG_JOHTO_STORY_HIDE_ENTEI
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_SUICUNE, BurnedTowerB1F_ShowEnteiDone
	goto_if_set FLAG_JOHTO_STORY_CAUGHT_ENTEI, BurnedTowerB1F_ShowEnteiDone
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_ENTEI, BurnedTowerB1F_ShowEnteiHere
	goto_if_unset FLAG_SYS_GAME_CLEAR, BurnedTowerB1F_ShowEnteiDone
BurnedTowerB1F_ShowEnteiHere::
	clearflag FLAG_JOHTO_STORY_HIDE_ENTEI
BurnedTowerB1F_ShowEnteiDone::
	return

BurnedTowerB1F_Entei::
	lock
	faceplayer
	playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
	delay 15
	waitmoncry
	setwildbattle SPECIES_ENTEI, 75
	dowildbattle
	setflag FLAG_JOHTO_STORY_FOUGHT_ENTEI  @ a blackout ends the script first, so it is still there
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, BurnedTowerB1F_EnteiGone
	setflag FLAG_JOHTO_STORY_CAUGHT_ENTEI
BurnedTowerB1F_EnteiGone::
	removeobject LOCALID_BURNED_TOWER_ENTEI
	release
	end

BurnedTowerB1F_ReleaseTheBeasts::
	lockall
	fadeoutbgm 4
	delay 30
	clearflag FLAG_JOHTO_HIDE_BURNED_TOWER_B1F_BEASTS_1
	addobject LOCALID_BURNED_TOWER_B1F_RAIKOU_1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	delay 5
	removeobject LOCALID_BURNED_TOWER_B1F_RAIKOU_2
	delay 15
	playmoncry SPECIES_RAIKOU, CRY_MODE_NORMAL
	waitmoncry
	addobject LOCALID_BURNED_TOWER_B1F_ENTEI_1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	delay 5
	removeobject LOCALID_BURNED_TOWER_B1F_ENTEI_2
	delay 15
	playmoncry SPECIES_ENTEI, CRY_MODE_NORMAL
	waitmoncry
	addobject LOCALID_BURNED_TOWER_B1F_SUICUNE_1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	delay 5
	removeobject LOCALID_BURNED_TOWER_B1F_SUICUNE_2
	delay 15
	playmoncry SPECIES_SUICUNE, CRY_MODE_NORMAL
	waitmoncry
	delay 15
	playse SE_WARP_OUT
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	applymovement LOCALID_BURNED_TOWER_B1F_RAIKOU_1, BurnedTowerB1F_Movement_RaikouFlees
	waitmovement 0
	removeobject LOCALID_BURNED_TOWER_B1F_RAIKOU_1
	waitse
	playse SE_WARP_OUT
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	applymovement LOCALID_BURNED_TOWER_B1F_ENTEI_1, BurnedTowerB1F_Movement_EnteiFlees
	waitmovement 0
	removeobject LOCALID_BURNED_TOWER_B1F_ENTEI_1
	waitse
	delay 15
	playse SE_WARP_OUT
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_BURNED_TOWER_B1F_SUICUNE_1, BurnedTowerB1F_Movement_SuicuneCircles1
	waitmovement 0
	playse SE_WARP_OUT
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_BURNED_TOWER_B1F_SUICUNE_1, BurnedTowerB1F_Movement_SuicuneCircles2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	delay 20
	playmoncry SPECIES_SUICUNE, CRY_MODE_NORMAL
	waitmoncry
	delay 30
	playse SE_WARP_OUT
	applymovement LOCALID_BURNED_TOWER_B1F_SUICUNE_1, BurnedTowerB1F_Movement_SuicuneFlees
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	removeobject LOCALID_BURNED_TOWER_B1F_SUICUNE_1
	waitse
	setflag FLAG_JOHTO_HIDE_BURNED_TOWER_B1F_BEASTS_1
	setflag FLAG_JOHTO_HIDE_BURNED_TOWER_B1F_BEASTS_2
	@ fadeoutbgm only pauses the song, and the default song is the one already current, so fadedefaultbgm
	@ would leave it paused: the next map with other music then waits for a fade that never ends (black screen)
	fadeinbgm 4
	setvar VAR_JOHTO_RELEASE_SCENE, 1
	setvar VAR_JOHTO_GYM_SCENE, 1
	setflag FLAG_JOHTO_STORY_BEASTS_RELEASED
	@ the chase of Suicune starts here (an earlier step set by Route 36 is kept)
	goto_if_ge VAR_JOHTO_SUICUNE_CHASE, 1, BurnedTowerB1F_ChaseStepKept
	setvar VAR_JOHTO_SUICUNE_CHASE, 1
BurnedTowerB1F_ChaseStepKept::
	@ Ecruteak after the release: the gym opens, the old man stands in the street, and Morty
	@ and Eusine leave the tower's 1F
	setflag FLAG_JOHTO_HIDE_ECRUTEAK_GYM_GRAMPS
	clearflag FLAG_JOHTO_HIDE_ECRUTEAK_CITY_GRAMPS
	setflag FLAG_JOHTO_HIDE_BURNED_TOWER_MORTY
	setflag FLAG_JOHTO_HIDE_BURNED_TOWER_1F_EUSINE
	clearflag FLAG_JOHTO_HIDE_EUSINE_IN_BURNED_TOWER
	addobject LOCALID_BURNED_TOWER_B1F_EUSINE
	setmetatile 7, 15, 0x016, FALSE
	special DrawWholeMapView
	releaseall
	end

BurnedTowerB1F_Eusine::
	lock
	faceplayer
	msgbox BurnedTowerB1F_Text_Eusine, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_NORTH, BurnedTowerB1F_EusineLeavesPlayerFacingUp
	applymovement LOCALID_BURNED_TOWER_B1F_EUSINE, BurnedTowerB1F_Movement_EusineLeaves1
	goto BurnedTowerB1F_EusineGone

BurnedTowerB1F_EusineLeavesPlayerFacingUp::
	applymovement LOCALID_BURNED_TOWER_B1F_EUSINE, BurnedTowerB1F_Movement_EusineLeaves2
BurnedTowerB1F_EusineGone::
	waitmovement 0
	setflag FLAG_JOHTO_HIDE_EUSINE_IN_BURNED_TOWER
	removeobject LOCALID_BURNED_TOWER_B1F_EUSINE
	playse SE_EXIT
	waitse
	release
	end

@ The beasts are scene objects with no script of their own (Crystal's ObjectEvent).
BurnedTowerB1F_ObjectEvent::
	end

BurnedTowerB1F_Movement_RaikouFlees:
	jump_special_down
	jump_special_left
	step_end

BurnedTowerB1F_Movement_EnteiFlees:
	jump_special_right
	jump_special_down
	jump_special_right
	step_end

BurnedTowerB1F_Movement_SuicuneCircles1:
	jump_special_right
	jump_special_down
	jump_special_down
	jump_special_left
	step_end

BurnedTowerB1F_Movement_SuicuneCircles2:
	jump_special_left
	jump_special_up
	walk_faster_up
	jump_special_right
	step_end

BurnedTowerB1F_Movement_SuicuneFlees:
	walk_faster_up
	jump_special_right
	jump_special_down
	jump_special_down
	jump_special_down
	jump_special_down
	step_end

BurnedTowerB1F_Movement_EusineLeaves1:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

BurnedTowerB1F_Movement_EusineLeaves2:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_down
	step_end

BurnedTowerB1F_Text_Eusine:
	.string "EUSINE: I dug a hole here, too…\p"
	.string "I was shocked!\p"
	.string "SUICUNE raced by like a blur, right in\n"
	.string "front of my eyes!\p"
	.string "For ten years I chased SUICUNE, and I\n"
	.string "finally got to see it.\p"
	.string "I'm all choked up!\p"
	.string "{PLAYER}, I owe this all to you!\p"
	.string "Thank you!\p"
	.string "I heard that the legendary POKéMON of\n"
	.string "ECRUTEAK test chosen humans by\l"
	.string "allowing them to get close.\p"
	.string "I'm going to track SUICUNE.\p"
	.string "{PLAYER}, let's meet again!\p"
	.string "Farewell!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BurnedTowerB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): BurnedTowerB1FNoop1Scene, SCENE_BURNEDTOWERB1F_RELEASE_THE_BEASTS
@ Crystal scene script not ported (story state): BurnedTowerB1FNoop2Scene, SCENE_BURNEDTOWERB1F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, BurnedTowerB1FLadderCallback
@ Crystal trigger not placed: (10, 6) SCENE_BURNEDTOWERB1F_RELEASE_THE_BEASTS -> ReleaseTheBeasts
@ END ditto:import_crystal_events
