@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse3F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse3F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSailorTerrell)
OlivineLighthouse3F_TrainerSailorTerrell::
	msgbox OlivineLighthouse3F_SailorTerrellSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGentlemanPreston)
OlivineLighthouse3F_TrainerGentlemanPreston::
	msgbox OlivineLighthouse3F_GentlemanPrestonSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBirdKeeperTheo)
OlivineLighthouse3F_TrainerBirdKeeperTheo::
	msgbox OlivineLighthouse3F_BirdKeeperTheoSeenText_Placeholder, MSGBOX_NPC
	end

OlivineLighthouse3F_Ether::
	finditem ITEM_ETHER
	end

OlivineLighthouse3F_SailorTerrellSeenText_Placeholder:
	.string "Sailors are both kind and strong. How\n"
	.string "about you?$"

OlivineLighthouse3F_GentlemanPrestonSeenText_Placeholder:
	.string "I travel the world to train my POKé MON.\n"
	.string "I wish to battle with you.$"

OlivineLighthouse3F_BirdKeeperTheoSeenText_Placeholder:
	.string "Why are you here? Are you just going to\n"
	.string "gawk? I suggest that you leave!$"
@ END ditto:import_crystal_events
