@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse4F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse4F_MapScripts::
	.byte 0

OlivineLighthouse4F_TrainerSailorKent::
	trainerbattle_single TRAINER_JOHTO_SAILOR_KENT, OlivineLighthouse4F_SailorKentSeenText, OlivineLighthouse4F_SailorKentBeatenText
	msgbox OlivineLighthouse4F_SailorKentAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse4F_TrainerLassConnie::
	trainerbattle_single TRAINER_JOHTO_LASS_CONNIE1, OlivineLighthouse4F_LassConnie1SeenText, OlivineLighthouse4F_LassConnie1BeatenText
	msgbox OlivineLighthouse4F_LassConnie1AfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse4F_SailorKentSeenText:
	.string "JASMINE must be worried sick about the\n"
	.string "POKéMON here.\p"
	.string "She won't even smile these days.$"

OlivineLighthouse4F_SailorKentBeatenText:
	.string "I can't manage a smile either…$"

OlivineLighthouse4F_SailorKentAfterBattleText:
	.string "Speaking of sick, I've heard there's a\n"
	.string "good PHARMACY in CIANWOOD.$"

OlivineLighthouse4F_LassConnie1SeenText:
	.string "JASMINE is this city's GYM LEADER.\p"
	.string "I mean to bring her back with me.\p"
	.string "Nobody had better get in my way!$"

OlivineLighthouse4F_LassConnie1BeatenText:
	.string "Aaack! My POKéMON!$"

OlivineLighthouse4F_LassConnie1AfterBattleText:
	.string "Right. Anybody would be worried if his\n"
	.string "or her own POKéMON were hurt.\p"
	.string "I'll pray for the POKéMON here, so\n"
	.string "JASMINE can come back to the GYM.$"
@ END ditto:import_crystal_events
