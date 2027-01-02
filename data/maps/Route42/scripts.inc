@ Hand scripts (Project Ditto, Johto area 6). Crystal's Route42SuicuneScript: Suicune races across the
@ road at (24,14). Crystal arms the scene from the Burned Tower; here it waits for
@ the chase to be at step 2 (seen at Cianwood, area 5), the Beasts having been released. It writes step 3
@ (seen on Route 42) of VAR_JOHTO_SUICUNE_CHASE and clears the Route 36 sighting's hide flag, as Crystal does.
@ Local ids: 1-3 the trainers, 4-6 fruit trees, 7-8 items, 9 Suicune.
Route42_SuicuneScript::
	lockall
	goto_if_unset FLAG_JOHTO_STORY_BEASTS_RELEASED, Route42_SuicuneNotYet
	goto_if_set FLAG_JOHTO_A6_SUICUNE_SEEN_42, Route42_SuicuneNotYet
	clearflag FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_42
	addobject 9
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 15
	playse SE_WARP_OUT
	applymovement 9, Route42_Movement_SuicuneRuns
	waitmovement 0
	removeobject 9
	setflag FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_42
	delay 10
	setflag FLAG_JOHTO_A6_SUICUNE_SEEN_42
	setvar VAR_JOHTO_SUICUNE_CHASE, 3
	clearflag FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36
	releaseall
	end

Route42_SuicuneNotYet::
	releaseall
	end

@ Crystal's jump_steps are two tiles each: it bounds off the top of the screen, not out of sight on the road
Route42_Movement_SuicuneRuns:
	jump_2_up
	jump_2_up
	jump_2_up
	jump_2_right
	jump_2_right
	jump_2_right
	step_end

@ Crystal assigns this object's script at run time: it is shown only during cutscenes, when nothing can
@ be talked to (hidden otherwise), so there is no script of its own.
Route42_ObjectEvent::
	end

@ Project Ditto: a hint at KIYO's training (docs/ditto/iv_master.md) follows the original line.
Route42_TrainerHikerBenjamin::
	trainerbattle_single TRAINER_JOHTO_HIKER_BENJAMIN, Route42_HikerBenjaminSeenText, Route42_HikerBenjaminBeatenText
	msgbox Route42_HikerBenjaminAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route42_HikerBenjaminSeenText:
	.string "Ah, it's good to be outside! I feel so\n"
	.string "free!$"

Route42_HikerBenjaminBeatenText:
	.string "Gahahah!$"

Route42_HikerBenjaminAfterBattleText:
	.string "Losing feels insignificant if you look\n"
	.string "up at the big sky!\p"
	.string "Some nights I hear shouting from\n"
	.string "deep in the mountain.\p"
	.string "Always the same voice.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route42, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route42Noop1Scene, SCENE_ROUTE42_NOOP
@ Crystal scene script not ported (story state): Route42Noop2Scene, SCENE_ROUTE42_SUICUNE
@ Crystal trigger not placed: (24, 14) SCENE_ROUTE42_SUICUNE -> Route42SuicuneScript

Route42_MapScripts::
	.byte 0

Route42_TrainerFisherTully::
	trainerbattle_single TRAINER_JOHTO_FISHER_TULLY1, Route42_FisherTullySeenText, Route42_FisherTullyBeatenText
	msgbox Route42_FisherTullyAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route42_TrainerPokemaniacShane::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_SHANE, Route42_PokemaniacShaneSeenText, Route42_PokemaniacShaneBeatenText
	msgbox Route42_PokemaniacShaneAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route42_FruitTree1::
	setvar VAR_0x8008, ITEM_PINK_APRICORN
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_42_1, Route42_FruitTree1_PickedToday
	goto Route42_FruitTree1_Bears

Route42_FruitTree1_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route42_FruitTree1_Picked
	end

Route42_FruitTree1_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_42_1
	end

Route42_FruitTree1_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route42_FruitTree2::
	setvar VAR_0x8008, ITEM_GREEN_APRICORN
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_42_2, Route42_FruitTree2_PickedToday
	goto Route42_FruitTree2_Bears

Route42_FruitTree2_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route42_FruitTree2_Picked
	end

Route42_FruitTree2_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_42_2
	end

Route42_FruitTree2_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route42_FruitTree3::
	setvar VAR_0x8008, ITEM_YELLOW_APRICORN
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_42_3, Route42_FruitTree3_PickedToday
	goto Route42_FruitTree3_Bears

Route42_FruitTree3_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route42_FruitTree3_Picked
	end

Route42_FruitTree3_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_42_3
	end

Route42_FruitTree3_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route42_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

Route42_SuperPotion::
	finditem ITEM_MAX_REVIVE
	end

Route42_Sign1::
	msgbox Route42_Sign1Text, MSGBOX_SIGN
	end

Route42_MtMortarSign1::
	msgbox Route42_MtMortarSign1Text, MSGBOX_SIGN
	end

Route42_MtMortarSign2::
	msgbox Route42_MtMortarSign2Text, MSGBOX_SIGN
	end

Route42_Sign2::
	msgbox Route42_Sign2Text, MSGBOX_SIGN
	end

Route42_FisherTullySeenText:
	.string "Let me demonstrate the power of the\n"
	.string "POKéMON I caught!$"

Route42_FisherTullyBeatenText:
	.string "What? That's not right.$"

Route42_FisherTullyAfterBattleText:
	.string "I want to become the trainer CHAMP\n"
	.string "using the POKéMON I caught.\p"
	.string "That's the best part of fishing!$"

Route42_PokemaniacShaneSeenText:
	.string "HEY!\p"
	.string "This is my secret place! Get lost, you\n"
	.string "outsider!$"

Route42_PokemaniacShaneBeatenText:
	.string "I should have used my MOON STONE…$"

Route42_PokemaniacShaneAfterBattleText:
	.string "You're working on a POKéDEX?\p"
	.string "Wow, you must know some pretty rare\n"
	.string "POKéMON!\p"
	.string "May I please see it. Please?$"

Route42_Sign1Text:
	.string "ROUTE 42\n"
	.string "ECRUTEAK CITY - MAHOGANY TOWN$"

Route42_MtMortarSign1Text:
	.string "MT.MORTAR\n"
	.string "WATERFALL CAVE INSIDE$"

Route42_MtMortarSign2Text:
	.string "MT.MORTAR\n"
	.string "WATERFALL CAVE INSIDE$"

Route42_Sign2Text:
	.string "ROUTE 42\n"
	.string "ECRUTEAK CITY - MAHOGANY TOWN$"
@ END ditto:import_crystal_events
