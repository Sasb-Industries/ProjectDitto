@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4), as the Celadon
@ Dept. Store elevator: it needs the LIFT KEY (FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT); the
@ floors set VAR_DEPT_STORE_FLOOR; the warps are dynamic (tools/ditto/map_overrides.py);
@ the ride is sound only.
RocketHideout_Elevator_EventScript_FloorSelect::
	lockall
	goto_if_unset FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT, RocketHideout_Elevator_EventScript_NeedKey
	copyvar VAR_0x8005, VAR_DEPT_STORE_FLOOR
	special ShowDeptStoreElevatorFloorSelect
	message RocketHideout_Elevator_Text_WantWhichFloor
	waitmessage
	switch VAR_DEPT_STORE_FLOOR
	case DEPT_STORE_FLOORNUM_B2F, RocketHideout_Elevator_EventScript_FloorSelectFromB2F
	case DEPT_STORE_FLOORNUM_B4F, RocketHideout_Elevator_EventScript_FloorSelectFromB4F
	multichoicedefault 0, 0, MULTI_KANTO_ROCKET_HIDEOUT_ELEVATOR, 0, FALSE
	goto RocketHideout_Elevator_EventScript_ChooseFloor
	end

RocketHideout_Elevator_EventScript_FloorSelectFromB2F::
	multichoicedefault 0, 0, MULTI_KANTO_ROCKET_HIDEOUT_ELEVATOR, 1, FALSE
	goto RocketHideout_Elevator_EventScript_ChooseFloor
	end

RocketHideout_Elevator_EventScript_FloorSelectFromB4F::
	multichoicedefault 0, 0, MULTI_KANTO_ROCKET_HIDEOUT_ELEVATOR, 2, FALSE
	goto RocketHideout_Elevator_EventScript_ChooseFloor
	end

RocketHideout_Elevator_EventScript_ChooseFloor::
	switch VAR_RESULT
	case 0, RocketHideout_Elevator_EventScript_ToB1F
	case 1, RocketHideout_Elevator_EventScript_ToB2F
	case 2, RocketHideout_Elevator_EventScript_ToB4F
	goto RocketHideout_Elevator_EventScript_ExitFloorSelect
	end

RocketHideout_Elevator_EventScript_ToB1F::
	setdynamicwarp MAP_ROCKET_HIDEOUT_B1F, 24, 25
	goto_if_eq VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_B1F, RocketHideout_Elevator_EventScript_ExitFloorSelect
	call RocketHideout_Elevator_EventScript_MoveElevator
	setvar VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_B1F
	goto RocketHideout_Elevator_EventScript_ExitFloorSelect
	end

RocketHideout_Elevator_EventScript_ToB2F::
	setdynamicwarp MAP_ROCKET_HIDEOUT_B2F, 28, 16
	goto_if_eq VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_B2F, RocketHideout_Elevator_EventScript_ExitFloorSelect
	call RocketHideout_Elevator_EventScript_MoveElevator
	setvar VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_B2F
	goto RocketHideout_Elevator_EventScript_ExitFloorSelect
	end

RocketHideout_Elevator_EventScript_ToB4F::
	setdynamicwarp MAP_ROCKET_HIDEOUT_B4F, 20, 23
	goto_if_eq VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_B4F, RocketHideout_Elevator_EventScript_ExitFloorSelect
	call RocketHideout_Elevator_EventScript_MoveElevator
	setvar VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_B4F
	goto RocketHideout_Elevator_EventScript_ExitFloorSelect
	end

RocketHideout_Elevator_EventScript_ExitFloorSelect::
	special CloseDeptStoreElevatorWindow
	releaseall
	end

RocketHideout_Elevator_EventScript_MoveElevator::
	special CloseDeptStoreElevatorWindow
	closemessage
	waitse
	playse SE_ELEVATOR
	delay 100
	playse SE_DING_DONG
	waitse
	return

RocketHideout_Elevator_EventScript_NeedKey::
	msgbox RocketHideout_Elevator_Text_AppearsToNeedAKey, MSGBOX_DEFAULT
	releaseall
	end

RocketHideout_Elevator_Text_WantWhichFloor:
	.string "Which floor do you want?$"

RocketHideout_Elevator_Text_AppearsToNeedAKey:
	.string "It appears to need a key.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for RocketHideout_Elevator, translated by tools/ditto/import_frlg_events.py.

RocketHideout_Elevator_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
