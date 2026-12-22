
@ Project Ditto placeholder: the guard between the gate's hall and the Route 26 door.
@ He lets the player into Johto once all seven of Kanto's first badges are earned and
@ HM07 WATERFALL is in the bag (the walk back from New Bark needs it; a Pokémon need
@ not have learned it yet), then leaves for good (FLAG_DITTO_JOHTO_GATE_OPEN is his
@ hide flag).
VictoryRoadGate_EventScript_JohtoGuard::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE_KANTO_1_GET, VictoryRoadGate_EventScript_JohtoGuardNeedBadges
	goto_if_unset FLAG_BADGE_KANTO_2_GET, VictoryRoadGate_EventScript_JohtoGuardNeedBadges
	goto_if_unset FLAG_BADGE_KANTO_3_GET, VictoryRoadGate_EventScript_JohtoGuardNeedBadges
	goto_if_unset FLAG_BADGE_KANTO_4_GET, VictoryRoadGate_EventScript_JohtoGuardNeedBadges
	goto_if_unset FLAG_BADGE_KANTO_5_GET, VictoryRoadGate_EventScript_JohtoGuardNeedBadges
	goto_if_unset FLAG_BADGE_KANTO_6_GET, VictoryRoadGate_EventScript_JohtoGuardNeedBadges
	goto_if_unset FLAG_BADGE_KANTO_7_GET, VictoryRoadGate_EventScript_JohtoGuardNeedBadges
	checkitem ITEM_HM07
	goto_if_eq VAR_RESULT, FALSE, VictoryRoadGate_EventScript_JohtoGuardNeedWaterfall
	msgbox VictoryRoadGate_Text_JohtoGuardWayIsOpen, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DITTO_JOHTO_GATE_OPEN
	applymovement LOCALID_VICTORY_ROAD_GATE_JOHTO_GUARD, VictoryRoadGate_Movement_JohtoGuardLeaves
	waitmovement 0
	removeobject LOCALID_VICTORY_ROAD_GATE_JOHTO_GUARD
	release
	end

VictoryRoadGate_EventScript_JohtoGuardNeedBadges::
	msgbox VictoryRoadGate_Text_JohtoGuardNeedBadges, MSGBOX_DEFAULT
	release
	end

VictoryRoadGate_EventScript_JohtoGuardNeedWaterfall::
	msgbox VictoryRoadGate_Text_JohtoGuardNeedWaterfall, MSGBOX_DEFAULT
	release
	end

VictoryRoadGate_Movement_JohtoGuardLeaves:
	walk_down
	walk_down
	walk_down
	step_end

@ Project Ditto placeholder: keeps Route 28 and Mt. Silver shut until the Hoenn league is
@ beaten (FLAG_SYS_GAME_CLEAR is his hide flag). He stands in the one-tile passage into
@ the west room, so the Route 28 door cannot be reached past him.
VictoryRoadGate_EventScript_MtSilverGuard::
	msgbox VictoryRoadGate_Text_MtSilverClosed, MSGBOX_NPC
	end

@ Project Ditto placeholder: Crystal's north door to Victory Road is walled off.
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
