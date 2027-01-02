@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphKabutoItemRoom, translated by tools/ditto/import_crystal_events.py.

RuinsOfAlphKabutoItemRoom_MapScripts::
	.byte 0

RuinsOfAlphKabutoItemRoom_Berry::
	finditem ITEM_LUM_BERRY, 2
	end

RuinsOfAlphKabutoItemRoom_Psncureberry::
	finditem ITEM_LEPPA_BERRY, 3
	end

RuinsOfAlphKabutoItemRoom_HealPowder::
	finditem ITEM_REVIVAL_HERB, 2
	end

RuinsOfAlphKabutoItemRoom_Energypowder::
	finditem ITEM_ENERGY_ROOT, 2
	end

RuinsOfAlphKabutoItemRoom_AncientReplica::
	msgbox RuinsOfAlphKabutoItemRoom_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphKabutoItemRoom_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"
@ END ditto:import_crystal_events
