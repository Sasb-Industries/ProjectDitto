@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStoreB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenRodDeptStoreB1FClearBoxesCallback
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenRodDeptStoreUnblockCallback

GoldenrodDeptStoreB1F_MapScripts::
	.byte 0

GoldenrodDeptStoreB1F_Ether::
	finditem ITEM_ETHER
	end

GoldenrodDeptStoreB1F_AmuletCoin::
	finditem ITEM_AMULET_COIN
	end

GoldenrodDeptStoreB1F_BurnHeal::
	finditem ITEM_BURN_HEAL
	end

GoldenrodDeptStoreB1F_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

GoldenrodDeptStoreB1F_BlackBelt1Script::
	msgbox GoldenrodDeptStoreB1F_BlackBelt1Text, MSGBOX_NPC
	end

GoldenrodDeptStoreB1F_BlackBelt2Script::
	msgbox GoldenrodDeptStoreB1F_BlackBelt2Text, MSGBOX_NPC
	end

GoldenrodDeptStoreB1F_BlackBelt3Script::
	msgbox GoldenrodDeptStoreB1F_BlackBelt3Text, MSGBOX_NPC
	end

GoldenrodDeptStoreB1F_MachopScript::
	lock
	playmoncry SPECIES_MACHOKE, CRY_MODE_NORMAL
	msgbox GoldenrodDeptStoreB1F_MachokeText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GoldenrodDeptStoreB1F_BlackBelt1Text:
	.string "Hey, kid! You're holding us up!\p"
	.string "Our policy is to work behind the\p"
	.string "scenes where no one can see us!$"

GoldenrodDeptStoreB1F_BlackBelt2Text:
	.string "I lose my passion for work if some-one's\n"
	.string "watching.\p"
	.string "Come on, kid, scoot!$"

GoldenrodDeptStoreB1F_BlackBelt3Text:
	.string "Oohah! Oohah!\p"
	.string "The stuff on the ground's junk.\p"
	.string "Take it if you want it!$"

GoldenrodDeptStoreB1F_MachokeText:
	.string "MACHOKE: Maaacho!$"
@ END ditto:import_crystal_events
