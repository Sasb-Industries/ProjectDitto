UnionCaveB1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for UnionCaveB1F, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerPhillip)
UnionCaveB1F_TrainerHikerPhillip::
	msgbox UnionCaveB1F_HikerPhillipSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerLeonard)
UnionCaveB1F_TrainerHikerLeonard::
	msgbox UnionCaveB1F_HikerLeonardSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacAndrew)
UnionCaveB1F_TrainerPokemaniacAndrew::
	msgbox UnionCaveB1F_PokemaniacAndrewSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacCalvin)
UnionCaveB1F_TrainerPokemaniacCalvin::
	msgbox UnionCaveB1F_PokemaniacCalvinSeenText_Placeholder, MSGBOX_NPC
	end

UnionCaveB1F_XDefend::
	finditem ITEM_X_DEFEND
	end

UnionCaveB1F_HikerPhillipSeenText_Placeholder:
	.string "It's been a while since I last saw\n"
	.string "another person.$"

UnionCaveB1F_HikerLeonardSeenText_Placeholder:
	.string "What do you know! A visitor!$"

UnionCaveB1F_PokemaniacAndrewSeenText_Placeholder:
	.string "Who's there?$"

UnionCaveB1F_PokemaniacCalvinSeenText_Placeholder:
	.string "I came all the way here to conduct my\n"
	.string "POKéMON research.$"
@ END ditto:import_crystal_events
