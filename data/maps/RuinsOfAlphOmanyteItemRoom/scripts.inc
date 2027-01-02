@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphOmanyteItemRoom, translated by tools/ditto/import_crystal_events.py.

RuinsOfAlphOmanyteItemRoom_MapScripts::
	.byte 0

RuinsOfAlphOmanyteItemRoom_Mysteryberry::
	finditem ITEM_LEPPA_BERRY
	end

RuinsOfAlphOmanyteItemRoom_MysticWater::
	finditem ITEM_MYSTIC_WATER
	end

RuinsOfAlphOmanyteItemRoom_Stardust::
	finditem ITEM_BIG_PEARL
	end

RuinsOfAlphOmanyteItemRoom_StarPiece::
	finditem ITEM_STAR_PIECE
	end

RuinsOfAlphOmanyteItemRoom_AncientReplica::
	msgbox RuinsOfAlphOmanyteItemRoom_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphOmanyteItemRoom_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"
@ END ditto:import_crystal_events
