@ Project Ditto: NEW LINE for Sasha's review
OlivineLighthouse5F_BirdKeeperDenisAfterBattleText:
	.string "My POKéMON learned to FLY a long\n"
	.string "time ago.\p"
	.string "Well, since I'm a loser, I'll FLY across\n"
	.string "the sea…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse5F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse5F_MapScripts::
	.byte 0

OlivineLighthouse5F_TrainerSailorErnest::
	trainerbattle_single TRAINER_JOHTO_SAILOR_ERNEST, OlivineLighthouse5F_SailorErnestSeenText, OlivineLighthouse5F_SailorErnestBeatenText
	msgbox OlivineLighthouse5F_SailorErnestAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse5F_TrainerBirdKeeperDenis::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_DENIS, OlivineLighthouse5F_BirdKeeperDenisSeenText, OlivineLighthouse5F_BirdKeeperDenisBeatenText
	msgbox OlivineLighthouse5F_BirdKeeperDenisAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse5F_RareCandy::
	finditem ITEM_RARE_CANDY
	end

OlivineLighthouse5F_SuperRepel::
	finditem ITEM_ULTRA_REPEL, 3
	end

OlivineLighthouse5F_SailorErnestSeenText:
	.string "I wanted to battle JASMINE, but she's\n"
	.string "not up to it now. So, how about you?$"

OlivineLighthouse5F_SailorErnestBeatenText:
	.string "Whoa, whoa. You're overwhelming!$"

OlivineLighthouse5F_SailorErnestAfterBattleText:
	.string "A GYM LEADER isn't just about being\n"
	.string "strong. A LEADER also needs to be\l"
	.string "compassionate.$"

OlivineLighthouse5F_BirdKeeperDenisSeenText:
	.string "We're pretty high up here. My bird\n"
	.string "POKéMON are in prime form.$"

OlivineLighthouse5F_BirdKeeperDenisBeatenText:
	.string "Oops…They crashed…$"
@ END ditto:import_crystal_events
