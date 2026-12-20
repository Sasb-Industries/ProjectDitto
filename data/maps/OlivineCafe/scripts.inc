@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineCafe, translated by tools/ditto/import_crystal_events.py.

OlivineCafe_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal OlivineCafeStrengthSailorScript)
OlivineCafe_StrengthSailorScript::
	msgbox OlivineCafe_StrengthSailorText_Placeholder, MSGBOX_NPC
	end

OlivineCafe_FishingGuruScript::
	msgbox OlivineCafe_FishingGuruText, MSGBOX_NPC
	end

OlivineCafe_SailorScript::
	msgbox OlivineCafe_SailorText, MSGBOX_NPC
	end

OlivineCafe_StrengthSailorText_Placeholder:
	.string "Hah! Your POKéMON sure look like\n"
	.string "lightweights!$"

OlivineCafe_FishingGuruText:
	.string "OLIVINE CAFE's menu is chock full\p"
	.string "of hearty fare for beefy SAILORS!$"

OlivineCafe_SailorText:
	.string "Whenever I roll into this town, I\p"
	.string "always visit the OLIVINE CAFE.\p"
	.string "Everything on the menu makes me feel\p"
	.string "stronger. I can't stop eating!$"
@ END ditto:import_crystal_events
