@ Project Ditto: ENTEI, caught here and only here before the return to HOENN (design.md). The player meets it
@ once SUICUNE's battle is over (the ferry's condition). If it was not caught it is back after the HOENN
@ league, as often as it takes; a blackout or a reset leaves it here.
NavelRock_Base_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NavelRock_Base_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, NavelRock_Base_OnResume
	.byte 0

NavelRock_Base_OnTransition::
	setflag FLAG_JOHTO_STORY_HIDE_ENTEI  @ it shows itself only when the player comes near
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_SUICUNE, NavelRock_Base_Calm
	goto_if_set FLAG_JOHTO_STORY_CAUGHT_ENTEI, NavelRock_Base_Calm
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_ENTEI, NavelRock_Base_Waiting
	goto_if_unset FLAG_SYS_GAME_CLEAR, NavelRock_Base_Calm
NavelRock_Base_Waiting::
	setvar VAR_TEMP_1, 0
	setweather WEATHER_DROUGHT
NavelRock_Base_Calm::
	end

NavelRock_Base_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, NavelRock_Base_TryRemoveEntei
	end

NavelRock_Base_TryRemoveEntei::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_NAVEL_ROCK_ENTEI
	return

@ The trigger below the beast (and the object's own script).
NavelRock_Base_EventScript_Entei::
	lockall
	setvar VAR_TEMP_1, 1
	delay 20
	playse SE_M_EARTHQUAKE
	setvar VAR_0x8004, 0  @ vertical pan
	setvar VAR_0x8005, 3  @ horizontal pan
	setvar VAR_0x8006, 12  @ num shakes
	setvar VAR_0x8007, 4  @ shake delay
	special ShakeCamera
	waitstate
	delay 30
	clearflag FLAG_JOHTO_STORY_HIDE_ENTEI
	addobject LOCALID_NAVEL_ROCK_ENTEI
	delay 30
	playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
	delay 20
	waitmoncry
	applymovement LOCALID_NAVEL_ROCK_ENTEI, NavelRock_Base_Movement_EnteiApproaches
	waitmovement 0
	delay 20
	setwildbattle SPECIES_ENTEI, 75  @ the island's stage (gym ace 76, wild top 72 + 5) rounded to 5
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special DittoStartBeastBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setflag FLAG_JOHTO_STORY_FOUGHT_ENTEI  @ a blackout ends the script first, so it is still here
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, NavelRock_Base_EnteiGone
	setflag FLAG_JOHTO_STORY_CAUGHT_ENTEI
	goto NavelRock_Base_EnteiOver
	end

NavelRock_Base_EnteiGone::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_NAVEL_ROCK_ENTEI
	fadescreenswapbuffers FADE_FROM_BLACK
NavelRock_Base_EnteiOver::
	setflag FLAG_JOHTO_STORY_HIDE_ENTEI
	setweather WEATHER_NONE
	doweather
	releaseall
	end

NavelRock_Base_Movement_EnteiApproaches:
	walk_down
	walk_down
	step_end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for NavelRock_Base, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION NavelRock_Base_OnTransition; MAP_SCRIPT_ON_RESUME NavelRock_Base_OnResume
@ END ditto:import_frlg_events
