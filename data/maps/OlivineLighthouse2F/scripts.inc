@ hand-scripted for its after-battle line: Crystal's only talk after the battle offers a phone number
OlivineLighthouse2F_TrainerSailorHuey::
	trainerbattle_single TRAINER_JOHTO_SAILOR_HUEY1, OlivineLighthouse2F_Text_HueySeen, OlivineLighthouse2F_Text_HueyBeaten
	msgbox OlivineLighthouse2F_Text_HueyAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse2F_Text_HueySeen:
	.string "Men of the sea are always spoiling\n"
	.string "for a good fight!$"

OlivineLighthouse2F_Text_HueyBeaten:
	.string "Urf!\n"
	.string "I lose!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal's unused line)
OlivineLighthouse2F_Text_HueyAfter:
	.string "What power! How would you like to\n"
	.string "sail the seas with me?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse2F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse2F_MapScripts::
	.byte 0

OlivineLighthouse2F_TrainerGentlemanAlfred::
	trainerbattle_single TRAINER_JOHTO_GENTLEMAN_ALFRED, OlivineLighthouse2F_GentlemanAlfredSeenText, OlivineLighthouse2F_GentlemanAlfredBeatenText
	msgbox OlivineLighthouse2F_GentlemanAlfredAfterBattleText, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse2F_GentlemanAlfredSeenText:
	.string "Hm? This is no place for playing.$"

OlivineLighthouse2F_GentlemanAlfredBeatenText:
	.string "Ah! I can see that you're serious.$"

OlivineLighthouse2F_GentlemanAlfredAfterBattleText:
	.string "Up top is a POKéMON that keeps the\n"
	.string "LIGHTHOUSE lit.\p"
	.string "But I hear that it's sick now and can't\n"
	.string "be cured by ordinary medicine.$"
@ END ditto:import_crystal_events
