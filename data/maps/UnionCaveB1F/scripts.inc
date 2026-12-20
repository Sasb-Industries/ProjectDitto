@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for UnionCaveB1F, translated by tools/ditto/import_crystal_events.py.

UnionCaveB1F_MapScripts::
	.byte 0

UnionCaveB1F_TrainerHikerPhillip::
	trainerbattle_single TRAINER_JOHTO_HIKER_PHILLIP, UnionCaveB1F_HikerPhillipSeenText, UnionCaveB1F_HikerPhillipBeatenText
	msgbox UnionCaveB1F_HikerPhillipAfterBattleText, MSGBOX_AUTOCLOSE
	end

UnionCaveB1F_TrainerHikerLeonard::
	trainerbattle_single TRAINER_JOHTO_HIKER_LEONARD, UnionCaveB1F_HikerLeonardSeenText, UnionCaveB1F_HikerLeonardBeatenText
	msgbox UnionCaveB1F_HikerLeonardAfterBattleText, MSGBOX_AUTOCLOSE
	end

UnionCaveB1F_TrainerPokemaniacAndrew::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_ANDREW, UnionCaveB1F_PokemaniacAndrewSeenText, UnionCaveB1F_PokemaniacAndrewBeatenText
	msgbox UnionCaveB1F_PokemaniacAndrewAfterBattleText, MSGBOX_AUTOCLOSE
	end

UnionCaveB1F_TrainerPokemaniacCalvin::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_CALVIN, UnionCaveB1F_PokemaniacCalvinSeenText, UnionCaveB1F_PokemaniacCalvinBeatenText
	msgbox UnionCaveB1F_PokemaniacCalvinAfterBattleText, MSGBOX_AUTOCLOSE
	end

UnionCaveB1F_XDefend::
	finditem ITEM_X_DEFEND
	end

UnionCaveB1F_HikerPhillipSeenText:
	.string "It's been a while since I last saw\n"
	.string "another person.\p"
	.string "Don't be shy. Let's battle!$"

UnionCaveB1F_HikerPhillipBeatenText:
	.string "Uurggh…$"

UnionCaveB1F_HikerPhillipAfterBattleText:
	.string "I've been lost for a long time…\p"
	.string "I don't mind it here, but I am soooo\n"
	.string "hungry!$"

UnionCaveB1F_HikerLeonardSeenText:
	.string "What do you know! A visitor!$"

UnionCaveB1F_HikerLeonardBeatenText:
	.string "Wahahah! You're a feisty one!$"

UnionCaveB1F_HikerLeonardAfterBattleText:
	.string "I live down here.\p"
	.string "You can, too, if you'd like.\p"
	.string "There's plenty of room, you see.$"

UnionCaveB1F_PokemaniacAndrewSeenText:
	.string "Who's there?\p"
	.string "Leave me and my POKéMON alone!$"

UnionCaveB1F_PokemaniacAndrewBeatenText:
	.string "Go… Go away!$"

UnionCaveB1F_PokemaniacAndrewAfterBattleText:
	.string "Just me and my POKéMON. I'm delirious\n"
	.string "with joy.$"

UnionCaveB1F_PokemaniacCalvinSeenText:
	.string "I came all the way here to conduct my\n"
	.string "POKéMON research.\p"
	.string "Let me demonstrate my findings in a\n"
	.string "real battle!$"

UnionCaveB1F_PokemaniacCalvinBeatenText:
	.string "You demonstrated on me!$"

UnionCaveB1F_PokemaniacCalvinAfterBattleText:
	.string "I should compile and announce my study\n"
	.string "findings.\p"
	.string "I might even become famous like\n"
	.string "PROF.ELM.$"
@ END ditto:import_crystal_events
