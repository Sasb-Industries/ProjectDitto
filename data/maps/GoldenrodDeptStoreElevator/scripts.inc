@ Hand-written (Project Ditto, Johto area 3): Goldenrod Dept. Store's elevator, as Silph Co.'s: a scrolling
@ floor list (6F down to B1F, then Exit) and a dynamic warp, so leaving without choosing returns to the
@ floor the player came from. The ride is sound only (no shaking, no lit window).
@ Not ported: Crystal's shuffling of the B1F boxes on each ride (they do not move here).
GoldenrodDeptStoreElevator_Script::
	lockall
	message GoldenrodDeptStoreElevator_Text_WhichFloor
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_JOHTO_GOLDENROD_FLOORS
	special ShowScrollableMultichoice
	waitstate
	switch VAR_RESULT
	case 0, GoldenrodDeptStoreElevator_To6F
	case 1, GoldenrodDeptStoreElevator_To5F
	case 2, GoldenrodDeptStoreElevator_To4F
	case 3, GoldenrodDeptStoreElevator_To3F
	case 4, GoldenrodDeptStoreElevator_To2F
	case 5, GoldenrodDeptStoreElevator_To1F
	case 6, GoldenrodDeptStoreElevator_ToB1F
	goto GoldenrodDeptStoreElevator_ExitFloorSelect
	end

GoldenrodDeptStoreElevator_To6F::
	setdynamicwarp MAP_GOLDENROD_DEPT_STORE_6F, 2, 0
	goto GoldenrodDeptStoreElevator_Ride
	end

GoldenrodDeptStoreElevator_To5F::
	setdynamicwarp MAP_GOLDENROD_DEPT_STORE_5F, 2, 0
	goto GoldenrodDeptStoreElevator_Ride
	end

GoldenrodDeptStoreElevator_To4F::
	setdynamicwarp MAP_GOLDENROD_DEPT_STORE_4F, 2, 0
	goto GoldenrodDeptStoreElevator_Ride
	end

GoldenrodDeptStoreElevator_To3F::
	setdynamicwarp MAP_GOLDENROD_DEPT_STORE_3F, 2, 0
	goto GoldenrodDeptStoreElevator_Ride
	end

GoldenrodDeptStoreElevator_To2F::
	setdynamicwarp MAP_GOLDENROD_DEPT_STORE_2F, 2, 0
	goto GoldenrodDeptStoreElevator_Ride
	end

GoldenrodDeptStoreElevator_To1F::
	setdynamicwarp MAP_GOLDENROD_DEPT_STORE_1F, 2, 0
	goto GoldenrodDeptStoreElevator_Ride
	end

GoldenrodDeptStoreElevator_ToB1F::
	setdynamicwarp MAP_GOLDENROD_DEPT_STORE_B1F, 9, 4
	goto GoldenrodDeptStoreElevator_Ride
	end

GoldenrodDeptStoreElevator_Ride::
	closemessage
	waitse
	playse SE_ELEVATOR
	delay 100
	playse SE_DING_DONG
	waitse
GoldenrodDeptStoreElevator_ExitFloorSelect::
	releaseall
	end

@ The button beside each floor's elevator door (Crystal's ElevatorButtonScript).
GoldenrodDeptStoreElevator_ButtonScript::
	playse SE_SELECT
	delay 15
	playse SE_DING_DONG
	end

GoldenrodDeptStoreElevator_Text_WhichFloor:
	.string "Which floor do you want?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStoreElevator, translated by tools/ditto/import_crystal_events.py.

GoldenrodDeptStoreElevator_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
