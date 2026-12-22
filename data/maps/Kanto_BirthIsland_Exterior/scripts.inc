
@ Project Ditto: FireRed's triangle puzzle and DEOXYS, as Emerald's Birth Island runs them
@ (data/maps/BirthIsland_Exterior). DEOXYS is Lv 80 and uses Emerald's rule for its form.
@ FLAG_BATTLED_DEOXYS means caught (or caught-and-gone); one that was knocked out is back after the
@ Hoenn league, as often as it takes (design.md).
Kanto_BirthIsland_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Kanto_BirthIsland_Exterior_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, Kanto_BirthIsland_Exterior_OnResume
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, Kanto_BirthIsland_Exterior_OnReturnToField
	.byte 0

Kanto_BirthIsland_Exterior_OnReturnToField:
	special SetDeoxysRockPalette
	end

Kanto_BirthIsland_Exterior_OnTransition:
	setvar VAR_DEOXYS_ROCK_STEP_COUNT, 0
	setvar VAR_DEOXYS_ROCK_LEVEL, 0
	setflag FLAG_KANTO_HIDE_DEOXYS
	setflag FLAG_KANTO_HIDE_BIRTH_ISLAND_METEORITE
	goto_if_set FLAG_BATTLED_DEOXYS, Kanto_BirthIsland_Exterior_EventScript_Gone
	goto_if_unset FLAG_DEFEATED_DEOXYS, Kanto_BirthIsland_Exterior_EventScript_Show
	goto_if_set FLAG_SYS_GAME_CLEAR, Kanto_BirthIsland_Exterior_EventScript_Show
Kanto_BirthIsland_Exterior_EventScript_Gone::
	end

Kanto_BirthIsland_Exterior_EventScript_Show::
	clearflag FLAG_DEFEATED_DEOXYS
	clearflag FLAG_KANTO_HIDE_BIRTH_ISLAND_METEORITE
	clearflag FLAG_DEOXYS_ROCK_COMPLETE
	end

Kanto_BirthIsland_Exterior_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Kanto_BirthIsland_Exterior_EventScript_TryRemoveDeoxys
	end

Kanto_BirthIsland_Exterior_EventScript_TryRemoveDeoxys::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_KANTO_BIRTH_ISLAND_DEOXYS
	return

Kanto_BirthIsland_Exterior_EventScript_Triangle::
	lock
	faceplayer
	special DoDeoxysRockInteraction
	switch VAR_RESULT
	case DEOXYS_ROCK_FAILED,     Kanto_BirthIsland_Exterior_EventScript_Release
	case DEOXYS_ROCK_PROGRESSED, Kanto_BirthIsland_Exterior_EventScript_Release
	case DEOXYS_ROCK_SOLVED,     Kanto_BirthIsland_Exterior_EventScript_Deoxys
	case DEOXYS_ROCK_COMPLETE,   Kanto_BirthIsland_Exterior_EventScript_Release
	end

Kanto_BirthIsland_Exterior_EventScript_Release::
	release
	end

Kanto_BirthIsland_Exterior_EventScript_Deoxys::
	waitse
	setfieldeffectargument 0, LOCALID_KANTO_BIRTH_ISLAND_EXTERIOR_ROCK
	setfieldeffectargument 1, MAP_NUM(MAP_KANTO_BIRTH_ISLAND_EXTERIOR)
	setfieldeffectargument 2, MAP_GROUP(MAP_KANTO_BIRTH_ISLAND_EXTERIOR)
	dofieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
	playbgm MUS_RG_ENCOUNTER_DEOXYS, FALSE
	waitfieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
	addobject LOCALID_KANTO_BIRTH_ISLAND_DEOXYS
	applywaitmovement LOCALID_KANTO_BIRTH_ISLAND_DEOXYS, Kanto_BirthIsland_Exterior_Movement_Approach
	waitse
	playmoncry SPECIES_DEOXYS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setvar VAR_LAST_TALKED, LOCALID_KANTO_BIRTH_ISLAND_DEOXYS
	seteventmon SPECIES_DEOXYS, 80
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Kanto_BirthIsland_Exterior_EventScript_Defeated
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Kanto_BirthIsland_Exterior_EventScript_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Kanto_BirthIsland_Exterior_EventScript_Ran
	setflag FLAG_BATTLED_DEOXYS
	release
	end

Kanto_BirthIsland_Exterior_EventScript_Defeated::
	setflag FLAG_DEFEATED_DEOXYS
Kanto_BirthIsland_Exterior_EventScript_Ran::
	setvar VAR_0x8004, SPECIES_DEOXYS
	goto Common_EventScript_LegendaryFlewAway
	end

Kanto_BirthIsland_Exterior_Movement_Approach:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for BirthIsland_Exterior, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION BirthIsland_Exterior_OnTransition; MAP_SCRIPT_ON_RESUME BirthIsland_Exterior_OnResume; MAP_SCRIPT_ON_RETURN_TO_FIELD BirthIsland_Exterior_OnReturnToField
@ END ditto:import_frlg_events
