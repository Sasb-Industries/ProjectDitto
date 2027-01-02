
@ Project Ditto: the gate's attendant, behind the counter. Nobody blocks the road into JOHTO: without
@ WATERFALL it simply ends at TOHJO FALLS (Route 27). The attendant says so when talked to, and calls it out
@ once a visit to a traveller heading for the ROUTE 26 door without HM07.
VictoryRoadGate_EventScript_Attendant::
	lock
	faceplayer
	checkitem ITEM_HM07
	goto_if_eq VAR_RESULT, FALSE, VictoryRoadGate_EventScript_AttendantNoWaterfall
	checkpartymove MOVE_WATERFALL
	goto_if_eq VAR_RESULT, PARTY_SIZE, VictoryRoadGate_EventScript_AttendantNotTaught
	msgbox VictoryRoadGate_Text_AttendantSafeTravels
	release
	end

VictoryRoadGate_EventScript_AttendantNotTaught::
	msgbox VictoryRoadGate_Text_AttendantTeachIt
	release
	end

VictoryRoadGate_EventScript_AttendantNoWaterfall::
	msgbox VictoryRoadGate_Text_AttendantNoWaterfall
	@ BILL has HM07 for a player with BLAINE's badge.
	call_if_set FLAG_BADGE_KANTO_7_GET, VictoryRoadGate_EventScript_AttendantBill
	release
	end

VictoryRoadGate_EventScript_AttendantBill::
	msgbox VictoryRoadGate_Text_AttendantBill
	return

VictoryRoadGate_EventScript_CallOut::
	lockall
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_ne VAR_RESULT, DIR_SOUTH, VictoryRoadGate_EventScript_CallOutDone
	checkitem ITEM_HM07
	goto_if_eq VAR_RESULT, TRUE, VictoryRoadGate_EventScript_CallOutDone
	setvar VAR_TEMP_1, 1
	playse SE_PIN
	applymovement LOCALID_VICTORY_ROAD_GATE_ATTENDANT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox VictoryRoadGate_Text_AttendantCallOut
	closemessage
VictoryRoadGate_EventScript_CallOutDone::
	releaseall
	end

@ Project Ditto: NEW LINE for Sasha's review
VictoryRoadGate_Text_AttendantCallOut:
	.string "Off to JOHTO? Just so you know, the\n"
	.string "road ends at TOHJO FALLS.\p"
	.string "You can't get past without a POKéMON\n"
	.string "that can climb a waterfall.$"

@ Project Ditto: NEW LINE for Sasha's review
VictoryRoadGate_Text_AttendantNoWaterfall:
	.string "Welcome to the LEAGUE's reception\n"
	.string "gate!\p"
	.string "The road west runs into TOHJO FALLS,\n"
	.string "and it ends there unless you can\l"
	.string "climb a waterfall.\p"
	.string "It's a long way to walk for a dead\n"
	.string "end, so I like people to know.$"

@ Project Ditto: NEW LINE for Sasha's review
VictoryRoadGate_Text_AttendantBill:
	.string "Oh, and BILL was asking after you.\n"
	.string "Try CINNABAR's POKéMON CENTER.$"

@ Project Ditto: NEW LINE for Sasha's review
VictoryRoadGate_Text_AttendantTeachIt:
	.string "You've got HM07 WATERFALL!\p"
	.string "Teach it to a POKéMON before you try\n"
	.string "TOHJO FALLS.$"

@ Project Ditto: NEW LINE for Sasha's review
VictoryRoadGate_Text_AttendantSafeTravels:
	.string "JOHTO's through the south door.\p"
	.string "TOHJO FALLS won't stop you.\n"
	.string "Safe travels!$"

@ Project Ditto: keeps Route 28 and Mt. Silver shut until the Hoenn league is
@ beaten (FLAG_SYS_GAME_CLEAR is his hide flag). He stands in the one-tile passage into
@ the west room, so the Route 28 door cannot be reached past him.
VictoryRoadGate_EventScript_MtSilverGuard::
	msgbox VictoryRoadGate_Text_MtSilverClosed, MSGBOX_NPC
	end

@ Project Ditto: Crystal's north door to Victory Road is walled off.
VictoryRoadGate_EventScript_SealedPassage::
	msgbox VictoryRoadGate_Text_SealedPassage, MSGBOX_SIGN
	end

VictoryRoadGate_Text_JohtoGuardNeedBadges:
	.string "Beyond this gate lies JOHTO.\p"
	.string "Only TRAINERS with seven KANTO\n"
	.string "GYM BADGES may pass this way.\p"
	.string "Come back when you have earned\n"
	.string "them.$"

@ Project Ditto: NEW LINE for Sasha's review
VictoryRoadGate_Text_JohtoGuardNeedWaterfall:
	.string "Seven KANTO BADGES! But the way\n"
	.string "home from JOHTO is up a waterfall.\p"
	.string "Come back once you carry\n"
	.string "HM07 WATERFALL.$"

VictoryRoadGate_Text_JohtoGuardWayIsOpen:
	.string "Oh! Seven KANTO BADGES!\p"
	.string "The way to JOHTO is open.\n"
	.string "Go on through, and good luck!$"

VictoryRoadGate_Text_MtSilverClosed:
	.string "The road beyond leads to\n"
	.string "ROUTE 28 and MT. SILVER.\p"
	.string "It is closed to all but\n"
	.string "CHAMPIONS. Sorry!$"

VictoryRoadGate_Text_SealedPassage:
	.string "The old passage beyond has\n"
	.string "been sealed off.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VictoryRoadGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): VictoryRoadGateNoop1Scene, SCENE_VICTORYROADGATE_BADGE_CHECK
@ Crystal scene script not ported (story state): VictoryRoadGateNoop2Scene, SCENE_VICTORYROADGATE_NOOP
@ Crystal trigger not placed: (10, 11) SCENE_VICTORYROADGATE_BADGE_CHECK -> VictoryRoadGateBadgeCheckScript

VictoryRoadGate_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
