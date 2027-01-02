
@ Hand script (Project Ditto, Johto area 6). Crystal's Route43CheckIfRocketsScene: while the Rockets
@ hold the gate, every visit to Route 43 means the toll is due again on the way through.
Route43_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route43_OnTransition
	.byte 0

Route43_OnTransition::
	setvar VAR_JOHTO_A6_ROUTE43_TOLL, 0
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route43, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route43CheckIfRocketsScene

Route43_TrainerPokemaniacBen::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_BEN, Route43_PokemaniacBenSeenText, Route43_PokemaniacBenBeatenText
	msgbox Route43_PokemaniacBenAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route43_TrainerPokemaniacBrent::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_BRENT1, Route43_PokemaniacBrentSeenText, Route43_PokemaniacBrentBeatenText
	msgbox Route43_PokemaniacBrentAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route43_TrainerPokemaniacRon::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_RON, Route43_PokemaniacRonSeenText, Route43_PokemaniacRonBeatenText
	msgbox Route43_PokemaniacRonAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route43_TrainerFisherMarvin::
	trainerbattle_single TRAINER_JOHTO_FISHER_MARVIN, Route43_FisherMarvinSeenText, Route43_FisherMarvinBeatenText
	msgbox Route43_FisherMarvinAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route43_TrainerPicnickerTiffany::
	trainerbattle_single TRAINER_JOHTO_PICNICKER_TIFFANY3, Route43_PicnickerTiffanySeenText, Route43_PicnickerTiffanyBeatenText
	msgbox Route43_PicnickerTiffanyWantsPicnicText, MSGBOX_AUTOCLOSE
	end

Route43_TrainerCamperSpencer::
	trainerbattle_single TRAINER_JOHTO_CAMPER_SPENCER, Route43_CamperSpencerSeenText, Route43_CamperSpencerBeatenText
	msgbox Route43_CamperSpencerAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route43_FruitTree::
	setvar VAR_0x8008, ITEM_PERSIM_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_43, Route43_FruitTree_PickedToday
	goto Route43_FruitTree_Bears

Route43_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route43_FruitTree_Picked
	end

Route43_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_43
	end

Route43_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route43_MaxEther::
	finditem ITEM_MAX_ETHER
	end

Route43_Sign1::
	msgbox Route43_Sign1Text, MSGBOX_SIGN
	end

Route43_Sign2::
	msgbox Route43_Sign2Text, MSGBOX_SIGN
	end

Route43_TrainerTips::
	msgbox Route43_TrainerTipsText, MSGBOX_SIGN
	end

Route43_PokemaniacBenSeenText:
	.string "I love POKéMON!\p"
	.string "That's why I started--and why I'll keep\n"
	.string "on collecting POKéMON!$"

Route43_PokemaniacBenBeatenText:
	.string "How could you do this to me?$"

Route43_PokemaniacBenAfterBattleText:
	.string "What else do I like besides POKéMON?\p"
	.string "MARY on the radio. I bet she's cute!$"

Route43_PokemaniacBrentSeenText:
	.string "Hey! Do you have any rare POKéMON?$"

Route43_PokemaniacBrentBeatenText:
	.string "Oh, my poor POKéMON! Darlings!$"

Route43_PokemaniacBrentAfterBattleText:
	.string "I'd be happy just to own a single rare\n"
	.string "POKéMON.$"

Route43_PokemaniacRonSeenText:
	.string "Would you get this?\p"
	.string "Some SILVER guy made fun of my\n"
	.string "POKéMON!\p"
	.string "Darn it! My POKéMON's great!$"

Route43_PokemaniacRonBeatenText:
	.string "My NIDOKING did pretty right on!$"

Route43_PokemaniacRonAfterBattleText:
	.string "It's okay for people to like different\n"
	.string "types of POKéMON.\p"
	.string "POKéMON isn't just about having the\n"
	.string "most powerful one.$"

Route43_FisherMarvinSeenText:
	.string "I'm in a slump.\p"
	.string "Maybe it's the gear I'm using.\p"
	.string "Let's battle for a change of pace!$"

Route43_FisherMarvinBeatenText:
	.string "I lost, but I feel better anyway.$"

Route43_FisherMarvinAfterBattleText:
	.string "KURT's LURE BALL is the best for\n"
	.string "catching hooked POKéMON.\p"
	.string "It's much more effective than a ULTRA\n"
	.string "BALL.$"

Route43_PicnickerTiffanySeenText:
	.string "Are you going to LAKE OF RAGE too?\p"
	.string "Let's play for a little while!$"

Route43_PicnickerTiffanyBeatenText:
	.string "I played too much!$"

Route43_PicnickerTiffanyWantsPicnicText:
	.string "I'm having a picnic with POKéMON.\p"
	.string "Won't you join us?$"

Route43_CamperSpencerSeenText:
	.string "I can do so much with my POKéMON-- it's\n"
	.string "super-fun!$"

Route43_CamperSpencerBeatenText:
	.string "Losing isn't fun at all…$"

Route43_CamperSpencerAfterBattleText:
	.string "What is going on at LAKE OF RAGE?\p"
	.string "We were planning to camp there.$"

Route43_Sign1Text:
	.string "ROUTE 43\n"
	.string "LAKE OF RAGE - MAHOGANY TOWN$"

Route43_Sign2Text:
	.string "ROUTE 43\n"
	.string "LAKE OF RAGE - MAHOGANY TOWN$"

Route43_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "All POKéMON have pros and cons\n"
	.string "depending on their types.\p"
	.string "If their types differ, a higher- level\n"
	.string "POKéMON may lose in battle.\p"
	.string "Learn which types are strong and weak\n"
	.string "against your POKéMON's type.$"
@ END ditto:import_crystal_events
