MountMortar1FInside_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MountMortar1FInside, translated by tools/ditto/import_crystal_events.py.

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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacMiller)
MountMortar1FInside_TrainerPokemaniacMiller::
	msgbox MountMortar1FInside_PokemaniacMillerSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSupernerdMarkus)
MountMortar1FInside_TrainerSupernerdMarkus::
	msgbox MountMortar1FInside_SupernerdMarkusSeenText_Placeholder, MSGBOX_NPC
	end

MountMortar1FInside_Iron::
	finditem ITEM_IRON
	end

MountMortar1FInside_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

MountMortar1FInside_PokemaniacMillerSeenText_Placeholder:
	.string "I'm not losing this time!$"

MountMortar1FInside_SupernerdMarkusSeenText_Placeholder:
	.string "Hey! HUGH!$"
@ END ditto:import_crystal_events
