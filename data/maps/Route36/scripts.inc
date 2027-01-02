@ Hand-written (Project Ditto, Johto area 3).
@ Sudowoodo (35,9) is the hard gate to Ecruteak: it plugs the one-tile corridor to Route 37 and blocks until
@ the player uses the SQUIRTBOTTLE (key item; Floria's sister gives it after the PLAINBADGE). Then a real
@ static battle at the top of the Whitney stage's wild band (johto_levels.py), and the tree is gone for good
@ whether it is beaten, caught or run from; a whiteout leaves it standing. Crystal lets the pack's item
@ water it too: key items have no use function here, so only talking to it works.
@ Also: Floria, the Rock Smash man (his TM08 is a held item here: the player owns Rock Smash), Arthur of
@ Thursday (OnTransition reads the weekday) and the Suicune sighting. Suicune waits for Route 42's sighting
@ (VAR_JOHTO_SUICUNE_CHASE = JOHTO_SUICUNE_SEEN_ON_ROUTE_42, 3) and writes JOHTO_SUICUNE_SEEN_ON_ROUTE_36.
Route36_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route36_OnTransition
	.byte 0

Route36_OnTransition::
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_THURSDAY, Route36_EventScript_ArthurAppears
	setflag FLAG_JOHTO_HIDE_ROUTE_36_ARTHUR_OF_THURSDAY
	goto Route36_EventScript_SuicuneCheck
	end

Route36_EventScript_ArthurAppears::
	clearflag FLAG_JOHTO_HIDE_ROUTE_36_ARTHUR_OF_THURSDAY
	goto Route36_EventScript_SuicuneCheck
	end

@ Suicune stands at (21,6) only once area 6's Route 42 scene has cleared FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36
@ (Crystal's own flag; a new game hides it). Nothing here touches that flag until the player sees it.
Route36_EventScript_SuicuneCheck::
	end

Route36_SuicuneScript::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 15
	playse SE_WARP_OUT
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_ROUTE36_SUICUNE, Route36_Movement_SuicuneRuns
	waitmovement 0
	removeobject LOCALID_ROUTE36_SUICUNE
	setflag FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	delay 10
	setvar VAR_JOHTO_SUICUNE_CHASE, JOHTO_SUICUNE_SEEN_ON_ROUTE_36
	releaseall
	end

@ Crystal's fast_jump_step covers two tiles: walked one tile at a time it went through the rocks.
Route36_Movement_SuicuneRuns:
	jump_2_down
	jump_2_down
	jump_2_down
	jump_2_right
	jump_2_right
	jump_2_right
	step_end

Route36_SudowoodoScript::
	lock
	faceplayer
	checkitem ITEM_SQUIRT_BOTTLE
	goto_if_eq VAR_RESULT, TRUE, Route36_EventScript_SudowoodoHaveBottle
	waitse
	playse SE_M_SANDSTORM
	applymovement LOCALID_ROUTE36_SUDOWOODO, Route36_Movement_SudowoodoShake
	waitmovement 0
	release
	end

Route36_EventScript_SudowoodoHaveBottle::
	msgbox Route36_Text_UseSquirtbottleText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route36_EventScript_DidntUseBottle
	msgbox Route36_Text_UsedSquirtbottleText, MSGBOX_DEFAULT
	waitse
	playse SE_M_SANDSTORM
	applymovement LOCALID_ROUTE36_SUDOWOODO, Route36_Movement_SudowoodoShake
	waitmovement 0
	msgbox Route36_Text_SudowoodoAttackedText, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_SUDOWOODO, 60  @ a multiple of 5 near the whitney stage's wild band; Crystal's is 20
	waitse
	playmoncry SPECIES_SUDOWOODO, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	@ Beaten, caught or run from, the tree is gone for good (Crystal). A whiteout never gets here.
	call_if_eq VAR_RESULT, B_OUTCOME_RAN, Route36_EventScript_SudowoodoFlees
	setflag FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO
	setflag FLAG_JOHTO_HIDE_ROUTE_36_SUDOWOODO
	removeobject LOCALID_ROUTE36_SUDOWOODO
	release
	end

Route36_EventScript_SudowoodoFlees::
	applymovement LOCALID_ROUTE36_SUDOWOODO, Route36_Movement_SudowoodoFlees
	waitmovement 0
	return

Route36_EventScript_DidntUseBottle::
	release
	end

Route36_Movement_SudowoodoFlees:
	jump_2_up
	jump_2_up
	step_end

Route36_Movement_SudowoodoShake:
	walk_in_place_fast_left
	walk_in_place_fast_right
	walk_in_place_fast_left
	walk_in_place_fast_right
	walk_in_place_fast_left
	walk_in_place_fast_right
	step_end

Route36_FloriaScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_TALKED_TO_FLORIA_SHOP, Route36_EventScript_FloriaSecondTime
	setflag FLAG_JOHTO_STORY_MET_FLORIA
	msgbox Route36_Text_FloriaText1, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_JOHTO_HIDE_FLORIA_AT_FLOWER_SHOP
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_NORTH, Route36_EventScript_FloriaLeavesUp
	applymovement LOCALID_ROUTE36_FLORIA, Route36_Movement_FloriaLeaves1
	waitmovement 0
	goto Route36_EventScript_FloriaGone
	end

Route36_EventScript_FloriaLeavesUp::
	applymovement LOCALID_ROUTE36_FLORIA, Route36_Movement_FloriaLeaves2
	waitmovement 0
	goto Route36_EventScript_FloriaGone
	end

Route36_EventScript_FloriaGone::
	removeobject LOCALID_ROUTE36_FLORIA
	setflag FLAG_JOHTO_HIDE_FLORIA_AT_SUDOWOODO
	release
	end

Route36_EventScript_FloriaSecondTime::
	msgbox Route36_Text_FloriaText2, MSGBOX_DEFAULT
	release
	end

Route36_Movement_FloriaLeaves1:
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route36_Movement_FloriaLeaves2:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

@ The Rock Smash man. Crystal gives TM08 Rock Smash; here the player owns Rock Smash (HM06), so the
@ gift is a held item of similar worth (FOCUS BAND). Listed for Sasha's review.
Route36_RockSmashGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_ROUTE_36_GIFT, Route36_EventScript_RockSmashGuyAlreadyGave
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO, Route36_EventScript_RockSmashGuyCleared
	msgbox Route36_Text_RockSmashGuyText1, MSGBOX_DEFAULT
	release
	end

Route36_EventScript_RockSmashGuyCleared::
	msgbox Route36_Text_RockSmashGuyText2, MSGBOX_DEFAULT
	checkitemspace ITEM_FOCUS_BAND
	goto_if_eq VAR_RESULT, FALSE, Route36_EventScript_RockSmashGuyNoRoom
	giveitem ITEM_FOCUS_BAND
	setflag FLAG_JOHTO_STORY_GOT_ROUTE_36_GIFT
	goto Route36_EventScript_RockSmashGuyAlreadyGave
	end

Route36_EventScript_RockSmashGuyAlreadyGave::
	msgbox Route36_Text_RockSmashGuyBand, MSGBOX_DEFAULT
	release
	end

Route36_EventScript_RockSmashGuyNoRoom::
	msgbox Route36_Text_BagFull, MSGBOX_DEFAULT
	release
	end

Route36_LassScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO, Route36_EventScript_LassCleared
	msgbox Route36_Text_Route36LassText, MSGBOX_DEFAULT
	release
	end

Route36_EventScript_LassCleared::
	msgbox Route36_Text_Route36LassText_ClearedSudowoodo, MSGBOX_DEFAULT
	release
	end

Route36_ArthurScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_HARD_STONE, Route36_EventScript_ArthurAlreadyGaveStone
	getweekday
	goto_if_ne VAR_RESULT, WEEKDAY_THURSDAY, Route36_EventScript_ArthurNotThursday
	goto_if_set FLAG_JOHTO_STORY_MET_ARTHUR, Route36_EventScript_ArthurMet
	msgbox Route36_Text_MeetArthurText, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_MET_ARTHUR
	goto Route36_EventScript_ArthurMet
	end

Route36_EventScript_ArthurMet::
	msgbox Route36_Text_ArthurGivesGiftText, MSGBOX_DEFAULT
	checkitemspace ITEM_HARD_STONE
	goto_if_eq VAR_RESULT, FALSE, Route36_EventScript_ArthurBagFull
	giveitem ITEM_HARD_STONE
	setflag FLAG_JOHTO_STORY_GOT_HARD_STONE
	msgbox Route36_Text_ArthurGaveGiftText, MSGBOX_DEFAULT
	release
	end

Route36_EventScript_ArthurAlreadyGaveStone::
	msgbox Route36_Text_ArthurThursdayText, MSGBOX_DEFAULT
	release
	end

Route36_EventScript_ArthurBagFull::
	msgbox Route36_Text_BagFull, MSGBOX_DEFAULT
	release
	end

Route36_EventScript_ArthurNotThursday::
	msgbox Route36_Text_ArthurNotThursdayText, MSGBOX_DEFAULT
	release
	end

Route36_ObjectEvent::
	end

Route36_Text_BagFull:
	.string "Your BAG is full. Make some room and\n"
	.string "come back.$"

@ Project Ditto: NEW LINE for Sasha's review
Route36_Text_RockSmashGuyBand:
	.string "That's a FOCUS BAND.\p"
	.string "A POKéMON holding it may hang on\n"
	.string "when it would have fainted.$"

Route36_Text_UseSquirtbottleText:
	.string "It's a weird tree. Use SQUIRTBOTTLE?$"

Route36_Text_UsedSquirtbottleText:
	.string "{PLAYER} used the SQUIRTBOTTLE.$"

Route36_Text_SudowoodoAttackedText:
	.string "The weird tree doesn't like the\n"
	.string "SQUIRTBOTTLE!\p"
	.string "The weird tree attacked!$"

Route36_Text_FloriaText1:
	.string "I'm the FLOWER SHOP's FLORIA!\p"
	.string "Listen, listen!\p"
	.string "When I sprinkled water on that wiggly\n"
	.string "tree, it jumped right up!\p"
	.string "It just has to be a POKéMON.\p"
	.string "I bet it would be shocked out of its\n"
	.string "disguise if you soaked it!\p"
	.string "I know! I'll tell my sis and borrow her\n"
	.string "water bottle!$"

Route36_Text_FloriaText2:
	.string "When I told my sis about the jiggly\n"
	.string "tree, she said it's dangerous.\p"
	.string "If I beat WHITNEY, I wonder if she'll\n"
	.string "lend me her water bottle…$"

Route36_Text_RockSmashGuyText1:
	.string "Wa-hey!\p"
	.string "I was going to snap that tree with my\n"
	.string "straight-arm punch.\p"
	.string "But I couldn't! I'm a failure!$"

Route36_Text_RockSmashGuyText2:
	.string "Did you clear that wretched tree?\p"
	.string "I'm impressed! I want you to have this.$"

Route36_Text_Route36LassText:
	.string "An odd tree is blocking the way to\n"
	.string "GOLDENROD CITY.\p"
	.string "It's preventing me from shopping.\p"
	.string "Something should be done about it.$"

Route36_Text_Route36LassText_ClearedSudowoodo:
	.string "That odd tree disappeared without a\n"
	.string "trace.\p"
	.string "Oh! That tree was really a POKéMON?$"

Route36_Text_MeetArthurText:
	.string "ARTHUR: Who are you?\p"
	.string "I'm ARTHUR of Thursday.$"

Route36_Text_ArthurGivesGiftText:
	.string "Here. You can have this.$"

Route36_Text_ArthurGaveGiftText:
	.string "ARTHUR: A POKéMON that uses rock-type\n"
	.string "moves should hold on to that.\p"
	.string "It pumps up rock-type attacks.$"

Route36_Text_ArthurThursdayText:
	.string "ARTHUR: I'm ARTHUR of Thursday. I'm the\n"
	.string "second son out of seven children.$"

Route36_Text_ArthurNotThursdayText:
	.string "ARTHUR: Today's not Thursday. How\n"
	.string "disappointing.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route36, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route36Noop1Scene, SCENE_ROUTE36_NOOP
@ Crystal scene script not ported (story state): Route36Noop2Scene, SCENE_ROUTE36_SUICUNE
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route36ArthurCallback
@ Crystal trigger not placed: (20, 7) SCENE_ROUTE36_SUICUNE -> Route36SuicuneScript
@ Crystal trigger not placed: (22, 7) SCENE_ROUTE36_SUICUNE -> Route36SuicuneScript

Route36_TrainerPsychicMark::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_MARK, Route36_PsychicMarkSeenText, Route36_PsychicMarkBeatenText
	msgbox Route36_PsychicMarkAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route36_TrainerSchoolboyAlan1::
	trainerbattle_single TRAINER_JOHTO_SCHOOLBOY_ALAN1, Route36_SchoolboyAlan1SeenText, Route36_SchoolboyAlan1BeatenText
	msgbox Route36_SchoolboyAlanBooksText, MSGBOX_AUTOCLOSE
	end

Route36_FruitTree::
	setvar VAR_0x8008, ITEM_RAWST_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_36, Route36_FruitTree_PickedToday
	goto Route36_FruitTree_Bears

Route36_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route36_FruitTree_Picked
	end

Route36_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_36
	end

Route36_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route36_TrainerTips2::
	msgbox Route36_TrainerTips2Text, MSGBOX_SIGN
	end

Route36_RuinsOfAlphNorthSign::
	msgbox Route36_RuinsOfAlphNorthSignText, MSGBOX_SIGN
	end

Route36_Sign::
	msgbox Route36_SignText, MSGBOX_SIGN
	end

Route36_TrainerTips1::
	msgbox Route36_TrainerTips1Text, MSGBOX_SIGN
	end

Route36_PsychicMarkSeenText:
	.string "I'm going to read your thoughts!$"

Route36_PsychicMarkBeatenText:
	.string "I misread you!$"

Route36_PsychicMarkAfterBattleText:
	.string "I'd be strong if only I could tell what\n"
	.string "my opponent was thinking.$"

Route36_SchoolboyAlan1SeenText:
	.string "Thanks to my studies, I'm ready for any\n"
	.string "POKéMON!$"

Route36_SchoolboyAlan1BeatenText:
	.string "Oops! Computation error?$"

Route36_SchoolboyAlanBooksText:
	.string "Darn. I study five hours a day too.\p"
	.string "There's more to learning than just\n"
	.string "reading books.$"

Route36_TrainerTips2Text:
	.string "TRAINER TIPS\p"
	.string "Use DIG to return to the entrance of\n"
	.string "any place.\p"
	.string "It is convenient for exploring caves\n"
	.string "and other landmarks.$"

Route36_RuinsOfAlphNorthSignText:
	.string "RUINS OF ALPH NORTH ENTRANCE$"

Route36_SignText:
	.string "ROUTE 36$"

Route36_TrainerTips1Text:
	.string "TRAINER TIPS\p"
	.string "POKéMON stats vary--even within the\n"
	.string "same species.\p"
	.string "Their stats may be similar at first.\p"
	.string "However, differences will become\n"
	.string "pronounced as the POKéMON grow.$"
@ END ditto:import_crystal_events
