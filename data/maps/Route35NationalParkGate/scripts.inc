@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route35NationalParkGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route35NationalParkGateNoop1Scene, SCENE_ROUTE35NATIONALPARKGATE_NOOP
@ Crystal scene script not ported (story state): Route35NationalParkGateNoop2Scene, SCENE_ROUTE35NATIONALPARKGATE_UNUSED
@ Crystal scene script not ported (story state): Route35NationalParkGateLeaveContestEarlyScene, SCENE_ROUTE35NATIONALPARKGATE_LEAVE_CONTEST_EARLY
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route35NationalParkGateCheckIfContestRunningCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route35NationalParkGateCheckIfContestAvailableCallback

Route35NationalParkGate_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special ContestDropOffMons; Crystal Route35OfficerScriptContest)
Route35NationalParkGate_Route35OfficerScriptContest::
	msgbox Route35NationalParkGate_Officer1AskToParticipateText_Placeholder, MSGBOX_NPC
	end

Route35NationalParkGate_YoungsterScript::
	msgbox Route35NationalParkGate_YoungsterText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal Route35NationalParkGateOfficerScript)
Route35NationalParkGate_OfficerScript::
	msgbox Route35NationalParkGate_Officer1WeHoldContestsText_Placeholder, MSGBOX_NPC
	end

Route35NationalParkGate_BugCatchingContestExplanationSign::
	msgbox Route35NationalParkGate_BugCatchingContestExplanationText, MSGBOX_SIGN
	end

Route35NationalParkGate_Officer1AskToParticipateText_Placeholder:
	.string "Today's … . That means the Bug-Catching\n"
	.string "Contest is on today.$"

Route35NationalParkGate_YoungsterText:
	.string "When is the next Bug-Catching Contest\n"
	.string "going to be?$"

Route35NationalParkGate_Officer1WeHoldContestsText_Placeholder:
	.string "We hold Contests regularly in the PARK.\n"
	.string "You should give it a shot.$"

Route35NationalParkGate_BugCatchingContestExplanationText:
	.string "The Bug-Catching Contest is held on\n"
	.string "Tuesday, Thursday and Saturday.\p"
	.string "Not only do you earn a prize just for\n"
	.string "participating, you also get to keep the\l"
	.string "bug POKéMON you may have at the end of\l"
	.string "the contest.$"
@ END ditto:import_crystal_events
