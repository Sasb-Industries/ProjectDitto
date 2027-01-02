
@ ---- Project Ditto: area 3b, the Bug-Catching Contest (hand-written; the shared scripts are in
@ Route36NationalParkGate/scripts.inc and src/ditto_bug_contest.c) ----

Route35NationalParkGate_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route35NationalParkGate_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route35NationalParkGate_OnFrame
	.byte 0

@ The contest is on every day, so both officers and the youngster stand here always (Crystal swaps them by weekday).
Route35NationalParkGate_OnTransition:
	clearflag FLAG_JOHTO_HIDE_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	clearflag FLAG_JOHTO_HIDE_ROUTE_35_NATIONAL_PARK_GATE_YOUNGSTER
	clearflag FLAG_JOHTO_HIDE_ROUTE_35_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	special DittoBugContestGateSetup
	copyvar VAR_TEMP_1, VAR_RESULT
	end

Route35NationalParkGate_OnFrame:
	map_script_2 VAR_TEMP_1, 1, Route35NationalParkGate_LeavingContestEarly
	map_script_2 VAR_TEMP_1, 2, Route35NationalParkGate_ResultsDue
	.2byte 0

@ Crystal's Route35NationalParkGateLeavingContestEarlyScript
Route35NationalParkGate_LeavingContestEarly::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement OBJ_EVENT_ID_PLAYER, Route35NationalParkGate_Movement_ApproachOfficer
	waitmovement 0
	turnobject 1, DIR_EAST
	call DittoBugContest_AskToFinish
	goto_if_eq VAR_RESULT, NO, Route35NationalParkGate_GoBackToContest
	msgbox Route35NationalParkGate_Text_WaitAtNorthGate, MSGBOX_DEFAULT
	closemessage
	special DittoBugContestFinish
	warp MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 5
	waitstate
	end

Route35NationalParkGate_GoBackToContest::
	msgbox Route35NationalParkGate_Text_OkGoFinish, MSGBOX_DEFAULT
	closemessage
	warp MAP_NATIONAL_PARK_BUG_CONTEST, 2
	waitstate
	end

@ The results are always judged at the Route 36 gate.
Route35NationalParkGate_ResultsDue::
	lockall
	setvar VAR_TEMP_1, 0
	warp MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 5
	waitstate
	end

Route35NationalParkGate_Movement_ApproachOfficer:
	walk_down
	face_left
	step_end

@ Crystal's Route35OfficerScriptContest
Route35NationalParkGate_Route35OfficerScriptContest::
	lock
	faceplayer
	call DittoBugContest_OfficerOffer
	goto_if_eq VAR_RESULT, 0, Route35NationalParkGate_OfficerDone
	closemessage
	playse SE_EXIT
	warp MAP_NATIONAL_PARK_BUG_CONTEST, 2
	waitstate
	end

Route35NationalParkGate_OfficerDone::
	release
	end

@ Crystal's Route35NationalParkGateOfficerScript (the second officer)
Route35NationalParkGate_OfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_BUG_CONTEST_DONE_TODAY, Route35NationalParkGate_OfficerContestOver
	msgbox Route35NationalParkGate_Text_WeHoldContests, MSGBOX_DEFAULT
	release
	end

Route35NationalParkGate_OfficerContestOver::
	call DittoBugContest_ContestHasConcluded
	release
	end

@ Crystal's BugCatchingContestExplanationSign (the text is the one in Route36NationalParkGate/scripts.inc)
Route35NationalParkGate_BugCatchingContestExplanationSign::
	msgbox DittoBugContest_Text_ExplanationSign, MSGBOX_SIGN
	end

Route35NationalParkGate_Text_WaitAtNorthGate:
	.string "OK. Please wait at the North Gate for\n"
	.string "the announcement of the winners.$"
Route35NationalParkGate_Text_OkGoFinish:
	.string "OK. Please get back outside and finish\n"
	.string "up.$"

Route35NationalParkGate_Text_WeHoldContests:
	.string "We hold Contests regularly in the PARK.\n"
	.string "You should give it a shot.$"

Route35NationalParkGate_YoungsterScript::
	msgbox Route35NationalParkGate_Text_Youngster, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
Route35NationalParkGate_Text_Youngster:
	.string "I come to every Bug-Catching Contest.\p"
	.string "They're on every day, so I'm always\n"
	.string "here.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route35NationalParkGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route35NationalParkGateNoop1Scene, SCENE_ROUTE35NATIONALPARKGATE_NOOP
@ Crystal scene script not ported (story state): Route35NationalParkGateNoop2Scene, SCENE_ROUTE35NATIONALPARKGATE_UNUSED
@ Crystal scene script not ported (story state): Route35NationalParkGateLeaveContestEarlyScene, SCENE_ROUTE35NATIONALPARKGATE_LEAVE_CONTEST_EARLY
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route35NationalParkGateCheckIfContestRunningCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route35NationalParkGateCheckIfContestAvailableCallback
@ END ditto:import_crystal_events
