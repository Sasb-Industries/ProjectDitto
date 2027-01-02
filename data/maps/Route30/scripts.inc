@ Project Ditto: Route 30 (johto_scripting.md, area 1).
@ Crystal's west corridor is shut by Joey, his RATTATA and Mikey until PROF.ELM has the EGG
@ (FLAG_JOHTO_HIDE_ROUTE_30_BATTLE, set by the lab; NOT when the starter is taken). Crystal's second
@ road ends at a cut tree, which this player can cut at once, so a blocker stands at (9, 6) with
@ the same hide flag and is lifted at the same moment. Proved by tests ja1_route30_* and
@ check_johto_reach.py.

@ Crystal's battle in progress: each RATTATA tackles in turn while JOEY speaks.
Route30_YoungsterJoey_ImportantBattleScript::
	lock
	msgbox Route30_UseTackle, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HEADBUTT
	applymovement LOCALID_ROUTE30_JOEY_RATTATA, Route30_Movement_TackleUp
	waitmovement 0
	faceplayer
	msgbox Route30_BigBattle, MSGBOX_DEFAULT
	applymovement LOCALID_ROUTE30_JOEY_BATTLE, Common_Movement_FaceUp
	waitmovement 0
	closemessage
	playse SE_M_HEADBUTT
	applymovement LOCALID_ROUTE30_MIKEY_RATTATA, Route30_Movement_TackleDown
	waitmovement 0
	release
	end

@ The one tile they step into is the other RATTATA's: that is the hit.
Route30_Movement_TackleUp:
	lock_facing_direction
	walk_fast_up
	walk_fast_down
	unlock_facing_direction
	step_end

Route30_Movement_TackleDown:
	lock_facing_direction
	walk_fast_down
	walk_fast_up
	unlock_facing_direction
	step_end

Route30_ObjectEvent::
	end

Route30_YoungsterScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GAVE_EGG_TO_ELM, Route30_EventScript_YoungsterAfter
	msgbox Route30_Directions, MSGBOX_DEFAULT
	release
	end

Route30_EventScript_YoungsterAfter::
	msgbox Route30_EveryoneBattling, MSGBOX_DEFAULT
	release
	end

Route30_BlockerScript::
	lock
	faceplayer
@ Project Ditto: NEW LINE for Sasha's review (the Route 30 blocker; Crystal shuts this road with Joey's battle)
	msgbox Route30_Text_Blocker, MSGBOX_DEFAULT
	release
	end

Route30_Text_Blocker:
	.string "Hold on! The road to VIOLET CITY is\n"
	.string "closed for now.\p"
	.string "You're running an errand for PROF.ELM,\n"
	.string "aren't you? MR.POKéMON is waiting!$"

Route30_UseTackle:
	.string "Go, RATTATA!\p"
	.string "TACKLE!$"

Route30_BigBattle:
	.string "What? This is a big battle! Leave me\n"
	.string "alone!$"

Route30_Directions:
	.string "MR.POKéMON's house? It's a bit farther\n"
	.string "ahead.$"

Route30_EveryoneBattling:
	.string "Everyone's having fun battling! You\n"
	.string "should too!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal warns a beginner about trainers)
Route30_CooltrainerFScript::
	msgbox Route30_Text_Watching, MSGBOX_NPC
	end

Route30_Text_Watching:
	.string "I'm not a trainer.\p"
	.string "But I love to watch a good battle.\n"
	.string "You look like you've had plenty!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route30, translated by tools/ditto/import_crystal_events.py.

Route30_MapScripts::
	.byte 0

Route30_TrainerYoungsterJoey::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_JOEY1, Route30_YoungsterJoey1SeenText, Route30_YoungsterJoey1BeatenText
	msgbox Route30_YoungsterJoey1AfterText, MSGBOX_AUTOCLOSE
	end

Route30_TrainerYoungsterMikey::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_MIKEY, Route30_YoungsterMikeySeenText, Route30_YoungsterMikeyBeatenText
	msgbox Route30_YoungsterMikeyAfterText, MSGBOX_AUTOCLOSE
	end

Route30_TrainerBugCatcherDon::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_DON, Route30_BugCatcherDonSeenText, Route30_BugCatcherDonBeatenText
	msgbox Route30_BugCatcherDonAfterText, MSGBOX_AUTOCLOSE
	end

Route30_FruitTree1::
	setvar VAR_0x8008, ITEM_ORAN_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_1, Route30_FruitTree1_PickedToday
	goto Route30_FruitTree1_Bears

Route30_FruitTree1_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route30_FruitTree1_Picked
	end

Route30_FruitTree1_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_1
	end

Route30_FruitTree1_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route30_FruitTree2::
	setvar VAR_0x8008, ITEM_PECHA_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_2, Route30_FruitTree2_PickedToday
	goto Route30_FruitTree2_Bears

Route30_FruitTree2_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route30_FruitTree2_Picked
	end

Route30_FruitTree2_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_2
	end

Route30_FruitTree2_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route30_Antidote::
	finditem ITEM_PP_UP
	end

Route30_Sign::
	msgbox Route30_SignText, MSGBOX_SIGN
	end

Route30_MrPokemonsHouseDirectionsSign::
	msgbox Route30_MrPokemonsHouseDirectionsSignText, MSGBOX_SIGN
	end

Route30_MrPokemonsHouseSign::
	msgbox Route30_MrPokemonsHouseSignText, MSGBOX_SIGN
	end

Route30_TrainerTips::
	msgbox Route30_TrainerTipsText, MSGBOX_SIGN
	end

Route30_YoungsterJoey1SeenText:
	.string "I just lost, so I'm trying to find more\n"
	.string "POKéMON.\p"
	.string "Wait! You look weak! Come on, let's\n"
	.string "battle!$"

Route30_YoungsterJoey1BeatenText:
	.string "Ack! I lost again! Doggone it!$"

Route30_YoungsterJoey1AfterText:
	.string "Do I have to have more POKéMON in order\n"
	.string "to battle better?\p"
	.string "No! I'm sticking with this one no matter\n"
	.string "what!$"

Route30_YoungsterMikeySeenText:
	.string "You're a POKéMON trainer, right?\p"
	.string "Then you have to battle!$"

Route30_YoungsterMikeyBeatenText:
	.string "That's strange. I won before.$"

Route30_YoungsterMikeyAfterText:
	.string "Becoming a good trainer is really tough.\p"
	.string "I'm going to battle other people to get\n"
	.string "better.$"

Route30_BugCatcherDonSeenText:
	.string "Instead of a bug POKéMON, I found a\n"
	.string "trainer!$"

Route30_BugCatcherDonBeatenText:
	.string "Argh! You're too strong!$"

Route30_BugCatcherDonAfterText:
	.string "I ran out of POKé BALLS while I was\n"
	.string "catching POKéMON.\p"
	.string "I should've bought some more…$"

Route30_SignText:
	.string "ROUTE 30 VIOLET CITY - CHERRYGROVE\n"
	.string "CITY$"

Route30_MrPokemonsHouseDirectionsSignText:
	.string "MR.POKéMON'S HOUSE STRAIGHT AHEAD!$"

Route30_MrPokemonsHouseSignText:
	.string "MR.POKéMON'S HOUSE$"

Route30_TrainerTipsText:
	.string "TRAINER TIPS No stealing other\n"
	.string "people's POKéMON!\p"
	.string "POKé BALLS are to be thrown only at wild\n"
	.string "POKéMON!$"
@ END ditto:import_crystal_events
