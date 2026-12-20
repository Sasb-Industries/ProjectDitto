@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUndergroundWarehouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodUndergroundWarehouseResetSwitchesCallback

GoldenrodUndergroundWarehouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM24)
GoldenrodUndergroundWarehouse_TrainerGruntM24::
	msgbox GoldenrodUndergroundWarehouse_GruntM24SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM14)
GoldenrodUndergroundWarehouse_TrainerGruntM14::
	msgbox GoldenrodUndergroundWarehouse_GruntM14SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM15)
GoldenrodUndergroundWarehouse_TrainerGruntM15::
	msgbox GoldenrodUndergroundWarehouse_GruntM15SeenText_Placeholder, MSGBOX_NPC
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

GoldenrodUndergroundWarehouse_GruntM24SeenText_Placeholder:
	.string "How did you get this far?$"

GoldenrodUndergroundWarehouse_GruntM14SeenText_Placeholder:
	.string "You're not going any farther!$"

GoldenrodUndergroundWarehouse_GruntM15SeenText_Placeholder:
	.string "Hyuck-hyuck-hyuck! I remember you!$"

GoldenrodUndergroundWarehouse_DirectorIntroText_Placeholder:
	.string "DIRECTOR: Who? What? You came to\n"
	.string "rescue me?$"
@ END ditto:import_crystal_events
