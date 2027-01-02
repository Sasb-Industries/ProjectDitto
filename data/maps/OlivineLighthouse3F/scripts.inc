@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse3F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse3F_MapScripts::
	.byte 0

OlivineLighthouse3F_TrainerSailorTerrell::
	trainerbattle_single TRAINER_JOHTO_SAILOR_TERRELL, OlivineLighthouse3F_SailorTerrellSeenText, OlivineLighthouse3F_SailorTerrellBeatenText
	msgbox OlivineLighthouse3F_SailorTerrellAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse3F_TrainerGentlemanPreston::
	trainerbattle_single TRAINER_JOHTO_GENTLEMAN_PRESTON, OlivineLighthouse3F_GentlemanPrestonSeenText, OlivineLighthouse3F_GentlemanPrestonBeatenText
	msgbox OlivineLighthouse3F_GentlemanPrestonAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse3F_TrainerBirdKeeperTheo::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_THEO, OlivineLighthouse3F_BirdKeeperTheoSeenText, OlivineLighthouse3F_BirdKeeperTheoBeatenText
	msgbox OlivineLighthouse3F_BirdKeeperTheoAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse3F_Ether::
	finditem ITEM_MAX_ETHER
	end

OlivineLighthouse3F_SailorTerrellSeenText:
	.string "Sailors are both kind and strong. How\n"
	.string "about you?$"

OlivineLighthouse3F_SailorTerrellBeatenText:
	.string "You are both kind and strong…$"

OlivineLighthouse3F_SailorTerrellAfterBattleText:
	.string "Every time I come back to OLIVINE, I\n"
	.string "visit the GYM.\p"
	.string "The GYM LEADER's POKéMON type has\n"
	.string "changed without me noticing.$"

OlivineLighthouse3F_GentlemanPrestonSeenText:
	.string "I travel the world to train my POKé MON.\n"
	.string "I wish to battle with you.$"

OlivineLighthouse3F_GentlemanPrestonBeatenText:
	.string "…sigh… I must train some more…$"

OlivineLighthouse3F_GentlemanPrestonAfterBattleText:
	.string "JASMINE used to use rock POKéMON like\n"
	.string "ONIX.$"

OlivineLighthouse3F_BirdKeeperTheoSeenText:
	.string "Why are you here? Are you just going to\n"
	.string "gawk? I suggest that you leave!$"

OlivineLighthouse3F_BirdKeeperTheoBeatenText:
	.string "You really are concerned…$"

OlivineLighthouse3F_BirdKeeperTheoAfterBattleText:
	.string "How the heck do you go up?\p"
	.string "I want to visit the sick POKéMON, but I\n"
	.string "can't get up there…$"
@ END ditto:import_crystal_events
