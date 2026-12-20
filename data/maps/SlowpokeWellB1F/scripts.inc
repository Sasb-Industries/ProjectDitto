@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SlowpokeWellB1F, translated by tools/ditto/import_crystal_events.py.

SlowpokeWellB1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM29)
SlowpokeWellB1F_TrainerGruntM29::
	msgbox SlowpokeWellB1F_GruntM29SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM1)
SlowpokeWellB1F_TrainerGruntM1::
	msgbox SlowpokeWellB1F_GruntM1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM2)
SlowpokeWellB1F_TrainerGruntM2::
	msgbox SlowpokeWellB1F_GruntM2SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntF1)
SlowpokeWellB1F_TrainerGruntF1::
	msgbox SlowpokeWellB1F_GruntF1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: iftrue; Crystal SlowpokeWellB1FSlowpokeWithMailScript)
SlowpokeWellB1F_SlowpokeWithMailScript::
	msgbox SlowpokeWellB1F_SlowpokeWithMailText_Placeholder, MSGBOX_NPC
	end

SlowpokeWellB1F_TaillessSlowpokeScript::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox SlowpokeWellB1F_TaillessSlowpokeText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SlowpokeWellB1F_KurtScript::
	msgbox SlowpokeWellB1F_KurtText, MSGBOX_NPC
	end

SlowpokeWellB1F_SuperPotion::
	finditem ITEM_SUPER_POTION
	end

SlowpokeWellB1F_GruntM29SeenText_Placeholder:
	.string "Darn! I was standing guard up top when\n"
	.string "some old coot yelled at me.$"

SlowpokeWellB1F_GruntM1SeenText_Placeholder:
	.string "What do you want?$"

SlowpokeWellB1F_GruntM2SeenText_Placeholder:
	.string "Quit taking SLOW-POKETAILS?$"

SlowpokeWellB1F_GruntF1SeenText_Placeholder:
	.string "Stop taking TAILS?$"

SlowpokeWellB1F_SlowpokeWithMailText_Placeholder:
	.string "A SLOWPOKE with its TAIL cut off…$"

SlowpokeWellB1F_TaillessSlowpokeText:
	.string "A SLOWPOKE with its TAIL cut off…$"

SlowpokeWellB1F_KurtText:
	.string "KURT: Hey there, {PLAYER}!\p"
	.string "The guard up top took off when I\n"
	.string "shouted at him.\p"
	.string "But then I took a tumble down the WELL.\p"
	.string "I slammed down hard on my back, so I\n"
	.string "can't move.\p"
	.string "Rats! If I were fit, my POKéMON would've\n"
	.string "punished them…\p"
	.string "Ah, it can't be helped.\p"
	.string "{PLAYER}, show them how gutsy you are in\n"
	.string "my place!$"
@ END ditto:import_crystal_events
