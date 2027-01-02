@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphAerodactylItemRoom, translated by tools/ditto/import_crystal_events.py.

RuinsOfAlphAerodactylItemRoom_MapScripts::
	.byte 0

RuinsOfAlphAerodactylItemRoom_GoldBerry::
	finditem ITEM_SITRUS_BERRY
	end

RuinsOfAlphAerodactylItemRoom_MoonStone::
	finditem ITEM_MOON_STONE
	end

RuinsOfAlphAerodactylItemRoom_HealPowder::
	finditem ITEM_REVIVAL_HERB
	end

RuinsOfAlphAerodactylItemRoom_EnergyRoot::
	finditem ITEM_ENERGY_ROOT
	end

RuinsOfAlphAerodactylItemRoom_AncientReplica::
	msgbox RuinsOfAlphAerodactylItemRoom_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphAerodactylItemRoom_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"
@ END ditto:import_crystal_events
