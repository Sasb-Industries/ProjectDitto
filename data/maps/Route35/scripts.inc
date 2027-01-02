@ Hand-written (Project Ditto, Johto area 3): Officer Dirk fights only at night (Crystal's TrainerOfficerDirk).
Route35_TrainerOfficerDirk::
	lock
	faceplayer
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, Route35_OfficerDirk_NotNight
	goto_if_defeated TRAINER_JOHTO_OFFICER_DIRK, Route35_OfficerDirk_After
	trainerbattle_single TRAINER_JOHTO_OFFICER_DIRK, Route35_Text_OfficerDirkSeen, Route35_Text_OfficerDirkBeaten
Route35_OfficerDirk_After::
	msgbox Route35_Text_OfficerDirkAfter, MSGBOX_DEFAULT
	release
	end

Route35_OfficerDirk_NotNight::
	msgbox Route35_Text_OfficerDirkPrettyTough, MSGBOX_DEFAULT
	release
	end

Route35_Text_OfficerDirkSeen:
	.string "Danger lurks in the night!$"

Route35_Text_OfficerDirkBeaten:
	.string "Whoops!$"

Route35_Text_OfficerDirkAfter:
	.string "You know, night-time is fun in its own\n"
	.string "ways.\p"
	.string "But don't overdo it, OK?$"

Route35_Text_OfficerDirkPrettyTough:
	.string "Your POKéMON look pretty tough.\p"
	.string "You could go anywhere safely.$"

@ Hand-written only for the lines: there is no radio to play music to wild POKéMON.
Route35_TrainerCamperIvan::
	trainerbattle_single TRAINER_JOHTO_CAMPER_IVAN, Route35_Text_IvanSeen, Route35_CamperIvanBeatenText
	msgbox Route35_Text_IvanAfter, MSGBOX_AUTOCLOSE
	end

Route35_TrainerFirebreatherWalt::
	trainerbattle_single TRAINER_JOHTO_FIREBREATHER_WALT, Route35_FirebreatherWaltSeenText, Route35_FirebreatherWaltBeatenText
	msgbox Route35_Text_WaltAfter, MSGBOX_AUTOCLOSE
	end

Route35_CamperIvanBeatenText:
	.string "I give!$"

Route35_FirebreatherWaltSeenText:
	.string "I'm practicing my fire breathing.$"

Route35_FirebreatherWaltBeatenText:
	.string "Ow! I scorched the tip of my nose!$"

@ Project Ditto: NEW LINE for Sasha's review
Route35_Text_IvanSeen:
	.string "I've been cramming POKéMON data all\n"
	.string "week. I think I'm good.$"

@ Project Ditto: NEW LINE for Sasha's review
Route35_Text_IvanAfter:
	.string "Music changes the moods of POKéMON. Mine\n"
	.string "calm right down when I sing.\p"
	.string "Nobody else's seem to.$"

@ Project Ditto: NEW LINE for Sasha's review
Route35_Text_WaltAfter:
	.string "I breathe fire to lure wild POKéMON.\p"
	.string "Or was it to scare them off?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route35, translated by tools/ditto/import_crystal_events.py.

Route35_MapScripts::
	.byte 0

Route35_TrainerCamperElliot::
	trainerbattle_single TRAINER_JOHTO_CAMPER_ELLIOT, Route35_CamperElliotSeenText, Route35_CamperElliotBeatenText
	msgbox Route35_CamperElliotAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route35_TrainerPicnickerBrooke::
	trainerbattle_single TRAINER_JOHTO_PICNICKER_BROOKE, Route35_PicnickerBrookeSeenText, Route35_PicnickerBrookeBeatenText
	msgbox Route35_PicnickerBrookeAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route35_TrainerPicnickerKim::
	trainerbattle_single TRAINER_JOHTO_PICNICKER_KIM, Route35_PicnickerKimSeenText, Route35_PicnickerKimBeatenText
	msgbox Route35_PicnickerKimAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route35_TrainerBirdKeeperBryan::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_BRYAN, Route35_BirdKeeperBryanSeenText, Route35_BirdKeeperBryanBeatenText
	msgbox Route35_BirdKeeperBryanAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route35_TrainerBugCatcherArnie::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_ARNIE1, Route35_BugCatcherArnieSeenText, Route35_BugCatcherArnieBeatenText
	msgbox Route35_BugCatcherArnieAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route35_TrainerJugglerIrwin::
	trainerbattle_single TRAINER_JOHTO_JUGGLER_IRWIN1, Route35_JugglerIrwin1SeenText, Route35_JugglerIrwin1BeatenText
	msgbox Route35_JugglerIrwinAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route35_FruitTree::
	setvar VAR_0x8008, ITEM_LEPPA_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_35, Route35_FruitTree_PickedToday
	goto Route35_FruitTree_Bears

Route35_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route35_FruitTree_Picked
	end

Route35_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_35
	end

Route35_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route35_Sign::
	msgbox Route35_SignText, MSGBOX_SIGN
	end

Route35_CamperElliotSeenText:
	.string "I'm gonna show my girlfriend I'm hot\n"
	.string "stuff!$"

Route35_CamperElliotBeatenText:
	.string "I wish you would have lost for me…$"

Route35_CamperElliotAfterBattleText:
	.string "I was humiliated in front of my\n"
	.string "girlfriend…$"

Route35_PicnickerBrookeSeenText:
	.string "My boyfriend's weak, so I can't rely on\n"
	.string "him.$"

Route35_PicnickerBrookeBeatenText:
	.string "Oh, my! You're so strong!$"

Route35_PicnickerBrookeAfterBattleText:
	.string "I can count on my POKéMON more than my\n"
	.string "boyfriend.$"

Route35_PicnickerKimSeenText:
	.string "Are you going to the GYM? Me too!$"

Route35_PicnickerKimBeatenText:
	.string "Oh. I couldn't win…$"

Route35_PicnickerKimAfterBattleText:
	.string "The GYM BADGES are pretty. I collect\n"
	.string "them.$"

Route35_BirdKeeperBryanSeenText:
	.string "What kinds of BALLS do you use?$"

Route35_BirdKeeperBryanBeatenText:
	.string "Yikes! Not fast enough!$"

Route35_BirdKeeperBryanAfterBattleText:
	.string "Some POKéMON flee right away.\p"
	.string "Try catching them with KURT's FAST\n"
	.string "BALL.\p"
	.string "Whenever I find a WHT APRICORN, I take\n"
	.string "it to KURT.\p"
	.string "He turns it into a custom BALL.$"

Route35_BugCatcherArnieSeenText:
	.string "I'll go anywhere if bug POKéMON appear\n"
	.string "there.$"

Route35_BugCatcherArnieBeatenText:
	.string "Huh? I shouldn't have lost that…$"

Route35_BugCatcherArnieAfterBattleText:
	.string "My VENONAT won me the Bug-Catching\n"
	.string "Contest at the NATIONAL PARK.$"

Route35_JugglerIrwin1SeenText:
	.string "Behold my graceful BALL dexterity!$"

Route35_JugglerIrwin1BeatenText:
	.string "Whew! That was a jolt!$"

Route35_JugglerIrwinAfterBattleText:
	.string "I was going to dazzle you with my prize\n"
	.string "POKéMON.\p"
	.string "But your prowess electrified me!$"

Route35_SignText:
	.string "ROUTE 35$"
@ END ditto:import_crystal_events
