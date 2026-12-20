@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MountMortar2FInside, translated by tools/ditto/import_crystal_events.py.

MountMortar2FInside_MapScripts::
	.byte 0

MountMortar2FInside_MaxPotion::
	finditem ITEM_MAX_POTION
	end

MountMortar2FInside_RareCandy::
	finditem ITEM_RARE_CANDY
	end

MountMortar2FInside_DragonScale::
	finditem ITEM_DRAGON_SCALE
	end

MountMortar2FInside_Elixer::
	finditem ITEM_ELIXIR
	end

MountMortar2FInside_EscapeRope::
	finditem ITEM_ESCAPE_ROPE
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSupernerdHugh)
MountMortar2FInside_TrainerSupernerdHugh::
	msgbox MountMortar2FInside_SupernerdHughSeenText_Placeholder, MSGBOX_NPC
	end

MountMortar2FInside_SupernerdHughSeenText_Placeholder:
	.string "Yo! MARKUS!$"
@ END ditto:import_crystal_events
