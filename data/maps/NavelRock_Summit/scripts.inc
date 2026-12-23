@ Project Ditto: RAIKOU, caught here and only here before the return to HOENN (design.md). The player meets it
@ once SUICUNE's battle is over (the ferry's condition). If it was not caught it is back after the HOENN
@ league, as often as it takes; a blackout or a reset leaves it here.
NavelRock_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NavelRock_Summit_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, NavelRock_Summit_OnResume
	.byte 0

NavelRock_Summit_OnTransition::
	setflag FLAG_JOHTO_STORY_HIDE_RAIKOU  @ it shows itself only when the player comes near
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_SUICUNE, NavelRock_Summit_Calm
	goto_if_set FLAG_JOHTO_STORY_CAUGHT_RAIKOU, NavelRock_Summit_Calm
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_RAIKOU, NavelRock_Summit_Waiting
	goto_if_unset FLAG_SYS_GAME_CLEAR, NavelRock_Summit_Calm
NavelRock_Summit_Waiting::
	setvar VAR_TEMP_1, 0
	setweather WEATHER_RAIN_THUNDERSTORM
NavelRock_Summit_Calm::
	end

NavelRock_Summit_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, NavelRock_Summit_TryRemoveRaikou
	end

NavelRock_Summit_TryRemoveRaikou::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_NAVEL_ROCK_RAIKOU
	return

@ The trigger below the beast (and the object's own script).
NavelRock_Summit_EventScript_Raikou::
	lockall
	setvar VAR_TEMP_1, 1
	delay 20
	playse SE_THUNDER
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	delay 30
	playse SE_THUNDER2
	fadescreen FADE_TO_WHITE
	clearflag FLAG_JOHTO_STORY_HIDE_RAIKOU
	addobject LOCALID_NAVEL_ROCK_RAIKOU
	fadescreen FADE_FROM_WHITE
	delay 30
	playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
	delay 20
	waitmoncry
	applymovement LOCALID_NAVEL_ROCK_RAIKOU, NavelRock_Summit_Movement_RaikouApproaches
	waitmovement 0
	delay 20
	setwildbattle SPECIES_RAIKOU, 75  @ the island's stage (gym ace 76, wild top 72 + 5) rounded to 5
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special DittoStartBeastBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setflag FLAG_JOHTO_STORY_FOUGHT_RAIKOU  @ a blackout ends the script first, so it is still here
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, NavelRock_Summit_RaikouGone
	setflag FLAG_JOHTO_STORY_CAUGHT_RAIKOU
	goto NavelRock_Summit_RaikouOver
	end

NavelRock_Summit_RaikouGone::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_NAVEL_ROCK_RAIKOU
	fadescreenswapbuffers FADE_FROM_BLACK
NavelRock_Summit_RaikouOver::
	setflag FLAG_JOHTO_STORY_HIDE_RAIKOU
	setweather WEATHER_SHADE
	doweather
	releaseall
	end

NavelRock_Summit_Movement_RaikouApproaches:
	walk_down
	walk_down
	step_end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for NavelRock_Summit, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION NavelRock_Summit_OnTransition; MAP_SCRIPT_ON_RESUME NavelRock_Summit_OnResume
@ FireRed trigger not placed: (9, 12) VAR_TEMP_1 == 0 -> NavelRock_Summit_EventScript_HoOh
@ END ditto:import_frlg_events
