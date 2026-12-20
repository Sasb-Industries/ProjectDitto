@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route44, translated by tools/ditto/import_crystal_events.py.

Route44_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherWilton1)
Route44_TrainerFisherWilton1::
	msgbox Route44_FisherWilton1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherEdgar)
Route44_TrainerFisherEdgar::
	msgbox Route44_FisherEdgarSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPsychicPhil)
Route44_TrainerPsychicPhil::
	msgbox Route44_PsychicPhilSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacZach)
Route44_TrainerPokemaniacZach::
	msgbox Route44_PokemaniacZachSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBirdKeeperVance1)
Route44_TrainerBirdKeeperVance1::
	msgbox Route44_BirdKeeperVance1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermAllen)
Route44_TrainerCooltrainermAllen::
	msgbox Route44_CooltrainermAllenSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfCybil)
Route44_TrainerCooltrainerfCybil::
	msgbox Route44_CooltrainerfCybilSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_44; Crystal Route44FruitTree)
Route44_FruitTree::
	end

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

Route44_FisherWilton1SeenText_Placeholder:
	.string "Aack! You made me lose a POLIWAG!$"

Route44_FisherEdgarSeenText_Placeholder:
	.string "I fish until I can't anymore.$"

Route44_PsychicPhilSeenText_Placeholder:
	.string "I'm gonna win, for sure!$"

Route44_PokemaniacZachSeenText_Placeholder:
	.string "I'll do anything to get my hands on rare\n"
	.string "POKéMON!$"

Route44_BirdKeeperVance1SeenText_Placeholder:
	.string "Do you know about the legendary bird\n"
	.string "POKéMON?$"

Route44_CooltrainermAllenSeenText_Placeholder:
	.string "I can tell you're a good trainer by\n"
	.string "looking at you.$"

Route44_CooltrainerfCybilSeenText_Placeholder:
	.string "You look strong.$"

Route44_Sign1Text:
	.string "ROUTE 44 ICE PATH AHEAD$"

Route44_Sign2Text:
	.string "ROUTE 44 MAHOGANY TOWN - BLACKTHORN\n"
	.string "CITY$"
@ END ditto:import_crystal_events
