@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SproutTower2F, translated by tools/ditto/import_crystal_events.py.

SproutTower2F_MapScripts::
	.byte 0

SproutTower2F_TrainerSageNico::
	trainerbattle_single TRAINER_JOHTO_SAGE_NICO, SproutTower2F_SageNicoSeenText, SproutTower2F_SageNicoBeatenText
	msgbox SproutTower2F_SageNicoAfterBattleText, MSGBOX_AUTOCLOSE
	end

SproutTower2F_TrainerSageEdmond::
	trainerbattle_single TRAINER_JOHTO_SAGE_EDMOND, SproutTower2F_SageEdmondSeenText, SproutTower2F_SageEdmondBeatenText
	msgbox SproutTower2F_SageEdmondAfterBattleText, MSGBOX_AUTOCLOSE
	end

SproutTower2F_XAccuracy::
	finditem ITEM_X_ACCURACY
	end

SproutTower2F_Statue::
	msgbox SproutTower2F_StatueText, MSGBOX_SIGN
	end

SproutTower2F_SageNicoSeenText:
	.string "However hard we battle, the TOWER will\n"
	.string "stand strong.$"

SproutTower2F_SageNicoBeatenText:
	.string "I fought hard but I'm too weak.$"

SproutTower2F_SageNicoAfterBattleText:
	.string "The flexible pillar protects the TOWER,\n"
	.string "even from earthquakes.$"

SproutTower2F_SageEdmondSeenText:
	.string "…Sway like leaves in the wind…$"

SproutTower2F_SageEdmondBeatenText:
	.string "Oh, I'm weak!$"

SproutTower2F_SageEdmondAfterBattleText:
	.string "I tried to copy BELLSPROUT's gentle\n"
	.string "movements for battle…\p"
	.string "But I didn't train well enough.$"

SproutTower2F_StatueText:
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"
@ END ditto:import_crystal_events
