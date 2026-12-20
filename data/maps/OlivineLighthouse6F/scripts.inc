@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse6F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse6F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special RestartMapMusic; Crystal OlivineLighthouseJasmine)
OlivineLighthouse6F_OlivineLighthouseJasmine::
	msgbox OlivineLighthouse6F_JasmineCianwoodPharmacyText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special PlaySlowCry; Crystal OlivineLighthouseAmphy)
OlivineLighthouse6F_OlivineLighthouseAmphy::
	msgbox OlivineLighthouse6F_AmphyPalPalooText_Placeholder, MSGBOX_NPC
	end

OlivineLighthouse6F_SuperPotion::
	finditem ITEM_SUPER_POTION
	end

OlivineLighthouse6F_JasmineCianwoodPharmacyText_Placeholder:
	.string "JASMINE: … This POKéMON always kept\n"
	.string "the sea lit at night.$"

OlivineLighthouse6F_AmphyPalPalooText_Placeholder:
	.string "AMPHY: … …Pa… paloo…$"
@ END ditto:import_crystal_events
