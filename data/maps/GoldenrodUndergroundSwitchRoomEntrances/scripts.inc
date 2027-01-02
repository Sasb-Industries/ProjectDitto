@ Hand-written (Project Ditto, Johto area 7): the switch room's shutter puzzle and SILVER (Crystal's
@ GoldenrodUndergroundSwitchRoomEntrances). Generated once from Crystal's tables: each position of the
@ switches moves only some shutters, so the state depends on the order, as in Crystal. A switch adds its
@ number to the position (kept in a byte); any position outside 1-7 shuts everything. The state is in
@ FLAG_JOHTO_A7_* and is reset by entering the Underground or the Warehouse.
GoldenrodUndergroundSwitchRoomEntrances_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodUndergroundSwitchRoomEntrances_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodUndergroundSwitchRoomEntrances_OnLoad
	.byte 0

GoldenrodUndergroundSwitchRoomEntrances_OnTransition::
	call RadioTower_EventScript_SetObjects
	end

GoldenrodUndergroundSwitchRoomEntrances_OnLoad::
	call_if_set FLAG_JOHTO_A7_SHUTTER_4, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open4
	call_if_set FLAG_JOHTO_A7_SHUTTER_5, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open5
	call_if_set FLAG_JOHTO_A7_SHUTTER_6, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open6
	call_if_set FLAG_JOHTO_A7_SHUTTER_7, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open7
	call_if_set FLAG_JOHTO_A7_SHUTTER_8, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open8
	call_if_set FLAG_JOHTO_A7_SHUTTER_9, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open9
	call_if_set FLAG_JOHTO_A7_SHUTTER_10, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open10
	call_if_set FLAG_JOHTO_A7_SHUTTER_11, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open11
	call_if_set FLAG_JOHTO_A7_SHUTTER_12, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open12
	call_if_set FLAG_JOHTO_A7_SHUTTER_13, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open13
	call_if_set FLAG_JOHTO_A7_SHUTTER_14, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open14
	end

GoldenrodUndergroundSwitchRoomEntrances_Switch1Script::
	lockall
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Switch1, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_A7_SWITCH_1, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Switch1On
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OffTurnOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	addvar VAR_JOHTO_A7_SWITCH_POSITION, 1
	setflag FLAG_JOHTO_A7_SWITCH_1
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Switch1On::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OnTurnOff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	@ Crystal subtracts in a byte.
	addvar VAR_JOHTO_A7_SWITCH_POSITION, 255
	clearflag FLAG_JOHTO_A7_SWITCH_1
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_Switch2Script::
	lockall
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Switch2, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_A7_SWITCH_2, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Switch2On
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OffTurnOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	addvar VAR_JOHTO_A7_SWITCH_POSITION, 2
	setflag FLAG_JOHTO_A7_SWITCH_2
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Switch2On::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OnTurnOff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	@ Crystal subtracts in a byte.
	addvar VAR_JOHTO_A7_SWITCH_POSITION, 254
	clearflag FLAG_JOHTO_A7_SWITCH_2
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_Switch3Script::
	lockall
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Switch3, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_A7_SWITCH_3, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Switch3On
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OffTurnOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	addvar VAR_JOHTO_A7_SWITCH_POSITION, 3
	setflag FLAG_JOHTO_A7_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Switch3On::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OnTurnOff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	@ Crystal subtracts in a byte.
	addvar VAR_JOHTO_A7_SWITCH_POSITION, 253
	clearflag FLAG_JOHTO_A7_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript::
	lockall
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Emergency, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_A7_EMERGENCY_SWITCH, GoldenrodUndergroundSwitchRoomEntrances_EventScript_EmergencyOn
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OffTurnOn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	setvar VAR_JOHTO_A7_SWITCH_POSITION, 7
	setflag FLAG_JOHTO_A7_EMERGENCY_SWITCH
	setflag FLAG_JOHTO_A7_SWITCH_1
	setflag FLAG_JOHTO_A7_SWITCH_2
	setflag FLAG_JOHTO_A7_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EventScript_EmergencyOn::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OnTurnOff, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel
	setvar VAR_JOHTO_A7_SWITCH_POSITION, 0
	clearflag FLAG_JOHTO_A7_EMERGENCY_SWITCH
	clearflag FLAG_JOHTO_A7_SWITCH_1
	clearflag FLAG_JOHTO_A7_SWITCH_2
	clearflag FLAG_JOHTO_A7_SWITCH_3
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Cancel::
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_EventScript_UpdateDoors::
	call_if_ge VAR_JOHTO_A7_SWITCH_POSITION, 256, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Wrap
	switch VAR_JOHTO_A7_SWITCH_POSITION
	case 1, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position1
	case 2, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position2
	case 3, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position3
	case 4, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position4
	case 5, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position5
	case 6, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position6
	case 7, GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position7
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position0

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Wrap::
	subvar VAR_JOHTO_A7_SWITCH_POSITION, 256
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw::
	playse SE_DOOR
	special DrawWholeMapView
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set4::
	setflag FLAG_JOHTO_A7_SHUTTER_4
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open4

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear4::
	clearflag FLAG_JOHTO_A7_SHUTTER_4
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut4

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open4::
	setmetatile 16, 6, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 17, 6, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 16, 7, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 17, 7, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut4::
	setmetatile 16, 6, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 17, 6, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 16, 7, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	setmetatile 17, 7, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set5::
	setflag FLAG_JOHTO_A7_SHUTTER_5
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open5

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear5::
	clearflag FLAG_JOHTO_A7_SHUTTER_5
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut5

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open5::
	setmetatile 10, 6, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 11, 6, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 10, 7, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 11, 7, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut5::
	setmetatile 10, 6, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 11, 6, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 10, 7, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	setmetatile 11, 7, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set6::
	setflag FLAG_JOHTO_A7_SHUTTER_6
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open6

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear6::
	clearflag FLAG_JOHTO_A7_SHUTTER_6
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut6

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open6::
	setmetatile 2, 6, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 3, 6, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 2, 7, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 3, 7, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut6::
	setmetatile 2, 6, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 3, 6, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 2, 7, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	setmetatile 3, 7, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set7::
	setflag FLAG_JOHTO_A7_SHUTTER_7
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open7

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear7::
	clearflag FLAG_JOHTO_A7_SHUTTER_7
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut7

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open7::
	setmetatile 2, 10, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 3, 10, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 2, 11, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 3, 11, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut7::
	setmetatile 2, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 3, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 2, 11, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	setmetatile 3, 11, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set8::
	setflag FLAG_JOHTO_A7_SHUTTER_8
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open8

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear8::
	clearflag FLAG_JOHTO_A7_SHUTTER_8
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut8

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open8::
	setmetatile 10, 10, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 11, 10, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 10, 11, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 11, 11, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut8::
	setmetatile 10, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 11, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 10, 11, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	setmetatile 11, 11, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set9::
	setflag FLAG_JOHTO_A7_SHUTTER_9
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open9

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear9::
	clearflag FLAG_JOHTO_A7_SHUTTER_9
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut9

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open9::
	setmetatile 16, 10, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 17, 10, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 16, 11, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 17, 11, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut9::
	setmetatile 16, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 17, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 16, 11, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	setmetatile 17, 11, METATILE_Johto_Hideout_SW_SHUTTER, TRUE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set10::
	setflag FLAG_JOHTO_A7_SHUTTER_10
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open10

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear10::
	clearflag FLAG_JOHTO_A7_SHUTTER_10
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut10

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open10::
	setmetatile 12, 6, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 13, 6, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 12, 7, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 13, 7, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 12, 8, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 13, 8, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 12, 9, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 13, 9, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut10::
	setmetatile 12, 6, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 13, 6, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 12, 7, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 13, 7, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 12, 8, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 13, 8, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 12, 9, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 13, 9, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set11::
	setflag FLAG_JOHTO_A7_SHUTTER_11
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open11

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear11::
	clearflag FLAG_JOHTO_A7_SHUTTER_11
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut11

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open11::
	setmetatile 6, 6, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 7, 6, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 6, 7, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 7, 7, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 6, 8, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 7, 8, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 6, 9, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 7, 9, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut11::
	setmetatile 6, 6, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 7, 6, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 6, 7, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 7, 7, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 6, 8, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 7, 8, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 6, 9, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 7, 9, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set12::
	setflag FLAG_JOHTO_A7_SHUTTER_12
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open12

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear12::
	clearflag FLAG_JOHTO_A7_SHUTTER_12
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut12

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open12::
	setmetatile 12, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 13, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 12, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 13, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 12, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 13, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 12, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 13, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut12::
	setmetatile 12, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 13, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 12, 11, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 13, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 12, 12, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 13, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 12, 13, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 13, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set13::
	setflag FLAG_JOHTO_A7_SHUTTER_13
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open13

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear13::
	clearflag FLAG_JOHTO_A7_SHUTTER_13
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut13

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open13::
	setmetatile 6, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 7, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 6, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 7, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 6, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 7, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 6, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 7, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut13::
	setmetatile 6, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 7, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 6, 11, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 7, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 6, 12, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 7, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 6, 13, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 7, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set14::
	setflag FLAG_JOHTO_A7_SHUTTER_14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open14

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear14::
	clearflag FLAG_JOHTO_A7_SHUTTER_14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut14

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Open14::
	setmetatile 18, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 19, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 18, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 19, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 18, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 19, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 18, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 19, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Shut14::
	setmetatile 18, 10, METATILE_Johto_Hideout_SW_CAP_W, TRUE
	setmetatile 19, 10, METATILE_Johto_Hideout_SW_CAP_E, TRUE
	setmetatile 18, 11, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 19, 11, METATILE_Johto_Hideout_SW_FACE, TRUE
	setmetatile 18, 12, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 19, 12, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	setmetatile 18, 13, METATILE_Johto_Hideout_SW_VSHUTTER, TRUE
	setmetatile 19, 13, METATILE_Johto_Hideout_SW_FLOOR, FALSE
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position0::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear4
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear5
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear6
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear7
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear8
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear9
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear13
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position1::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set4
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set13
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear9
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position2::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set5
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear8
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear13
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position3::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set6
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set13
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear7
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position4::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set7
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear6
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear13
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position5::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set8
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set13
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear5
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear14
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position6::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set9
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set14
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear4
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear13
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Position7::
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear4
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear5
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set6
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear7
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set8
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set9
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear10
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set11
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set12
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Clear13
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_Set14
	setvar VAR_JOHTO_A7_SWITCH_POSITION, 6
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_Redraw

@ SILVER in the corridor (Crystal's UndergroundRivalScene1 and 2). He holds the starter that is strong
@ against the player's; with no Johto starter chosen Crystal's default is the TOTODILE team.
GoldenrodUndergroundSwitchRoomEntrances_EventScript_Rival1::
	lockall
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalEnters
	applymovement LOCALID_GOLDENROD_SWITCH_ROOM_RIVAL, GoldenrodUndergroundSwitchRoomEntrances_Movement_Approach1
	waitmovement 0
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalBattle
	applymovement LOCALID_GOLDENROD_SWITCH_ROOM_RIVAL, GoldenrodUndergroundSwitchRoomEntrances_Movement_Retreat1
	waitmovement 0
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalLeaves

GoldenrodUndergroundSwitchRoomEntrances_EventScript_Rival2::
	lockall
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalEnters
	applymovement LOCALID_GOLDENROD_SWITCH_ROOM_RIVAL, GoldenrodUndergroundSwitchRoomEntrances_Movement_Approach2
	waitmovement 0
	call GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalBattle
	applymovement LOCALID_GOLDENROD_SWITCH_ROOM_RIVAL, GoldenrodUndergroundSwitchRoomEntrances_Movement_Retreat2
	waitmovement 0
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalLeaves

GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalEnters::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 1
	playse SE_EXIT
	clearflag FLAG_JOHTO_HIDE_RIVAL_GOLDENROD_UNDERGROUND
	addobject LOCALID_GOLDENROD_SWITCH_ROOM_RIVAL
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalBattle::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalBeforeText, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, GoldenrodUndergroundSwitchRoomEntrances_EventScript_BattleChikorita
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, GoldenrodUndergroundSwitchRoomEntrances_EventScript_BattleCyndaquil
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_4_TOTODILE, GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalWinText
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalAfter

GoldenrodUndergroundSwitchRoomEntrances_EventScript_BattleChikorita::
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_4_CHIKORITA, GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalWinText
	goto GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalAfter

GoldenrodUndergroundSwitchRoomEntrances_EventScript_BattleCyndaquil::
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_4_CYNDAQUIL, GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalWinText
GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalAfter::
	playbgm MUS_GSC_RIVAL_AFTER, FALSE
	msgbox GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalAfterText, MSGBOX_DEFAULT
	closemessage
	return

GoldenrodUndergroundSwitchRoomEntrances_EventScript_RivalLeaves::
	playse SE_EXIT
	removeobject LOCALID_GOLDENROD_SWITCH_ROOM_RIVAL
	setvar VAR_JOHTO_A7_UNDERGROUND_RIVAL, 1
	fadedefaultbgm
	releaseall
	end

GoldenrodUndergroundSwitchRoomEntrances_ObjectEvent::
	end

GoldenrodUndergroundSwitchRoomEntrances_Movement_Approach1:
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

GoldenrodUndergroundSwitchRoomEntrances_Movement_Approach2:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

GoldenrodUndergroundSwitchRoomEntrances_Movement_Retreat1:
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

GoldenrodUndergroundSwitchRoomEntrances_Movement_Retreat2:
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Switch1:
	.string "It's labeled SWITCH 1.$"

GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OffTurnOn:
	.string "It's OFF. Turn it ON?$"

GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_OnTurnOff:
	.string "It's ON. Turn it OFF?$"

GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Switch2:
	.string "It's labeled SWITCH 2.$"

GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Switch3:
	.string "It's labeled SWITCH 3.$"

GoldenrodUndergroundSwitchRoomEntrances_Text_SwitchRoomText_Emergency:
	.string "It's labeled EMERGENCY.$"

GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalBeforeText:
	.string "Hold it!\p"
	.string "I saw you, so I tailed you.\p"
	.string "I don't need you underfoot while I take\n"
	.string "care of TEAM ROCKET.\p"
	.string "…Wait a second. You beat me before,\n"
	.string "didn't you?\p"
	.string "That was just a fluke.\p"
	.string "But I repay my debts!$"

GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalWinText:
	.string "…Why… Why do I lose?\p"
	.string "I've assembled the toughest POKéMON.\p"
	.string "I didn't ease up on the gas.\p"
	.string "So why do I lose?$"

GoldenrodUndergroundSwitchRoomEntrances_Text_UndergroundRivalAfterText:
	.string "…I don't understand…\p"
	.string "Is what that LANCE guy said true?\p"
	.string "That I don't treat POKéMON properly?\p"
	.string "Love…\p"
	.string "Trust…\p"
	.string "Are they really what I lack?\p"
	.string "Are they keeping me from winning?\p"
	.string "I… I just don't understand.\p"
	.string "But it's not going to end here.\p"
	.string "Not now. Not because of this.\p"
	.string "I won't give up my dream of becoming the\n"
	.string "world's best POKéMON trainer!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUndergroundSwitchRoomEntrances, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): GoldenrodUndergroundSwitchRoomEntrancesNoop1Scene, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE
@ Crystal scene script not ported (story state): GoldenrodUndergroundSwitchRoomEntrancesNoop2Scene, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback
@ Crystal trigger not placed: (19, 4) SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE -> UndergroundRivalScene1
@ Crystal trigger not placed: (19, 5) SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE -> UndergroundRivalScene2

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan::
	trainerbattle_single TRAINER_JOHTO_BURGLAR_DUNCAN, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanBeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie::
	trainerbattle_single TRAINER_JOHTO_BURGLAR_EDDIE, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieBeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_13, GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM13BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM13AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_11, GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM11BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM11AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_25, GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM25BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM25AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_3, GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntF3BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntF3AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TeacherScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_TeacherText, MSGBOX_NPC
	end

GoldenrodUndergroundSwitchRoomEntrances_SuperNerdScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_SuperNerdText, MSGBOX_NPC
	end

GoldenrodUndergroundSwitchRoomEntrances_SmokeBall::
	finditem ITEM_SMOKE_BALL
	end

GoldenrodUndergroundSwitchRoomEntrances_FullHeal::
	finditem ITEM_FULL_HEAL
	end

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText:
	.string "Fork over your goodies!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanBeatenText:
	.string "Mercy!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanAfterBattleText:
	.string "Steal and sell! That's basic in crime,\n"
	.string "kid!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText:
	.string "They ditched this project before they\n"
	.string "finished.\p"
	.string "I'm searching for leftover loot.$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieBeatenText:
	.string "Over the top!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieAfterBattleText:
	.string "UNDERGROUND WAREHOUSE?\n"
	.string "What do you want to go there for?\p"
	.string "There's nothing down there.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText:
	.string "I don't care if you're lost.\p"
	.string "You show up here, you're nothing but a\n"
	.string "victim!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13BeatenText:
	.string "Urk! Yeah, think you're cool, huh?$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13AfterBattleText:
	.string "You must have ice in your veins to dis\n"
	.string "TEAM ROCKET.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText:
	.string "Open one shutter, another closes.\p"
	.string "Bet you can't get where you want!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11BeatenText:
	.string "Drat! I was sunk by indecision!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11AfterBattleText:
	.string "I'm confused too… The switch on the end\n"
	.string "is the one to press first, but…$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText:
	.string "Kwahaha!\p"
	.string "Confounded by the shutters, are we?\p"
	.string "I'll let you in on a secret if you can\n"
	.string "beat me!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25BeatenText:
	.string "Uwww… I blew it.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25AfterBattleText:
	.string "All right. A hint!\p"
	.string "Change the order of switching.\p"
	.string "That'll change the ways the shutters\n"
	.string "open and close.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText:
	.string "Are you lost? No, you can't be.\p"
	.string "You don't have that scared look.\p"
	.string "I'll give you something to be scared\n"
	.string "about!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3BeatenText:
	.string "How could you?$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3AfterBattleText:
	.string "Go wherever you'd like! Get lost! See if\n"
	.string "I care!$"

GoldenrodUndergroundSwitchRoomEntrances_TeacherText:
	.string "There are some shops downstairs…\p"
	.string "But there are also trainers.\p"
	.string "I'm scared to go down there.$"

GoldenrodUndergroundSwitchRoomEntrances_SuperNerdText:
	.string "I was challenged to a battle\n"
	.string "downstairs.\p"
	.string "It's rough down there. You'd better be\n"
	.string "careful.$"
@ END ditto:import_crystal_events
