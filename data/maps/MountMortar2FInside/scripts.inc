MountMortar2FInside_TrainerSupernerdHugh::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_HUGH, MountMortar2FInside_SupernerdHughSeenText, MountMortar2FInside_SupernerdHughBeatenText
	msgbox MountMortar2FInside_SupernerdHughAfterBattleText, MSGBOX_AUTOCLOSE
	end

MountMortar2FInside_SupernerdHughSeenText:
	.string "Yo! MARKUS!$"

MountMortar2FInside_SupernerdHughBeatenText:
	.string "Sorry, my mistake.$"

@ Project Ditto: NEW LINE for Sasha's review (his pal's team has SLOWBRO)
MountMortar2FInside_SupernerdHughAfterBattleText:
	.string "I'm investigating MT.MORTAR, but my\n"
	.string "pal's gone AWOL.\p"
	.string "Have you seen a trainer who has a\n"
	.string "SLOWBRO that can use STRENGTH?$"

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
@ END ditto:import_crystal_events
