@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SlowpokeWellB1F, translated by tools/ditto/import_crystal_events.py.

SlowpokeWellB1F_MapScripts::
	.byte 0

SlowpokeWellB1F_TrainerGruntM29::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_29, SlowpokeWellB1F_GruntM29SeenText, SlowpokeWellB1F_GruntM29BeatenText
	msgbox SlowpokeWellB1F_GruntM29AfterBattleText, MSGBOX_AUTOCLOSE
	end

SlowpokeWellB1F_TrainerGruntM1::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_1, SlowpokeWellB1F_GruntM1SeenText, SlowpokeWellB1F_GruntM1BeatenText
	msgbox SlowpokeWellB1F_TrainerGruntM1WhenTalkText, MSGBOX_AUTOCLOSE
	end

SlowpokeWellB1F_TrainerGruntM2::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_2, SlowpokeWellB1F_GruntM2SeenText, SlowpokeWellB1F_GruntM2BeatenText
	msgbox SlowpokeWellB1F_GruntM2AfterBattleText, MSGBOX_AUTOCLOSE
	end

SlowpokeWellB1F_TrainerGruntF1::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_1, SlowpokeWellB1F_GruntF1SeenText, SlowpokeWellB1F_GruntF1BeatenText
	msgbox SlowpokeWellB1F_GruntF1AfterBattleText, MSGBOX_AUTOCLOSE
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

SlowpokeWellB1F_GruntM29SeenText:
	.string "Darn! I was standing guard up top when\n"
	.string "some old coot yelled at me.\p"
	.string "He startled me so much that I fell down\n"
	.string "here.\p"
	.string "I think I'll vent my anger by taking it\n"
	.string "out on you!$"

SlowpokeWellB1F_GruntM29BeatenText:
	.string "Arrgh! This is NOT my day!$"

SlowpokeWellB1F_GruntM29AfterBattleText:
	.string "Sure, we've been hacking the tails off\n"
	.string "SLOWPOKE and selling them.\p"
	.string "Everything we do is for profit.\p"
	.string "That's right! We're TEAM ROCKET, and\n"
	.string "we'll do anything for money!$"

SlowpokeWellB1F_GruntM1SeenText:
	.string "What do you want?\p"
	.string "If you interrupt our work, don't expect\n"
	.string "any mercy!$"

SlowpokeWellB1F_GruntM1BeatenText:
	.string "You did OK today, but wait till next\n"
	.string "time!$"

SlowpokeWellB1F_TrainerGruntM1WhenTalkText:
	.string "Yeah, TEAM ROCKET was broken up three\n"
	.string "years ago.\p"
	.string "But we continued our activities\n"
	.string "underground.\p"
	.string "Now you can have fun watching us stir\n"
	.string "up trouble!$"

SlowpokeWellB1F_GruntM2SeenText:
	.string "Quit taking SLOW-POKETAILS?\p"
	.string "If we obeyed you, TEAM ROCKET's rep\n"
	.string "would be ruined!$"

SlowpokeWellB1F_GruntM2BeatenText:
	.string "Just… Too strong…$"

SlowpokeWellB1F_GruntM2AfterBattleText:
	.string "We need the money, but selling\n"
	.string "SLOW-POKETAILS?\p"
	.string "It's tough being a ROCKET GRUNT!$"

SlowpokeWellB1F_GruntF1SeenText:
	.string "Stop taking TAILS?\p"
	.string "Yeah, just try to defeat all of us!$"

SlowpokeWellB1F_GruntF1BeatenText:
	.string "You rotten brat!$"

SlowpokeWellB1F_GruntF1AfterBattleText:
	.string "SLOWPOKETAILS grow back fast!\p"
	.string "What's wrong with selling them?$"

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
