UnionCaveB2F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for UnionCaveB2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, UnionCaveB2FLaprasCallback

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermNick)
UnionCaveB2F_TrainerCooltrainermNick::
	msgbox UnionCaveB2F_CooltrainermNickSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfGwen)
UnionCaveB2F_TrainerCooltrainerfGwen::
	msgbox UnionCaveB2F_CooltrainerfGwenSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfEmma)
UnionCaveB2F_TrainerCooltrainerfEmma::
	msgbox UnionCaveB2F_CooltrainerfEmmaSeenText_Placeholder, MSGBOX_NPC
	end

UnionCaveB2F_Elixer::
	finditem ITEM_ELIXIR
	end

UnionCaveB2F_HyperPotion::
	finditem ITEM_HYPER_POTION
	end

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal UnionCaveLapras)
UnionCaveB2F_UnionCaveLapras::
	end

UnionCaveB2F_CooltrainermNickSeenText_Placeholder:
	.string "There are two kinds of people.$"

UnionCaveB2F_CooltrainerfGwenSeenText_Placeholder:
	.string "I'm in training. Care for a round?$"

UnionCaveB2F_CooltrainerfEmmaSeenText_Placeholder:
	.string "If the POKéMON I liked were there, I'd\n"
	.string "go anywhere.$"
@ END ditto:import_crystal_events
