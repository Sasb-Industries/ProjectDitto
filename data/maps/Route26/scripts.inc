@ Project Ditto: Route 26 (johto_scripting.md, area 1). The first arrival in Johto, over the League gate,
@ makes the New Bark house the blackout respawn. Johto's Pokemon Centers replace it on entry.
Route26_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route26_OnTransition
	.byte 0

Route26_OnTransition:
	call_if_unset FLAG_JOHTO_A1_ARRIVED, Route26_EventScript_SetHomeRespawn
	setflag FLAG_JOHTO_A1_ARRIVED
	end

Route26_EventScript_SetHomeRespawn::
	setrespawn HEAL_LOCATION_JOHTO_PLAYERS_HOUSE
	return

@ Project Ditto: NEW LINE for Sasha's review (Crystal has her lose to SILVER before he has a POKéMON in this story)
Route26_TrainerCooltrainerfBeth1::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_BETH1, Route26_Text_BethSeen, Route26_CooltrainerfBeth1BeatenText
	msgbox Route26_CooltrainerfBethAfterText, MSGBOX_AUTOCLOSE
	end

Route26_Text_BethSeen:
	.string "Some trainers would do anything to win.\n"
	.string "Anything at all.\p"
	.string "I won't battle like that. Watch how my\n"
	.string "POKéMON and I do it!$"

Route26_CooltrainerfBeth1BeatenText:
	.string "POKéMON aren't tools of war.$"

Route26_CooltrainerfBethAfterText:
	.string "POKéMON are invaluable, lifelong\n"
	.string "partners.$"

@ Project Ditto: NEW LINE for Sasha's review (the gate here has no way into VICTORY ROAD)
Route26_TrainerCooltrainermGaven3::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_GAVEN3, Route26_CooltrainermGaven3SeenText, Route26_CooltrainermGaven3BeatenText
	msgbox Route26_Text_VictoryRoad, MSGBOX_AUTOCLOSE
	end

Route26_Text_VictoryRoad:
	.string "The road to the POKéMON LEAGUE runs\n"
	.string "through VICTORY ROAD, over in KANTO.\p"
	.string "It wants all eight of the BADGES there.\p"
	.string "Practically nobody gets that far!$"

Route26_CooltrainermGaven3SeenText:
	.string "By experiencing tough battles, you gain\n"
	.string "power.$"

Route26_CooltrainermGaven3BeatenText:
	.string "Gaah! Life is even tougher!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route26, translated by tools/ditto/import_crystal_events.py.

Route26_TrainerCooltrainermJake::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_JAKE, Route26_CooltrainermJakeSeenText, Route26_CooltrainermJakeBeatenText
	msgbox Route26_CooltrainermJakeAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route26_TrainerCooltrainerfJoyce::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_JOYCE, Route26_CooltrainerfJoyceSeenText, Route26_CooltrainerfJoyceBeatenText
	msgbox Route26_CooltrainerfJoyceAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route26_TrainerPsychicRichard::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_RICHARD, Route26_PsychicRichardSeenText, Route26_PsychicRichardBeatenText
	msgbox Route26_PsychicRichardAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route26_TrainerFisherScott::
	trainerbattle_single TRAINER_JOHTO_FISHER_SCOTT, Route26_FisherScottSeenText, Route26_FisherScottBeatenText
	msgbox Route26_FisherScottAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route26_FruitTree::
	setvar VAR_0x8008, ITEM_RAWST_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_26, Route26_FruitTree_PickedToday
	goto Route26_FruitTree_Bears

Route26_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route26_FruitTree_Picked
	end

Route26_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_26
	end

Route26_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route26_MaxElixer::
	finditem ITEM_MAX_ELIXIR
	end

Route26_Sign::
	msgbox Route26_SignText, MSGBOX_SIGN
	end

Route26_CooltrainermJakeSeenText:
	.string "I'm making my final preparations for the\n"
	.string "POKéMON LEAGUE.$"

Route26_CooltrainermJakeBeatenText:
	.string "I blew it!$"

Route26_CooltrainermJakeAfterBattleText:
	.string "It's going to be tough to win at the\n"
	.string "LEAGUE.\p"
	.string "I need to do some more training.\p"
	.string "I hear that the LEAGUE's ELITE FOUR are\n"
	.string "tougher than GYM LEADERS.$"

Route26_CooltrainerfJoyceSeenText:
	.string "Since you've come this far, you must be\n"
	.string "good.\p"
	.string "I'm going to give this battle everything\n"
	.string "I've got!$"

Route26_CooltrainerfJoyceBeatenText:
	.string "No! I don't believe this!$"

Route26_CooltrainerfJoyceAfterBattleText:
	.string "I've defeated eight GYM LEADERS, so I\n"
	.string "was feeling confident.\p"
	.string "I'll have to try harder next time.$"

Route26_PsychicRichardSeenText:
	.string "Wow, look at all those BADGES! I'm\n"
	.string "impressed.\p"
	.string "But you're not satisfied by just\n"
	.string "collecting them, right?$"

Route26_PsychicRichardBeatenText:
	.string "Good battle!$"

Route26_PsychicRichardAfterBattleText:
	.string "People and POKéMON grow from their\n"
	.string "experiences.\p"
	.string "Don't get lazy and complacent.$"

Route26_FisherScottSeenText:
	.string "I'm feeling great today!\p"
	.string "I feel like I could boot even the LEAGUE\n"
	.string "CHAMP!$"

Route26_FisherScottBeatenText:
	.string "No! Not in this battle!$"

Route26_FisherScottAfterBattleText:
	.string "Just like in fishing, it's all over in\n"
	.string "POKéMON if you give up.$"

Route26_SignText:
	.string "ROUTE 26\p"
	.string "POKéMON LEAGUE RECEPTION GATE$"
@ END ditto:import_crystal_events
