@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUndergroundWarehouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodUndergroundWarehouseResetSwitchesCallback

GoldenrodUndergroundWarehouse_MapScripts::
	.byte 0

GoldenrodUndergroundWarehouse_TrainerGruntM24::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_24, GoldenrodUndergroundWarehouse_GruntM24SeenText, GoldenrodUndergroundWarehouse_GruntM24BeatenText
	msgbox GoldenrodUndergroundWarehouse_GruntM24AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundWarehouse_TrainerGruntM14::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_14, GoldenrodUndergroundWarehouse_GruntM14SeenText, GoldenrodUndergroundWarehouse_GruntM14BeatenText
	msgbox GoldenrodUndergroundWarehouse_GruntM14AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundWarehouse_TrainerGruntM15::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_15, GoldenrodUndergroundWarehouse_GruntM15SeenText, GoldenrodUndergroundWarehouse_GruntM15BeatenText
	msgbox GoldenrodUndergroundWarehouse_GruntM15AfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal GoldenrodUndergroundWarehouseDirectorScript)
GoldenrodUndergroundWarehouse_DirectorScript::
	msgbox GoldenrodUndergroundWarehouse_DirectorIntroText_Placeholder, MSGBOX_NPC
	end

GoldenrodUndergroundWarehouse_MaxEther::
	finditem ITEM_MAX_ETHER
	end

GoldenrodUndergroundWarehouse_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

GoldenrodUndergroundWarehouse_GruntM24SeenText:
	.string "How did you get this far?\p"
	.string "I guess it can't be helped. I'll dispose\n"
	.string "of you.$"

GoldenrodUndergroundWarehouse_GruntM24BeatenText:
	.string "I got disposed of…$"

GoldenrodUndergroundWarehouse_GruntM24AfterBattleText:
	.string "TEAM ROCKET will keep going, waiting for\n"
	.string "the return of GIOVANNI.\p"
	.string "We'll do whatever it takes.$"

GoldenrodUndergroundWarehouse_GruntM14SeenText:
	.string "You're not going any farther!\p"
	.string "I don't show mercy to my enemies, not\n"
	.string "even brats!$"

GoldenrodUndergroundWarehouse_GruntM14BeatenText:
	.string "Blast it!$"

GoldenrodUndergroundWarehouse_GruntM14AfterBattleText:
	.string "I lost…\p"
	.string "Please forgive me, GIOVANNI!$"

GoldenrodUndergroundWarehouse_GruntM15SeenText:
	.string "Hyuck-hyuck-hyuck! I remember you!\p"
	.string "You got me good at our hideout!$"

GoldenrodUndergroundWarehouse_GruntM15BeatenText:
	.string "Hyuck-hyuck-hyuck! So, that's how?$"

GoldenrodUndergroundWarehouse_GruntM15AfterBattleText:
	.string "Hyuck-hyuck-hyuck! That was a blast!\n"
	.string "I'll remember you!$"

GoldenrodUndergroundWarehouse_DirectorIntroText_Placeholder:
	.string "DIRECTOR: Who? What? You came to\n"
	.string "rescue me?$"
@ END ditto:import_crystal_events
