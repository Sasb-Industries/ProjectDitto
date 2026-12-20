@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SproutTower2F, translated by tools/ditto/import_crystal_events.py.

SproutTower2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageNico)
SproutTower2F_TrainerSageNico::
	msgbox SproutTower2F_SageNicoSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageEdmond)
SproutTower2F_TrainerSageEdmond::
	msgbox SproutTower2F_SageEdmondSeenText_Placeholder, MSGBOX_NPC
	end

SproutTower2F_XAccuracy::
	finditem ITEM_X_ACCURACY
	end

SproutTower2F_Statue::
	msgbox SproutTower2F_StatueText, MSGBOX_SIGN
	end

SproutTower2F_SageNicoSeenText_Placeholder:
	.string "However hard we battle, the TOWER will\n"
	.string "stand strong.$"

SproutTower2F_SageEdmondSeenText_Placeholder:
	.string "…Sway like leaves in the wind…$"

SproutTower2F_StatueText:
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"
@ END ditto:import_crystal_events
