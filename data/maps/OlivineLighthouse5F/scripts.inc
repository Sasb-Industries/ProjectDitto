@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse5F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse5F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSailorErnest)
OlivineLighthouse5F_TrainerSailorErnest::
	msgbox OlivineLighthouse5F_SailorErnestSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBirdKeeperDenis)
OlivineLighthouse5F_TrainerBirdKeeperDenis::
	msgbox OlivineLighthouse5F_BirdKeeperDenisSeenText_Placeholder, MSGBOX_NPC
	end

OlivineLighthouse5F_RareCandy::
	finditem ITEM_RARE_CANDY
	end

OlivineLighthouse5F_SuperRepel::
	finditem ITEM_SUPER_REPEL
	end

OlivineLighthouse5F_SailorErnestSeenText_Placeholder:
	.string "I wanted to battle JASMINE, but she's\n"
	.string "not up to it now. So, how about you?$"

OlivineLighthouse5F_BirdKeeperDenisSeenText_Placeholder:
	.string "We're pretty high up here. My bird\n"
	.string "POKéMON are in prime form.$"
@ END ditto:import_crystal_events
