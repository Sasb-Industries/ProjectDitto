@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route44, translated by tools/ditto/import_crystal_events.py.

Route44_MapScripts::
	.byte 0

Route44_TrainerFisherWilton1::
	trainerbattle_single TRAINER_JOHTO_FISHER_WILTON1, Route44_FisherWilton1SeenText, Route44_FisherWilton1BeatenText
	msgbox Route44_FisherWiltonHugePoliwagText, MSGBOX_AUTOCLOSE
	end

Route44_TrainerFisherEdgar::
	trainerbattle_single TRAINER_JOHTO_FISHER_EDGAR, Route44_FisherEdgarSeenText, Route44_FisherEdgarBeatenText
	msgbox Route44_FisherEdgarAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route44_TrainerPsychicPhil::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_PHIL, Route44_PsychicPhilSeenText, Route44_PsychicPhilBeatenText
	msgbox Route44_PsychicPhilAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route44_TrainerPokemaniacZach::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_ZACH, Route44_PokemaniacZachSeenText, Route44_PokemaniacZachBeatenText
	msgbox Route44_PokemaniacZachAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route44_TrainerBirdKeeperVance1::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_VANCE1, Route44_BirdKeeperVance1SeenText, Route44_BirdKeeperVance1BeatenText
	msgbox Route44_BirdKeeperVanceLegendaryBirdsText, MSGBOX_AUTOCLOSE
	end

Route44_TrainerCooltrainermAllen::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_ALLEN, Route44_CooltrainermAllenSeenText, Route44_CooltrainermAllenBeatenText
	msgbox Route44_CooltrainermAllenAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route44_TrainerCooltrainerfCybil::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_CYBIL, Route44_CooltrainerfCybilSeenText, Route44_CooltrainerfCybilBeatenText
	msgbox Route44_CooltrainerfCybilAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route44_FruitTree::
	setvar VAR_0x8008, ITEM_ASPEAR_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_44, Route44_FruitTree_PickedToday
	goto Route44_FruitTree_Bears

Route44_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route44_FruitTree_Picked
	end

Route44_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_44
	end

Route44_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route44_MaxRevive::
	finditem ITEM_MAX_REVIVE
	end

Route44_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

Route44_MaxRepel::
	finditem ITEM_MAX_REPEL
	end

Route44_Sign1::
	msgbox Route44_Sign1Text, MSGBOX_SIGN
	end

Route44_Sign2::
	msgbox Route44_Sign2Text, MSGBOX_SIGN
	end

Route44_FisherWilton1SeenText:
	.string "Aack! You made me lose a POLIWAG!\p"
	.string "What are you going to do about it?$"

Route44_FisherWilton1BeatenText:
	.string "Just forget about it.$"

Route44_FisherWiltonHugePoliwagText:
	.string "That POLIWAG that got away… It was\n"
	.string "huge.\p"
	.string "I swear it must've been 16 feet long!$"

Route44_FisherEdgarSeenText:
	.string "I fish until I can't anymore.\p"
	.string "I also battle until I drop.\p"
	.string "That's my relationship with my POKéMON.$"

Route44_FisherEdgarBeatenText:
	.string "Hmmmm… This isn't right.$"

Route44_FisherEdgarAfterBattleText:
	.string "That's 100 wins to 101 losses.\p"
	.string "I won't battle again for a while.$"

Route44_PsychicPhilSeenText:
	.string "I'm gonna win, for sure!$"

Route44_PsychicPhilBeatenText:
	.string "Arrgh… That's a shocking loss…$"

Route44_PsychicPhilAfterBattleText:
	.string "It's important to have conviction on\n"
	.string "your side.$"

Route44_PokemaniacZachSeenText:
	.string "I'll do anything to get my hands on rare\n"
	.string "POKéMON!$"

Route44_PokemaniacZachBeatenText:
	.string "Oooh, your POKéMON are so appealing.$"

Route44_PokemaniacZachAfterBattleText:
	.string "If a POKéMON has different colors from\n"
	.string "usual, it's more valuable.\p"
	.string "What? You mean that's not true?$"

Route44_BirdKeeperVance1SeenText:
	.string "Do you know about the legendary bird\n"
	.string "POKéMON?$"

Route44_BirdKeeperVance1BeatenText:
	.string "Whew! You're hot stuff.$"

Route44_BirdKeeperVanceLegendaryBirdsText:
	.string "ARTICUNO, ZAPDOS and MOLTRES are the\n"
	.string "three legendary bird POKéMON.\p"
	.string "I heard there are other legendary\n"
	.string "birds, though.$"

Route44_CooltrainermAllenSeenText:
	.string "I can tell you're a good trainer by\n"
	.string "looking at you.\p"
	.string "I'm good at POKéMON, and I can see that\n"
	.string "you are too.$"

Route44_CooltrainermAllenBeatenText:
	.string "Tch! It's a total loss on my part.$"

Route44_CooltrainermAllenAfterBattleText:
	.string "Wow. You have a lot of BADGES.\p"
	.string "No wonder you're so tough.\p"
	.string "I wonder if ECRUTEAK GYM's MORTY is\n"
	.string "still in training?\p"
	.string "He really hammered me.$"

Route44_CooltrainerfCybilSeenText:
	.string "You look strong.\p"
	.string "Good trainers seek tough opponents\n"
	.string "instinctively.$"

Route44_CooltrainerfCybilBeatenText:
	.string "Nope! This won't do at all.$"

Route44_CooltrainerfCybilAfterBattleText:
	.string "We all get better by experiencing many\n"
	.string "battles.\p"
	.string "I battled a lot to become what I am\n"
	.string "today--an elite.$"

Route44_Sign1Text:
	.string "ROUTE 44\n"
	.string "ICE PATH AHEAD$"

Route44_Sign2Text:
	.string "ROUTE 44\p"
	.string "MAHOGANY TOWN - BLACKTHORN CITY$"
@ END ditto:import_crystal_events
