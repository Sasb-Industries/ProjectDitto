@ Project Ditto: SAILOR STANLY, asleep in an empty cabin (Crystal heals the party after the battle).
FastShipCabins_NNW_NNE_NE_FastShipLazySailorScript::
	lock
	playbgm MUS_GSC_HIKER_ENCOUNTER, FALSE
	faceplayer
	msgbox FastShipLazySailor_Text_SailorStanlySeenText
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_SAILOR_STANLY, FastShipLazySailor_Text_SailorStanlyBeatenText
	special HealPlayerParty
	msgbox FastShipLazySailor_Text_SailorStanlyAfterBattleText
	closemessage
	setflag FLAG_JOHTO_SHIP_LAZY_SAILOR
	goto_if_eq VAR_FACING, DIR_EAST, FastShipLazySailor_EventScript_LeaveAround
	applymovement LOCALID_SHIP_LAZY_SAILOR, FastShipLazySailor_Movement_Leave
	goto FastShipLazySailor_EventScript_Gone

FastShipLazySailor_EventScript_LeaveAround::
	applymovement LOCALID_SHIP_LAZY_SAILOR, FastShipLazySailor_Movement_LeaveAround
FastShipLazySailor_EventScript_Gone::
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_SHIP_LAZY_SAILOR
	release
	end

FastShipLazySailor_Movement_Leave:
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

FastShipLazySailor_Movement_LeaveAround:
	walk_down
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	step_end

FastShipLazySailor_Text_SailorStanlySeenText:
	.string "Yeah, I'm a sailor, all right.\p"
	.string "I wasn't goofing off!\p"
	.string "This cabin was vacant, so I just took a\n"
	.string "quick nap!\p"
	.string "Ah, forget it! Let's battle!$"

FastShipLazySailor_Text_SailorStanlyBeatenText:
	.string "Sorry! It's all my fault!$"

FastShipLazySailor_Text_SailorStanlyAfterBattleText:
	.string "Being a sailor, I have to do physical\n"
	.string "labor. It's exhausting!$"

@ Project Ditto: NEW LINE for Sasha's review (there are no radio shows to hear)
FastShipCabins_NNW_NNE_NE_PokemaniacEthanSeenText:
	.string "Do you know MARY? She's a big star in\n"
	.string "GOLDENROD.$"

@ Project Ditto: NEW LINE for Sasha's review (there are no radio shows to hear)
FastShipCabins_NNW_NNE_NE_PokemaniacEthanAfterBattleText:
	.string "MARY's the best!\p"
	.string "I want to visit GOLDENROD's RADIO\n"
	.string "TOWER and see her!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShipCabins_NNW_NNE_NE, translated by tools/ditto/import_crystal_events.py.

FastShipCabins_NNW_NNE_NE_MapScripts::
	.byte 0

FastShipCabins_NNW_NNE_NE_TrainerCooltrainermSean::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_SEAN, FastShipCabins_NNW_NNE_NE_CooltrainermSeanSeenText, FastShipCabins_NNW_NNE_NE_CooltrainermSeanBeatenText
	msgbox FastShipCabins_NNW_NNE_NE_CooltrainermSeanAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_NNW_NNE_NE_TrainerCooltrainerfCarol::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_CAROL, FastShipCabins_NNW_NNE_NE_CooltrainerfCarolSeenText, FastShipCabins_NNW_NNE_NE_CooltrainerfCarolBeatenText
	msgbox FastShipCabins_NNW_NNE_NE_CooltrainerfCarolAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_NNW_NNE_NE_TrainerPokemaniacEthan::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_ETHAN, FastShipCabins_NNW_NNE_NE_PokemaniacEthanSeenText, FastShipCabins_NNW_NNE_NE_PokemaniacEthanBeatenText
	msgbox FastShipCabins_NNW_NNE_NE_PokemaniacEthanAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_NNW_NNE_NE_TrainerHikerNoland::
	trainerbattle_single TRAINER_JOHTO_HIKER_NOLAND, FastShipCabins_NNW_NNE_NE_HikerNolandSeenText, FastShipCabins_NNW_NNE_NE_HikerNolandBeatenText
	msgbox FastShipCabins_NNW_NNE_NE_HikerNolandAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_NNW_NNE_NE_TrainerGentlemanEdward::
	trainerbattle_single TRAINER_JOHTO_GENTLEMAN_EDWARD, FastShipCabins_NNW_NNE_NE_GentlemanEdwardSeenText, FastShipCabins_NNW_NNE_NE_GentlemanEdwardBeatenText
	msgbox FastShipCabins_NNW_NNE_NE_GentlemanEdwardAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_NNW_NNE_NE_TrainerBurglarCorey::
	trainerbattle_single TRAINER_JOHTO_BURGLAR_COREY, FastShipCabins_NNW_NNE_NE_BurglarCoreySeenText, FastShipCabins_NNW_NNE_NE_BurglarCoreyBeatenText
	msgbox FastShipCabins_NNW_NNE_NE_BurglarCoreyAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_NNW_NNE_NE_Trashcan::
	goto DittoJohto_EventScript_TrashCan

FastShipCabins_NNW_NNE_NE_CooltrainermSeanSeenText:
	.string "I'm going to KANTO to test my skills.$"

FastShipCabins_NNW_NNE_NE_CooltrainermSeanBeatenText:
	.string "I wanted to win!$"

FastShipCabins_NNW_NNE_NE_CooltrainermSeanAfterBattleText:
	.string "Trainers from JOHTO can battle with\n"
	.string "KANTO GYM LEADERS.$"

FastShipCabins_NNW_NNE_NE_CooltrainerfCarolSeenText:
	.string "I'm training to become the CHAMP!$"

FastShipCabins_NNW_NNE_NE_CooltrainerfCarolBeatenText:
	.string "What's so different between us?$"

FastShipCabins_NNW_NNE_NE_CooltrainerfCarolAfterBattleText:
	.string "I'm going to beat you someday!$"

FastShipCabins_NNW_NNE_NE_PokemaniacEthanBeatenText:
	.string "Gyaaaah!$"

FastShipCabins_NNW_NNE_NE_HikerNolandSeenText:
	.string "Are you alone? Then let's battle!$"

FastShipCabins_NNW_NNE_NE_HikerNolandBeatenText:
	.string "That's too much to handle!$"

FastShipCabins_NNW_NNE_NE_HikerNolandAfterBattleText:
	.string "I wonder if there are any mountains\n"
	.string "worth climbing in KANTO?$"

FastShipCabins_NNW_NNE_NE_GentlemanEdwardSeenText:
	.string "Oh, no. I've lost something that's very\n"
	.string "important.$"

FastShipCabins_NNW_NNE_NE_GentlemanEdwardBeatenText:
	.string "I… I can't find it…$"

FastShipCabins_NNW_NNE_NE_GentlemanEdwardAfterBattleText:
	.string "I give up. You don't have to look. Just\n"
	.string "forget about it!$"

FastShipCabins_NNW_NNE_NE_BurglarCoreySeenText:
	.string "Yeehaw! Lucky!$"

FastShipCabins_NNW_NNE_NE_BurglarCoreyBeatenText:
	.string "How unlucky! I lost!$"

FastShipCabins_NNW_NNE_NE_BurglarCoreyAfterBattleText:
	.string "I found a pretty coin here.\p"
	.string "Someone must have lost it…$"
@ END ditto:import_crystal_events
