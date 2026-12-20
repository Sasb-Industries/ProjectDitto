@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MountMortar1FInside, translated by tools/ditto/import_crystal_events.py.

MountMortar1FInside_MapScripts::
	.byte 0

MountMortar1FInside_EscapeRope::
	finditem ITEM_ESCAPE_ROPE
	end

MountMortar1FInside_MaxRevive::
	finditem ITEM_MAX_REVIVE
	end

MountMortar1FInside_HyperPotion::
	finditem ITEM_HYPER_POTION
	end

MountMortar1FInside_MaxPotion::
	finditem ITEM_MAX_POTION
	end

MountMortar1FInside_Nugget::
	finditem ITEM_NUGGET
	end

MountMortar1FInside_TrainerPokemaniacMiller::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_MILLER, MountMortar1FInside_PokemaniacMillerSeenText, MountMortar1FInside_PokemaniacMillerBeatenText
	msgbox MountMortar1FInside_PokemaniacMillerAfterBattleText, MSGBOX_AUTOCLOSE
	end

MountMortar1FInside_TrainerSupernerdMarkus::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_MARKUS, MountMortar1FInside_SupernerdMarkusSeenText, MountMortar1FInside_SupernerdMarkusBeatenText
	msgbox MountMortar1FInside_SupernerdMarkusAfterBattleText, MSGBOX_AUTOCLOSE
	end

MountMortar1FInside_Iron::
	finditem ITEM_IRON
	end

MountMortar1FInside_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

MountMortar1FInside_PokemaniacMillerSeenText:
	.string "I'm not losing this time!$"

MountMortar1FInside_PokemaniacMillerBeatenText:
	.string "I lost to some kid…?$"

MountMortar1FInside_PokemaniacMillerAfterBattleText:
	.string "A while back, this karate dude wanted\n"
	.string "to battle. He was ridiculously good.\p"
	.string "He just thrashed us silly.\p"
	.string "He went in deeper saying it was for his\n"
	.string "training. I wonder how he is?$"

MountMortar1FInside_SupernerdMarkusSeenText:
	.string "Hey! HUGH!$"

MountMortar1FInside_SupernerdMarkusBeatenText:
	.string "I mistook you for someone else…$"

MountMortar1FInside_SupernerdMarkusAfterBattleText:
	.string "I came to explore MT.MORTAR, but I got\n"
	.string "separated from my partner…\p"
	.string "Did you run into a trainer who uses a\n"
	.string "SEADRA that knows WATERFALL?$"
@ END ditto:import_crystal_events
