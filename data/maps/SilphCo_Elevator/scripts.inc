@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 6). The floor menu is a
@ scrolling list (11F down to 1F, then Exit; the cursor starts at 11F, not at the current floor).
@ The ride is sound only, as in the Celadon elevator (FireRed's window and shaking are not ported).
@ The elevator's warp is dynamic (tools/ditto/map_overrides.py), so leaving without choosing
@ returns to the floor the player came from.
SilphCo_Elevator_EventScript_FloorSelect::
	lockall
	message SilphCo_Elevator_Text_WantWhichFloor
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_KANTO_SILPH_FLOORS
	special ShowScrollableMultichoice
	waitstate
	switch VAR_RESULT
	case 0, SilphCo_Elevator_EventScript_To11F
	case 1, SilphCo_Elevator_EventScript_To10F
	case 2, SilphCo_Elevator_EventScript_To9F
	case 3, SilphCo_Elevator_EventScript_To8F
	case 4, SilphCo_Elevator_EventScript_To7F
	case 5, SilphCo_Elevator_EventScript_To6F
	case 6, SilphCo_Elevator_EventScript_To5F
	case 7, SilphCo_Elevator_EventScript_To4F
	case 8, SilphCo_Elevator_EventScript_To3F
	case 9, SilphCo_Elevator_EventScript_To2F
	case 10, SilphCo_Elevator_EventScript_To1F
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To11F::
	setdynamicwarp MAP_SILPH_CO_11F, 13, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To10F::
	setdynamicwarp MAP_SILPH_CO_10F, 13, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To9F::
	setdynamicwarp MAP_SILPH_CO_9F, 24, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To8F::
	setdynamicwarp MAP_SILPH_CO_8F, 22, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To7F::
	setdynamicwarp MAP_SILPH_CO_7F, 23, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To6F::
	setdynamicwarp MAP_SILPH_CO_6F, 20, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To5F::
	setdynamicwarp MAP_SILPH_CO_5F, 22, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To4F::
	setdynamicwarp MAP_SILPH_CO_4F, 22, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To3F::
	setdynamicwarp MAP_SILPH_CO_3F, 22, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To2F::
	setdynamicwarp MAP_SILPH_CO_2F, 22, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_To1F::
	setdynamicwarp MAP_SILPH_CO_1F, 22, 3
	call SilphCo_Elevator_EventScript_MoveElevator
	goto SilphCo_Elevator_EventScript_ExitFloorSelect
	end

SilphCo_Elevator_EventScript_ExitFloorSelect::
	releaseall
	end

SilphCo_Elevator_EventScript_MoveElevator::
	closemessage
	waitse
	playse SE_ELEVATOR
	delay 100
	playse SE_DING_DONG
	waitse
	return

SilphCo_Elevator_Text_WantWhichFloor:
	.string "Which floor do you want?$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_Elevator, translated by tools/ditto/import_frlg_events.py.

SilphCo_Elevator_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
