@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphHoOhItemRoom, translated by tools/ditto/import_crystal_events.py.

RuinsOfAlphHoOhItemRoom_MapScripts::
	.byte 0

RuinsOfAlphHoOhItemRoom_GoldBerry::
	finditem ITEM_SITRUS_BERRY
	end

RuinsOfAlphHoOhItemRoom_Mysteryberry::
	finditem ITEM_LEPPA_BERRY
	end

RuinsOfAlphHoOhItemRoom_RevivalHerb::
	finditem ITEM_REVIVAL_HERB
	end

RuinsOfAlphHoOhItemRoom_Charcoal::
	finditem ITEM_CHARCOAL
	end

RuinsOfAlphHoOhItemRoom_AncientReplica::
	msgbox RuinsOfAlphHoOhItemRoom_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphHoOhItemRoom_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"
@ END ditto:import_crystal_events
