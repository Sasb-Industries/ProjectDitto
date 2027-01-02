@ Project Ditto: Route 27 (johto_scripting.md, area 1). The only way here from KANTO is through TOHJO
@ FALLS, out of its west door at (26,5): the fisher by the door greets the player there, once
@ (Crystal: "your first step into KANTO"; JOHTO here). The three triggers around the door's landing tile
@ (26,6) are all the ways on from it.
Route27_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route27_OnTransition
	.byte 0

@ The New Bark house becomes the blackout respawn only west of the falls: a player still on the KANTO side
@ of them (no WATERFALL yet) must not wake up past them.
Route27_OnTransition:
	setflag FLAG_JOHTO_A1_ARRIVED
	goto_if_set FLAG_JOHTO_VISITED_NEW_BARK_TOWN, Route27_EventScript_TransitionDone
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8004, 31, Route27_EventScript_TransitionDone
	setrespawn HEAL_LOCATION_JOHTO_PLAYERS_HOUSE
Route27_EventScript_TransitionDone:
	end

@ Stepped south from the door's landing tile.
Route27_FirstStepSouth::
	lockall
	goto_if_set FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER, Route27_EventScript_FirstStepDone
	@ A game that has seen NEW BARK came another way once (the old one-way ledge): say nothing.
	goto_if_set FLAG_JOHTO_VISITED_NEW_BARK_TOWN, Route27_EventScript_FirstStepMissed
	call Route27_EventScript_FisherCalls
	applymovement LOCALID_ROUTE27_FISHER, Route27_Movement_FisherToSouth
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call Route27_EventScript_FirstStepSpeech
	applymovement LOCALID_ROUTE27_FISHER, Route27_Movement_FisherBackFromSouth
	waitmovement 0
	releaseall
	end

@ Stepped east.
Route27_FirstStepEast::
	lockall
	goto_if_set FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER, Route27_EventScript_FirstStepDone
	goto_if_set FLAG_JOHTO_VISITED_NEW_BARK_TOWN, Route27_EventScript_FirstStepMissed
	call Route27_EventScript_FisherCalls
	applymovement LOCALID_ROUTE27_FISHER, Route27_Movement_FisherToEast
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	call Route27_EventScript_FirstStepSpeech
	applymovement LOCALID_ROUTE27_FISHER, Route27_Movement_FisherBackFromEast
	waitmovement 0
	releaseall
	end

@ Stepped west.
Route27_FirstStepWest::
	lockall
	goto_if_set FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER, Route27_EventScript_FirstStepDone
	goto_if_set FLAG_JOHTO_VISITED_NEW_BARK_TOWN, Route27_EventScript_FirstStepMissed
	call Route27_EventScript_FisherCalls
	applymovement LOCALID_ROUTE27_FISHER, Route27_Movement_FisherToWest
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call Route27_EventScript_FirstStepSpeech
	applymovement LOCALID_ROUTE27_FISHER, Route27_Movement_FisherBackFromWest
	waitmovement 0
	releaseall
	end

Route27_EventScript_FirstStepMissed::
	setflag FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER
	goto Route27_EventScript_FirstStepDone
	end

Route27_EventScript_FirstStepDone::
	setvar VAR_TEMP_F, 1
	releaseall
	end

Route27_EventScript_FisherCalls::
	setvar VAR_TEMP_F, 1
	setflag FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER
	playse SE_PIN
	applymovement LOCALID_ROUTE27_FISHER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Route27_FisherHey
	closemessage
	return

Route27_EventScript_FirstStepSpeech::
	msgbox Route27_Text_FirstStepIntoJohto
	closemessage
	return

@ He watches the door from (27,8).
Route27_Movement_FisherToSouth:
	walk_up
	walk_in_place_faster_left
	step_end

Route27_Movement_FisherBackFromSouth:
	walk_down
	walk_in_place_faster_up
	step_end

Route27_Movement_FisherToEast:
	walk_up
	walk_in_place_faster_up
	step_end

Route27_Movement_FisherBackFromEast:
	walk_down
	walk_in_place_faster_up
	step_end

Route27_Movement_FisherToWest:
	walk_up
	walk_up
	walk_left
	walk_in_place_faster_left
	step_end

Route27_Movement_FisherBackFromWest:
	walk_right
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

@ Project Ditto: NEW LINE for Sasha's review (Crystal says "first step into KANTO ... check your POKeGEAR MAP")
Route27_Text_FirstStepIntoJohto:
	.string "Do you know what you just did?\p"
	.string "Coming out of TOHJO FALLS there,\n"
	.string "you took your first step into JOHTO!\p"
	.string "Check a map if you don't believe me.$"

Route27_FisherHey:
	.string "Hey!$"

@ Talked to afterwards (he cannot be reached before a trigger has fired).
Route27_FisherScript::
	msgbox Route27_Text_FisherAfter, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
Route27_Text_FisherAfter:
	.string "Going back to KANTO? Then it's up\n"
	.string "TOHJO FALLS again.\p"
	.string "The fish here swim up that waterfall\n"
	.string "like it's nothing.$"

@ Project Ditto: NEW LINE for Sasha's review
Route27_TrainerCooltrainerfMegan::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_MEGAN, Route27_CooltrainerfMeganSeenText, Route27_CooltrainerfMeganBeatenText
	msgbox Route27_Text_MeganAfter, MSGBOX_AUTOCLOSE
	end

Route27_Text_MeganAfter:
	.string "I'm checking out pre- and\n"
	.string "postevolution POKéMON.\p"
	.string "Some of them won't change until the sun\n"
	.string "goes down. I stay up late for those!$"

Route27_CooltrainerfMeganSeenText:
	.string "It's rare to see anyone come here.\p"
	.string "Are you training on your own?$"

Route27_CooltrainerfMeganBeatenText:
	.string "Oh! You're really strong!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route27, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route27Noop1Scene, SCENE_ROUTE27_FIRST_STEP_INTO_KANTO
@ Crystal scene script not ported (story state): Route27Noop2Scene, SCENE_ROUTE27_NOOP
@ Crystal trigger not placed: (18, 10) SCENE_ROUTE27_FIRST_STEP_INTO_KANTO -> FirstStepIntoKantoLeftScene
@ Crystal trigger not placed: (19, 10) SCENE_ROUTE27_FIRST_STEP_INTO_KANTO -> FirstStepIntoKantoRightScene

Route27_TrainerCooltrainermBlake::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_BLAKE, Route27_CooltrainermBlakeSeenText, Route27_CooltrainermBlakeBeatenText
	msgbox Route27_CooltrainermBlakeAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route27_TrainerCooltrainermBrian::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_BRIAN, Route27_CooltrainermBrianSeenText, Route27_CooltrainermBrianBeatenText
	msgbox Route27_CooltrainermBrianAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route27_TrainerCooltrainerfReena::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_REENA1, Route27_CooltrainerfReenaSeenText, Route27_CooltrainerfReenaBeatenText
	msgbox Route27_CooltrainerfReenaAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route27_TrainerPsychicGilbert::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_GILBERT, Route27_PsychicGilbertSeenText, Route27_PsychicGilbertBeatenText
	msgbox Route27_PsychicGilbertAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route27_TrainerBirdKeeperJose2::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_JOSE2, Route27_BirdKeeperJose2SeenText, Route27_BirdKeeperJose2BeatenText
	msgbox Route27_BirdKeeperJose2AfterBattleText, MSGBOX_AUTOCLOSE
	end

Route27_RareCandy::
	finditem ITEM_RARE_CANDY
	end

Route27_TohjoFallsSign::
	msgbox Route27_TohjoFallsSignText, MSGBOX_SIGN
	end

Route27_CooltrainermBlakeSeenText:
	.string "You look pretty strong. Let me battle\n"
	.string "you!$"

Route27_CooltrainermBlakeBeatenText:
	.string "Yow!$"

Route27_CooltrainermBlakeAfterBattleText:
	.string "If you prevail on this harsh trek, the\n"
	.string "truth will be revealed!\p"
	.string "Heh, sorry, I just wanted to say\n"
	.string "something cool.$"

Route27_CooltrainermBrianSeenText:
	.string "Hm? You're good, aren't you?$"

Route27_CooltrainermBrianBeatenText:
	.string "Just as I thought!$"

Route27_CooltrainermBrianAfterBattleText:
	.string "A good trainer can recognize other good\n"
	.string "trainers.$"

Route27_CooltrainerfReenaSeenText:
	.string "You shouldn't underestimate the wild\n"
	.string "POKéMON in these parts.$"

Route27_CooltrainerfReenaBeatenText:
	.string "Oh! You're much too strong!$"

Route27_CooltrainerfReenaAfterBattleText:
	.string "You're just a kid, but you're not to be\n"
	.string "underestimated either.$"

Route27_PsychicGilbertSeenText:
	.string "Don't say a thing!\p"
	.string "Let me guess what you're thinking.\p"
	.string "Mmmmmmm…\p"
	.string "I got it! You're on the POKéMON LEAGUE\n"
	.string "challenge!$"

Route27_PsychicGilbertBeatenText:
	.string "You're too much!$"

Route27_PsychicGilbertAfterBattleText:
	.string "With your skills, you'll do well at the\n"
	.string "LEAGUE.\p"
	.string "That's what my premonition says.$"

Route27_BirdKeeperJose2SeenText:
	.string "Tweet! Tweet! Tetweet!$"

Route27_BirdKeeperJose2BeatenText:
	.string "Tweet!$"

Route27_BirdKeeperJose2AfterBattleText:
	.string "BIRD KEEPERS like me mimic bird whistles\n"
	.string "to command POKéMON.$"

Route27_TohjoFallsSignText:
	.string "TOHJO FALLS\n"
	.string "THE LINK BETWEEN KANTO AND JOHTO$"
@ END ditto:import_crystal_events
