
@ Project Ditto: after the credits the BATTLE TOWER leads to Emerald's, at the BATTLE FRONTIER (design.md,
@ "After the credits"). Both ways ride this elevator; the Hallway and Battle Room are not used.
@ A warp ends the running script, so each end of the ride is a frame script, told which way the player
@ is going by VAR_0x800B (not saved, and no save can happen mid-ride).
BattleTowerElevator_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTowerElevator_OnFrame
	.byte 0

BattleTowerElevator_OnFrame:
	map_script_2 VAR_0x800B, DITTO_TOWER_GOING_UP, BattleTowerElevator_EventScript_RideUp
	map_script_2 VAR_0x800B, DITTO_TOWER_GOING_DOWN, BattleTowerElevator_EventScript_RideDown
	.2byte 0

BattleTowerElevator_EventScript_RideUp::
	lockall
	call BattleTowerElevator_EventScript_Ride
	setvar VAR_0x800B, DITTO_TOWER_ARRIVED_UP
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 3, 4
	waitstate
	end

BattleTowerElevator_EventScript_RideDown::
	lockall
	call BattleTowerElevator_EventScript_Ride
	setvar VAR_0x800B, DITTO_TOWER_ARRIVED_DOWN
	warp MAP_BATTLE_TOWER_1F, 7, 7
	waitstate
	end

BattleTowerElevator_EventScript_Ride::
	applywaitmovement 1, Common_Movement_FaceDown
	applywaitmovement LOCALID_PLAYER, Common_Movement_FaceDown
	playse SE_ELEVATOR
	setvar VAR_0x8004, 0 @ sideways pan
	setvar VAR_0x8005, 1 @ up and down pan
	setvar VAR_0x8006, 12 @ shakes
	setvar VAR_0x8007, 4 @ frames each
	special ShakeCamera
	waitstate
	playse SE_DING_DONG
	delay 30
	return

BattleTowerElevator_MovementData_BattleTowerElevatorReceptionistWalksIn::
	msgbox DittoBattleTower_Text_PleaseStepThisWay, MSGBOX_NPC
	end

DittoBattleTower_Text_PleaseStepThisWay:
	.string "Please step this way.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BattleTowerElevator, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): BattleTowerElevatorEnterScene, SCENE_BATTLETOWERELEVATOR_ENTER
@ Crystal scene script not ported (story state): BattleTowerElevatorNoopScene, SCENE_BATTLETOWERELEVATOR_NOOP
@ END ditto:import_crystal_events
