
@ ---- Project Ditto: area 3b, the Bug-Catching Contest (hand-written; see src/ditto_bug_contest.c) ----
@ The scripts shared by the two gates and the park are here and are global (DittoBugContest_*).

Route36NationalParkGate_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route36NationalParkGate_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route36NationalParkGate_OnFrame
	.byte 0

@ The contest is on any day, so Crystal's day-of-week officers swap is dropped: both officers always stand
@ here. The contestants' B objects are shown only for the results (DittoBugContestGateSetup).
Route36NationalParkGate_OnTransition:
	clearflag FLAG_JOHTO_HIDE_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_CONTEST_DAY
	clearflag FLAG_JOHTO_HIDE_ROUTE_36_NATIONAL_PARK_GATE_OFFICER_NOT_CONTEST_DAY
	special DittoBugContestGateSetup
	copyvar VAR_TEMP_1, VAR_RESULT
	end

Route36NationalParkGate_OnFrame:
	map_script_2 VAR_TEMP_1, 1, Route36NationalParkGate_LeavingContestEarly
	map_script_2 VAR_TEMP_1, 2, Route36NationalParkGate_Results
	.2byte 0

@ Crystal's Route36NationalParkGateLeavingContestEarlyScript
Route36NationalParkGate_LeavingContestEarly::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call DittoBugContest_AskToFinish
	goto_if_eq VAR_RESULT, NO, Route36NationalParkGate_GoBackToContest
	msgbox Route36NationalParkGate_Text_WaitHereForAnnouncement, MSGBOX_DEFAULT
	closemessage
	special DittoBugContestFinish
	warp MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 5
	waitstate
	end

Route36NationalParkGate_GoBackToContest::
	msgbox Route36NationalParkGate_Text_OkGoFinish, MSGBOX_DEFAULT
	closemessage
	warp MAP_NATIONAL_PARK_BUG_CONTEST, 0
	waitstate
	end

@ Crystal's BugContestResultsScript, played when the gate loads with the results due.
Route36NationalParkGate_Results::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	call DittoBugContest_Results
	releaseall
	end

@ RETIRE in the start menu (in place of Crystal's QUIT)
DittoBugContest_EventScript_Retire::
	lockall
	call DittoBugContest_AskToFinish
	goto_if_eq VAR_RESULT, YES, DittoBugContest_EventScript_ToResults
	releaseall
	end

DittoBugContest_AskToFinish::
	buffernumberstring STR_VAR_1, VAR_JOHTO_BUG_CONTEST_STEPS
	msgbox DittoBugContest_Text_WantToFinish, MSGBOX_YESNO
	return

@ Crystal's BugContestResultsScript and BugContestResults_*
@ Third place gives a LUM BERRY and everyone else a SITRUS BERRY (Crystal: GOLD BERRY and BERRY), which a team
@ at these levels can use. The held-prize flags keep their names (..._SITRUS is third place, ..._ORAN the rest).
DittoBugContest_Results::
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_EVER
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SITRUS
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_ORAN
	msgbox DittoBugContest_Text_ReadyToJudge, MSGBOX_DEFAULT
	special DittoBugContestJudge
	copyvar VAR_0x8005, VAR_RESULT
	setvar VAR_0x8004, 3
	special DittoBugContestLoadPlace
	msgbox DittoBugContest_Text_ThirdPlace, MSGBOX_DEFAULT
	setvar VAR_0x8004, 2
	special DittoBugContestLoadPlace
	msgbox DittoBugContest_Text_SecondPlace, MSGBOX_DEFAULT
	setvar VAR_0x8004, 1
	special DittoBugContestLoadPlace
	msgbox DittoBugContest_Text_FirstPlace, MSGBOX_DEFAULT
	buffernumberstring STR_VAR_1, VAR_0x8005
	switch VAR_0x8005
	case 1, DittoBugContest_FirstPlace
	case 2, DittoBugContest_SecondPlace
	case 3, DittoBugContest_ThirdPlace
	msgbox DittoBugContest_Text_ConsolationPrize, MSGBOX_DEFAULT
	bufferitemname STR_VAR_2, ITEM_SITRUS_BERRY
	giveitem ITEM_SITRUS_BERRY
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_NoRoomForOran
DittoBugContest_DidNotWin:
	msgbox DittoBugContest_Text_DidNotWin, MSGBOX_DEFAULT
	goto DittoBugContest_FinishUp

DittoBugContest_FirstPlace:
	setflag FLAG_TEMP_1
	bufferitemname STR_VAR_2, ITEM_SUN_STONE
	msgbox DittoBugContest_Text_PlayerWonAPrize, MSGBOX_DEFAULT
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_NoRoomForSun
	goto DittoBugContest_ReturnAfterWinnersPrize

DittoBugContest_SecondPlace:
	bufferitemname STR_VAR_2, ITEM_EVERSTONE
	msgbox DittoBugContest_Text_PlayerWonAPrize, MSGBOX_DEFAULT
	giveitem ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_NoRoomForEverstone
	goto DittoBugContest_ReturnAfterWinnersPrize

DittoBugContest_ThirdPlace:
	bufferitemname STR_VAR_2, ITEM_LUM_BERRY
	msgbox DittoBugContest_Text_PlayerWonAPrize, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_NoRoomForSitrus
	goto DittoBugContest_ReturnAfterWinnersPrize

DittoBugContest_NoRoomForSun:
	msgbox DittoBugContest_Text_PrizeNoRoom, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN
	goto DittoBugContest_ReturnAfterWinnersPrize

DittoBugContest_NoRoomForEverstone:
	msgbox DittoBugContest_Text_PrizeNoRoom, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_EVER
	goto DittoBugContest_ReturnAfterWinnersPrize

DittoBugContest_NoRoomForSitrus:
	msgbox DittoBugContest_Text_PrizeNoRoom, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SITRUS
	goto DittoBugContest_ReturnAfterWinnersPrize

DittoBugContest_NoRoomForOran:
	msgbox DittoBugContest_Text_PrizeNoRoom, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_ORAN
	goto DittoBugContest_DidNotWin

DittoBugContest_ReturnAfterWinnersPrize:
	msgbox DittoBugContest_Text_JoinUsNextTime, MSGBOX_DEFAULT
DittoBugContest_FinishUp:
	special DittoBugContestDeliver
	goto_if_eq VAR_RESULT, 2, DittoBugContest_MonStayedInBox
DittoBugContest_CleanUp:
	special DittoBugContestCleanup
	return

DittoBugContest_MonStayedInBox:
	msgbox DittoBugContest_Text_PartyFull, MSGBOX_DEFAULT
	goto DittoBugContest_CleanUp

@ Crystal's Route36Officer_ContestHasConcluded: hand over a prize held back for a full PACK.
DittoBugContest_ContestHasConcluded::
	goto_if_set FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN, DittoBugContest_HeldSun
	goto_if_set FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_EVER, DittoBugContest_HeldEverstone
	goto_if_set FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SITRUS, DittoBugContest_HeldSitrus
	goto_if_set FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_ORAN, DittoBugContest_HeldOran
	msgbox Route36NationalParkGate_Text_ContestIsOver, MSGBOX_DEFAULT
	return

DittoBugContest_HeldSun:
	msgbox DittoBugContest_Text_HeresThePrize, MSGBOX_DEFAULT
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_HeldNoRoom
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN
	return

DittoBugContest_HeldEverstone:
	msgbox DittoBugContest_Text_HeresThePrize, MSGBOX_DEFAULT
	giveitem ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_HeldNoRoom
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_EVER
	return

DittoBugContest_HeldSitrus:
	msgbox DittoBugContest_Text_HeresThePrize, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_HeldNoRoom
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SITRUS
	return

DittoBugContest_HeldOran:
	msgbox DittoBugContest_Text_HeresThePrize, MSGBOX_DEFAULT
	giveitem ITEM_SITRUS_BERRY
	goto_if_eq VAR_RESULT, FALSE, DittoBugContest_HeldNoRoom
	clearflag FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_ORAN
	return

DittoBugContest_HeldNoRoom:
	msgbox DittoBugContest_Text_WellHoldPrize, MSGBOX_DEFAULT
	return

@ The officer's offer, as Crystal's Route36OfficerScriptContest (the weekday check is dropped: any day).
@ VAR_RESULT is 1 if the player has been given the PARK BALLS and should be sent into the park.
DittoBugContest_OfficerOffer::
	goto_if_set FLAG_DITTO_BUG_CONTEST_DONE_TODAY, DittoBugContest_OfferDoneToday
	special DittoBugContestWeekdayName
	msgbox DittoBugContest_Text_AskToParticipate, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoBugContest_OfferDeclined
	special DittoBugContestCheckEntry
	switch VAR_RESULT
	case 1, DittoBugContest_OfferFirstMonFainted
	case 2, DittoBugContest_OfferFirstMonIsEgg
	case 3, DittoBugContest_OfferNoBoxRoom
	case 4, DittoBugContest_OfferNoBagRoom
	getpartysize
	goto_if_le VAR_RESULT, 1, DittoBugContest_OfferBegin
	msgbox DittoBugContest_Text_AskToUseFirstMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoBugContest_OfferRefusedFirstMon
	msgbox DittoBugContest_Text_WellHoldYourMon, MSGBOX_DEFAULT
DittoBugContest_OfferBegin:
	msgbox Route36NationalParkGate_Text_GiveParkBalls, MSGBOX_DEFAULT
	special DittoBugContestBegin
	playfanfare MUS_OBTAIN_ITEM
	message DittoBugContest_Text_ReceivedParkBalls
	waitmessage
	waitfanfare
	msgbox DittoBugContest_Text_ExplainsRules, MSGBOX_DEFAULT
	setvar VAR_RESULT, 1
	return

DittoBugContest_OfferDoneToday:
	call DittoBugContest_ContestHasConcluded
	setvar VAR_RESULT, 0
	return

DittoBugContest_OfferDeclined:
	msgbox Route36NationalParkGate_Text_TakePartInFuture, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

DittoBugContest_OfferRefusedFirstMon:
	msgbox Route36NationalParkGate_Text_ChooseMonAndComeBack, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

DittoBugContest_OfferFirstMonFainted:
	msgbox Route36NationalParkGate_Text_FirstMonCantBattle, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

DittoBugContest_OfferFirstMonIsEgg:
	msgbox Route36NationalParkGate_Text_EggAsFirstMon, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

DittoBugContest_OfferNoBoxRoom:
	msgbox DittoBugContest_Text_MakeRoomInBox, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

DittoBugContest_OfferNoBagRoom:
	msgbox DittoBugContest_Text_MakeRoomInPack, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

Route36NationalParkGate_Route36OfficerScriptContest::
	lock
	faceplayer
	call DittoBugContest_OfficerOffer
	goto_if_eq VAR_RESULT, 0, Route36NationalParkGate_OfficerDone
	closemessage
	playse SE_EXIT
	warp MAP_NATIONAL_PARK_BUG_CONTEST, 0
	waitstate
	end

Route36NationalParkGate_OfficerDone::
	release
	end

@ Crystal's Route36NationalParkGateOfficerScript (the second officer)
Route36NationalParkGate_OfficerScript::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_BUG_CONTEST_DONE_TODAY, Route36NationalParkGate_OfficerContestOver
	msgbox Route36NationalParkGate_Text_SomeMonOnlySeenInPark, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_OfficerContestOver::
	call DittoBugContest_ContestHasConcluded
	release
	end

@ Crystal's BugCatchingContestExplanationSign (Route36NationalParkGate has a duplicate it never uses; the
@ importer reports it missing)
Route36NationalParkGate_BugCatchingContestExplanationSign::
	msgbox DittoBugContest_Text_ExplanationSign, MSGBOX_SIGN
	end

@ Crystal's BugCatchingContestant1BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant1BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant1BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant1BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant1BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant1BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant2BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant2BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant2BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant2BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant2BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant2BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant3BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant3BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant3BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant3BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant3BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant3BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant4BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant4BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant4BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant4BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant4BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant4BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant5BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant5BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant5BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant5BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant5BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant5BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant6BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant6BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant6BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant6BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant6BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant6BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant7BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant7BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant7BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant7BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant7BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant7BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant8BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant8BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant8BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant8BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant8BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant8BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant9BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant9BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant9BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant9BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant9BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant9BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ Crystal's BugCatchingContestant10BScript: first place changes what they say (Crystal's EVENT_TEMPORARY_UNTIL_MAP_RELOAD_1)
Route36NationalParkGate_BugCatchingContestant10BScript::
	lock
	faceplayer
	goto_if_unset FLAG_TEMP_1, Route36NationalParkGate_BugCatchingContestant10BStillCompeting
	msgbox Route36NationalParkGate_BugCatchingContestant10BText, MSGBOX_DEFAULT
	release
	end

Route36NationalParkGate_BugCatchingContestant10BStillCompeting:
	msgbox Route36NationalParkGate_BugCatchingContestant10BStillCompetingText, MSGBOX_DEFAULT
	release
	end

@ ---- text ----
Route36NationalParkGate_BugCatchingContestant1BText:
	.string "DON: Wow, you beat me. You're pretty\n"
	.string "good.$"
Route36NationalParkGate_BugCatchingContestant1BStillCompetingText:
	.string "DON: Luck plays a big part in this.\p"
	.string "You never know what POKéMON will\n"
	.string "appear.$"
Route36NationalParkGate_BugCatchingContestant2BText:
	.string "ED: I envy you. I just couldn't do it\n"
	.string "this time.$"
Route36NationalParkGate_BugCatchingContestant2BStillCompetingText:
	.string "ED: Maybe you win with big POKéMON?$"
Route36NationalParkGate_BugCatchingContestant3BText:
	.string "NICK: Well done! I'm going to raise my\n"
	.string "POKéMON better.$"
Route36NationalParkGate_BugCatchingContestant3BStillCompetingText:
	.string "NICK: Maybe you get a higher score for a\n"
	.string "POKéMON of an unusual color.$"
Route36NationalParkGate_BugCatchingContestant4BText:
	.string "WILLIAM: You're the winner? What did\n"
	.string "you catch?$"
Route36NationalParkGate_BugCatchingContestant4BStillCompetingText:
	.string "WILLIAM: Well, I'm satisfied because I\n"
	.string "caught a POKéMON that I wanted.$"
Route36NationalParkGate_BugCatchingContestant5BText:
	.string "BENNY: Congrats! You have earned my\n"
	.string "respect!$"
Route36NationalParkGate_BugCatchingContestant5BStillCompetingText:
	.string "BENNY: I caught a SCYTHER before, but I\n"
	.string "didn't win.$"
Route36NationalParkGate_BugCatchingContestant6BText:
	.string "BARRY: That POKéMON you caught… it's\n"
	.string "awesome!$"
Route36NationalParkGate_BugCatchingContestant6BStillCompetingText:
	.string "BARRY: It's easier to win if you get a\n"
	.string "high-level bug POKéMON.\p"
	.string "But I think they also consider some\n"
	.string "other points.$"
Route36NationalParkGate_BugCatchingContestant7BText:
	.string "CINDY: You won? That's great!\p"
	.string "Do you feel like looking for bug POKéMON\n"
	.string "with me?$"
Route36NationalParkGate_BugCatchingContestant7BStillCompetingText:
	.string "CINDY: I really love bug POKéMON!$"
Route36NationalParkGate_BugCatchingContestant8BText:
	.string "JOSH: I… I can't believe I lost at\n"
	.string "bug-catching…$"
Route36NationalParkGate_BugCatchingContestant8BStillCompetingText:
	.string "JOSH: I heard that somebody won with a\n"
	.string "CATERPIE!$"
Route36NationalParkGate_BugCatchingContestant9BText:
	.string "SAMUEL: Next time, I'm going to win.$"
Route36NationalParkGate_BugCatchingContestant9BStillCompetingText:
	.string "SAMUEL: Darn. I thought I would score\n"
	.string "higher…$"
Route36NationalParkGate_BugCatchingContestant10BText:
	.string "KIPP: Could you give me some tips?\p"
	.string "I want to study your style.$"
Route36NationalParkGate_BugCatchingContestant10BStillCompetingText:
	.string "KIPP: I study a lot, but that's not good\n"
	.string "enough to win.$"
Route36NationalParkGate_Text_TakePartInFuture:
	.string "OK. We hope you'll take part in the\n"
	.string "future.$"
Route36NationalParkGate_Text_ChooseMonAndComeBack:
	.string "Please choose the POKéMON to be used\n"
	.string "in the Contest, then come see me.$"
Route36NationalParkGate_Text_FirstMonCantBattle:
	.string "Uh-oh… The first POKéMON in your party\n"
	.string "can't battle.\p"
	.string "Please switch it with the POKéMON you\n"
	.string "want to use, then come see me.$"
Route36NationalParkGate_Text_EggAsFirstMon:
	.string "Uh-oh… You have an EGG as the first\n"
	.string "POKéMON in your party.\p"
	.string "Please switch it with the POKéMON you\n"
	.string "want to use, then come see me.$"
Route36NationalParkGate_Text_ContestIsOver:
	.string "Today's Contest is over. We hope you\n"
	.string "will participate in the future.$"
Route36NationalParkGate_Text_SomeMonOnlySeenInPark:
	.string "Some POKéMON can only be seen in the\n"
	.string "PARK.$"
Route36NationalParkGate_Text_GiveParkBalls:
	.string "Here are the PARK BALLS for the\n"
	.string "Contest.$"
Route36NationalParkGate_Text_WaitHereForAnnouncement:
	.string "OK. Please wait here for the\n"
	.string "announcement of the winners.$"
Route36NationalParkGate_Text_OkGoFinish:
	.string "OK. Please go back outside and finish\n"
	.string "up.$"
DittoBugContest_Text_WellHoldPrize:
	.string "Uh-oh… Your BAG is full.\p"
	.string "We'll hold on to your prize, but only for\n"
	.string "today.\p"
	.string "Please make room, then come see me.$"
DittoBugContest_Text_HeresThePrize:
	.string "{PLAYER}?\p"
	.string "Here's the prize we were holding for\n"
	.string "you.$"
DittoBugContest_Text_ReadyToJudge:
	.string "We will now judge the POKéMON you've\n"
	.string "caught.\p"
	.string "…… ……\p"
	.string "We have chosen the winners!\p"
	.string "Are you ready for this?$"
DittoBugContest_Text_JoinUsNextTime:
	.string "Please join us for the next Contest!$"
DittoBugContest_Text_DidNotWin:
	.string "We hope you do better next time.$"
@ Project Ditto: NEW LINE for Sasha's review
DittoBugContest_Text_AskToParticipate:
	.string "Today's {STR_VAR_1}. The Bug-Catching\n"
	.string "Contest is on, as it is every day.\p"
	.string "The rules are simple.\p"
	.string "Using one of your POKéMON, catch a bug\n"
	.string "POKéMON to be judged.\p"
	.string "Would you like to give it a try?$"
DittoBugContest_Text_ReceivedParkBalls:
	.string "{PLAYER} received 20 PARK BALLS.$"
@ Project Ditto: NEW LINE for Sasha's review (the third paragraph: Crystal gives a time in minutes; here it is steps, because the timer is a step count)
DittoBugContest_Text_ExplainsRules:
	.string "The person who gets the strongest bug\n"
	.string "POKéMON is the winner.\p"
	.string "You can take 1500 steps.\p"
	.string "If you run out of PARK BALLS, you're\n"
	.string "done.\p"
	.string "You can keep the last POKéMON you\n"
	.string "catch as your own.\p"
	.string "Go out and catch the strongest bug\n"
	.string "POKéMON you can find!$"
DittoBugContest_Text_AskToUseFirstMon:
	.string "Uh-oh…\p"
	.string "You have more than one POKéMON.\p"
	.string "You'll have to use {STR_VAR_2}, the\n"
	.string "first POKéMON in your party.\p"
	.string "Is that OK with you?$"
@ Project Ditto: NEW LINE for Sasha's review (Crystal says the others are held; here they stay in the party and only the first one competes)
DittoBugContest_Text_WellHoldYourMon:
	.string "Fine. Only {STR_VAR_2} will compete.\p"
	.string "Your other POKéMON can't battle in the\n"
	.string "Contest.$"
@ Project Ditto: NEW LINE for Sasha's review (Crystal's text names the party and the PC BOX; here only the PC BOX holds the catch)
DittoBugContest_Text_MakeRoomInBox:
	.string "Uh-oh…\p"
	.string "Your PC BOXES are full.\p"
	.string "You have no room to put the bug\n"
	.string "POKéMON you catch.\p"
	.string "Please make room in your PC BOXES, then\n"
	.string "come see me.$"
@ Project Ditto: NEW LINE for Sasha's review (the PARK BALLS need room in the BAG)
DittoBugContest_Text_MakeRoomInPack:
	.string "Uh-oh…\p"
	.string "Your BAG has no room for the PARK\n"
	.string "BALLS.\p"
	.string "Please make room, then come see me.$"
@ Project Ditto: NEW LINE for Sasha's review (Crystal counts minutes; the Contest here counts steps)
DittoBugContest_Text_WantToFinish:
	.string "You still have {STR_VAR_1} steps left.\p"
	.string "Do you want to finish now?$"
DittoBugContest_Text_PlayerWonAPrize:
	.string "{PLAYER}, the No.{STR_VAR_1} finisher,\n"
	.string "wins {STR_VAR_2}!$"
@ Project Ditto: NEW LINE for Sasha's review (the BERRY is an ORAN BERRY here)
DittoBugContest_Text_ConsolationPrize:
	.string "Everyone else gets a SITRUS BERRY as a\n"
	.string "consolation prize!$"
DittoBugContest_Text_PrizeNoRoom:
	.string "Oh? Your BAG is full.\p"
	.string "We'll keep this for you today, so come\n"
	.string "back when you have room.$"
@ Project Ditto: NEW LINE for Sasha's review (Crystal's text names BILL's PC)
DittoBugContest_Text_PartyFull:
	.string "Your party's full, so the POKéMON was\n"
	.string "sent to a BOX on the PC.$"
DittoBugContest_Text_ThirdPlace:
	.string "Placing third was {STR_VAR_1},\p"
	.string "who caught a {STR_VAR_2}!\p"
	.string "The score was {STR_VAR_3} points!$"
DittoBugContest_Text_SecondPlace:
	.string "Placing second was {STR_VAR_1},\p"
	.string "who caught a {STR_VAR_2}!\p"
	.string "The score was {STR_VAR_3} points!$"
DittoBugContest_Text_FirstPlace:
	.string "This Bug-Catching Contest winner is…\n"
	.string "{STR_VAR_1}, who caught a {STR_VAR_2}!\p"
	.string "The winning score was {STR_VAR_3}\n"
	.string "points!$"
@ Project Ditto: NEW LINE for Sasha's review (Crystal's sign says Tuesday, Thursday and Saturday; the Contest is on every day here)
DittoBugContest_Text_ExplanationSign:
	.string "The Bug-Catching Contest is held every\n"
	.string "day, once a day.\p"
	.string "Not only do you earn a prize just for\n"
	.string "participating, you also get to keep the\l"
	.string "bug POKéMON you may have at the end of\l"
	.string "the contest.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route36NationalParkGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route36NationalParkGateNoop1Scene, SCENE_ROUTE36NATIONALPARKGATE_NOOP
@ Crystal scene script not ported (story state): Route36NationalParkGateNoop2Scene, SCENE_ROUTE36NATIONALPARKGATE_UNUSED
@ Crystal scene script not ported (story state): Route36NationalParkGateLeaveContestEarlyScene, SCENE_ROUTE36NATIONALPARKGATE_LEAVE_CONTEST_EARLY
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route36NationalParkGateCheckIfContestRunningCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route36NationalParkGateCheckIfContestAvailableCallback
@ END ditto:import_crystal_events
