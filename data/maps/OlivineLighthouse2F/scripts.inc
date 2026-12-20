@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse2F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse2F_MapScripts::
	.byte 0

OlivineLighthouse2F_TrainerSailorHuey::
	trainerbattle_single TRAINER_JOHTO_SAILOR_HUEY1, OlivineLighthouse2F_SailorHueySeenText, OlivineLighthouse2F_SailorHueyBeatenText
	msgbox OlivineLighthouse2F_SailorHueyGiveProteinText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse2F_TrainerGentlemanAlfred::
	trainerbattle_single TRAINER_JOHTO_GENTLEMAN_ALFRED, OlivineLighthouse2F_GentlemanAlfredSeenText, OlivineLighthouse2F_GentlemanAlfredBeatenText
	msgbox OlivineLighthouse2F_GentlemanAlfredAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse2F_SailorHueySeenText:
	.string "Men of the sea are always spoiling for a\n"
	.string "good fight!$"

OlivineLighthouse2F_SailorHueyBeatenText:
	.string "Urf! I lose!$"

OlivineLighthouse2F_SailorHueyGiveProteinText:
	.string "Man! You're as tough as ever!\p"
	.string "Anyway, here's that medicine from\n"
	.string "before.$"

OlivineLighthouse2F_GentlemanAlfredSeenText:
	.string "Hm? This is no place for playing.$"

OlivineLighthouse2F_GentlemanAlfredBeatenText:
	.string "Ah! I can see that you're serious.$"

OlivineLighthouse2F_GentlemanAlfredAfterBattleText:
	.string "Up top is a POKé MON that keeps the\n"
	.string "LIGHTHOUSE lit.\p"
	.string "But I hear that it's sick now and can't\n"
	.string "be cured by ordinary medicine.$"
@ END ditto:import_crystal_events
