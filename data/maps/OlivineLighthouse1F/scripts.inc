@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse1F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse1F_MapScripts::
	.byte 0

OlivineLighthouse1F_SailorScript::
	msgbox OlivineLighthouse1F_SailorText, MSGBOX_NPC
	end

OlivineLighthouse1F_PokefanFScript::
	msgbox OlivineLighthouse1F_PokefanFText, MSGBOX_NPC
	end

OlivineLighthouse1F_SailorText:
	.string "People train at this LIGHTHOUSE.\p"
	.string "It's not easy to climb because of all\n"
	.string "the trainers.$"

OlivineLighthouse1F_PokefanFText:
	.string "In the past, POKé MON used to light\p"
	.string "the sea around OLIVINE at night.\p"
	.string "The LIGHTHOUSE was made in honor of\n"
	.string "those POKéMON.$"
@ END ditto:import_crystal_events
