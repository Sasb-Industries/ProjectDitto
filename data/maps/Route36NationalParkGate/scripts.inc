@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route36NationalParkGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route36NationalParkGateNoop1Scene, SCENE_ROUTE36NATIONALPARKGATE_NOOP
@ Crystal scene script not ported (story state): Route36NationalParkGateNoop2Scene, SCENE_ROUTE36NATIONALPARKGATE_UNUSED
@ Crystal scene script not ported (story state): Route36NationalParkGateLeaveContestEarlyScene, SCENE_ROUTE36NATIONALPARKGATE_LEAVE_CONTEST_EARLY
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route36NationalParkGateCheckIfContestRunningCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route36NationalParkGateCheckIfContestAvailableCallback

Route36NationalParkGate_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special ContestDropOffMons; Crystal Route36OfficerScriptContest)
Route36NationalParkGate_Route36OfficerScriptContest::
	msgbox Route36NationalParkGate_Officer1AskToParticipateText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant1BScript)
Route36NationalParkGate_BugCatchingContestant1BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant1BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant2BScript)
Route36NationalParkGate_BugCatchingContestant2BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant2BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant3BScript)
Route36NationalParkGate_BugCatchingContestant3BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant3BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant4BScript)
Route36NationalParkGate_BugCatchingContestant4BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant4BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant5BScript)
Route36NationalParkGate_BugCatchingContestant5BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant5BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant6BScript)
Route36NationalParkGate_BugCatchingContestant6BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant6BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant7BScript)
Route36NationalParkGate_BugCatchingContestant7BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant7BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant8BScript)
Route36NationalParkGate_BugCatchingContestant8BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant8BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant9BScript)
Route36NationalParkGate_BugCatchingContestant9BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant9BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BugCatchingContestant10BScript)
Route36NationalParkGate_BugCatchingContestant10BScript::
	msgbox Route36NationalParkGate_BugCatchingContestant10BText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route36NationalParkGateOfficerScript)
Route36NationalParkGate_OfficerScript::
	msgbox Route36NationalParkGate_Officer1SomeMonOnlySeenInParkText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (missing script BugCatchingContestExplanationSign; Crystal BugCatchingContestExplanationSign)
Route36NationalParkGate_BugCatchingContestExplanationSign::
	end

Route36NationalParkGate_Officer1AskToParticipateText_Placeholder:
	.string "Today's … . That means the Bug-Catching\n"
	.string "Contest is on today.$"

Route36NationalParkGate_BugCatchingContestant1BText_Placeholder:
	.string "DON: Wow, you beat me. You're pretty\n"
	.string "good.$"

Route36NationalParkGate_BugCatchingContestant2BText_Placeholder:
	.string "ED: I envy you. I just couldn't do it\n"
	.string "this time.$"

Route36NationalParkGate_BugCatchingContestant3BText_Placeholder:
	.string "NICK: Well done! I'm going to raise my\n"
	.string "POKéMON better.$"

Route36NationalParkGate_BugCatchingContestant4BText_Placeholder:
	.string "WILLIAM: You're the winner? What did\n"
	.string "you catch?$"

Route36NationalParkGate_BugCatchingContestant5BText_Placeholder:
	.string "BENNY: Congrats! You have earned my\n"
	.string "respect!$"

Route36NationalParkGate_BugCatchingContestant6BText_Placeholder:
	.string "BARRY: That POKé MON you caught… it's\n"
	.string "awesome!$"

Route36NationalParkGate_BugCatchingContestant7BText_Placeholder:
	.string "CINDY: You won? That's great!$"

Route36NationalParkGate_BugCatchingContestant8BText_Placeholder:
	.string "JOSH: I… I can't believe I lost at\n"
	.string "bug-catching…$"

Route36NationalParkGate_BugCatchingContestant9BText_Placeholder:
	.string "SAMUEL: Next time, I'm going to win.$"

Route36NationalParkGate_BugCatchingContestant10BText_Placeholder:
	.string "KIPP: Could you give me some tips?$"

Route36NationalParkGate_Officer1SomeMonOnlySeenInParkText_Placeholder:
	.string "Some POKéMON can only be seen in the\n"
	.string "PARK.$"
@ END ditto:import_crystal_events
