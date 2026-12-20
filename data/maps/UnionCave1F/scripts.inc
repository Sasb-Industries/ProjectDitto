UnionCave1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for UnionCave1F, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerDaniel)
UnionCave1F_TrainerHikerDaniel::
	msgbox UnionCave1F_HikerDanielSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacLarry)
UnionCave1F_TrainerPokemaniacLarry::
	msgbox UnionCave1F_PokemaniacLarrySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerRussell)
UnionCave1F_TrainerHikerRussell::
	msgbox UnionCave1F_HikerRussellSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFirebreatherRay)
UnionCave1F_TrainerFirebreatherRay::
	msgbox UnionCave1F_FirebreatherRaySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFirebreatherBill)
UnionCave1F_TrainerFirebreatherBill::
	msgbox UnionCave1F_FirebreatherBillSeenText_Placeholder, MSGBOX_NPC
	end

UnionCave1F_GreatBall::
	finditem ITEM_GREAT_BALL
	end

UnionCave1F_XAttack::
	finditem ITEM_X_ATTACK
	end

UnionCave1F_Potion::
	finditem ITEM_POTION
	end

UnionCave1F_Awakening::
	finditem ITEM_AWAKENING
	end

UnionCave1F_HikerDanielSeenText_Placeholder:
	.string "Whoa! What a surprise!$"

UnionCave1F_PokemaniacLarrySeenText_Placeholder:
	.string "I roam far and wide in search of\n"
	.string "POKéMON.$"

UnionCave1F_HikerRussellSeenText_Placeholder:
	.string "You're headed to AZALEA, are you?$"

UnionCave1F_FirebreatherRaySeenText_Placeholder:
	.string "If it's light, a cave isn't scary.$"

UnionCave1F_FirebreatherBillSeenText_Placeholder:
	.string "ZUBAT's SUPERSONIC keeps confusing my\n"
	.string "POKéMON.$"
@ END ditto:import_crystal_events
