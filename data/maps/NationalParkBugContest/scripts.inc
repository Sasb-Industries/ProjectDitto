
@ ---- Project Ditto: area 3b, the Bug-Catching Contest ----

@ Called when the step counter reaches zero (src/ditto_bug_contest.c, DittoBugContestTakeStep).
DittoBugContest_EventScript_TimeUp::
	lockall
	playse SE_DING_DONG
	msgbox DittoBugContest_Text_TimeUp, MSGBOX_DEFAULT
	goto DittoBugContest_EventScript_ToResults

@ Run after every contest battle that ends in the park (src/battle_setup.c, CB2_EndBugContestBattle).
@ DittoBugContestAfterBattle files a catch: VAR_RESULT is 1 for the first catch, 2 to ask about a swap,
@ and VAR_0x8004 is 1 when there are no PARK BALLS left.
DittoBugContest_EventScript_AfterBattle::
	lockall
	special DittoBugContestAfterBattle
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_eq VAR_RESULT, 2, DittoBugContest_AskSwap
DittoBugContest_AfterBattleCheckBalls:
	goto_if_eq VAR_0x800A, 1, DittoBugContest_OutOfBalls
	releaseall
	end

DittoBugContest_AskSwap:
	msgbox DittoBugContest_Text_AlreadyCaught, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DittoBugContest_SwapMons
	goto DittoBugContest_AfterBattleCheckBalls

DittoBugContest_SwapMons:
	special DittoBugContestKeepNew
	goto DittoBugContest_AfterBattleCheckBalls

DittoBugContest_OutOfBalls:
	playse SE_DING_DONG
	msgbox DittoBugContest_Text_ContestIsOver, MSGBOX_DEFAULT
	goto DittoBugContest_EventScript_ToResults

DittoBugContest_EventScript_ToResults::
	closemessage
	special DittoBugContestFinish
	warp MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 5
	waitstate
	end

DittoBugContest_EventScript_Fainted::
	lockall
	msgbox DittoBugContest_Text_ContestIsOver, MSGBOX_DEFAULT
	goto DittoBugContest_EventScript_ToResults

DittoBugContest_Text_TimeUp:
	.string "ANNOUNCER: BEEEP!\p"
	.string "Time's up!$"
DittoBugContest_Text_ContestIsOver:
	.string "ANNOUNCER: The Contest is over!$"
@ Project Ditto: NEW LINE for Sasha's review (Crystal shows a STOCK / THIS screen of both Pokemon; this is the same information as text)
DittoBugContest_Text_AlreadyCaught:
	.string "You already caught a {STR_VAR_1}.\p"
	.string "STOCK: {STR_VAR_2}\n"
	.string "THIS: {STR_VAR_3}\p"
	.string "Switch POKéMON?$"

NationalParkBugContest_TrainerTipsSign::
	msgbox NationalParkBugContest_Text_Tips, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review
NationalParkBugContest_Text_Tips:
	.string "TRAINER TIPS\p"
	.string "In the Bug-Catching Contest, a catch\n"
	.string "with lots of HP left scores higher.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for NationalParkBugContest, translated by tools/ditto/import_crystal_events.py.

NationalParkBugContest_MapScripts::
	.byte 0

NationalParkBugContest_BugCatchingContestant1AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant1AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant2AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant2AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant3AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant3AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant4AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant4AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant5AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant5AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant6AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant6AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant7AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant7AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant8AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant8AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant9AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant9AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_BugCatchingContestant10AScript::
	lock
	faceplayer
	msgbox NationalParkBugContest_BugCatchingContestant10AText, MSGBOX_DEFAULT
	release
	end

NationalParkBugContest_ParlyzHeal::
	finditem ITEM_ZINC
	end

NationalParkBugContest_RelaxationSquareSign::
	msgbox NationalParkBugContest_RelaxationSquareText, MSGBOX_SIGN
	end

NationalParkBugContest_BattleNoticeSign::
	msgbox NationalParkBugContest_BattleNoticeText, MSGBOX_SIGN
	end

NationalParkBugContest_BugCatchingContestant1AText:
	.string "DON: I'm going to win! Don't bother me.$"

NationalParkBugContest_BugCatchingContestant2AText:
	.string "ED: My PARASECT puts POKéMON to sleep\n"
	.string "with SPORE.$"

NationalParkBugContest_BugCatchingContestant3AText:
	.string "NICK: I'm raising fast POKéMON for\n"
	.string "battles.$"

NationalParkBugContest_BugCatchingContestant4AText:
	.string "WILLIAM: I'm not concerned about\n"
	.string "winning.\p"
	.string "I'm just looking for rare POKéMON.$"

NationalParkBugContest_BugCatchingContestant5AText:
	.string "BENNY: Ssh! You'll scare off SCYTHER.\p"
	.string "I'll talk to you later.$"

NationalParkBugContest_BugCatchingContestant6AText:
	.string "BARRY: You should weaken bug POKéMON\n"
	.string "first, then throw a BALL.$"

NationalParkBugContest_BugCatchingContestant7AText:
	.string "CINDY: I love bug POKéMON.\p"
	.string "I guess you must like them too.$"

NationalParkBugContest_BugCatchingContestant8AText:
	.string "JOSH: I've been collecting bug POKéMON\n"
	.string "since I was just a baby.\p"
	.string "There's no way I'm going to lose!$"

NationalParkBugContest_BugCatchingContestant9AText:
	.string "SAMUEL: If you've got the time to chat,\n"
	.string "go find some bug POKéMON.$"

NationalParkBugContest_BugCatchingContestant10AText:
	.string "KIPP: I've studied about bug POKéMON a\n"
	.string "lot.\p"
	.string "I'm going to win for sure.$"

NationalParkBugContest_RelaxationSquareText:
	.string "RELAXATION SQUARE NATIONAL PARK$"

NationalParkBugContest_BattleNoticeText:
	.string "What is this notice?\p"
	.string "Please battle only in the grass.\p"
	.string "NATIONAL PARK WARDEN'S OFFICE$"
@ END ditto:import_crystal_events
