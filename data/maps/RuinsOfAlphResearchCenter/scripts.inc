@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphResearchCenter, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphResearchCenterNoopScene, SCENE_RUINSOFALPHRESEARCHCENTER_NOOP
@ Crystal scene script not ported (story state): RuinsOfAlphResearchCenterGetUnownDexScene, SCENE_RUINSOFALPHRESEARCHCENTER_GET_UNOWN_DEX
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, RuinsOfAlphResearchCenterScientistCallback

RuinsOfAlphResearchCenter_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal RuinsOfAlphResearchCenterScientist1Script)
RuinsOfAlphResearchCenter_Scientist1Script::
	msgbox RuinsOfAlphResearchCenter_Scientist1Text_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal RuinsOfAlphResearchCenterScientist2Script)
RuinsOfAlphResearchCenter_Scientist2Script::
	msgbox RuinsOfAlphResearchCenter_Scientist2Text_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal RuinsOfAlphResearchCenterScientist3Script)
RuinsOfAlphResearchCenter_Scientist3Script::
	msgbox RuinsOfAlphResearchCenter_Scientist3Text_Placeholder, MSGBOX_NPC
	end

RuinsOfAlphResearchCenter_Bookshelf::
	msgbox RuinsOfAlphResearchCenter_AcademicBooksText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal RuinsOfAlphResearchCenterComputer)
RuinsOfAlphResearchCenter_Computer::
	msgbox RuinsOfAlphResearchCenter_ComputerText_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special UnownPrinter; Crystal RuinsOfAlphResearchCenterPrinter)
RuinsOfAlphResearchCenter_Printer::
	msgbox RuinsOfAlphResearchCenter_PrinterText_DoesntWork_Placeholder, MSGBOX_SIGN
	end

RuinsOfAlphResearchCenter_Scientist1Text_Placeholder:
	.string "The RUINS are about 1500 years old.$"

RuinsOfAlphResearchCenter_Scientist2Text_Placeholder:
	.string "There are odd patterns drawn on the\n"
	.string "walls of the RUINS.$"

RuinsOfAlphResearchCenter_Scientist3Text_Placeholder:
	.string "The UNOWN you catch will all be\n"
	.string "recorded.$"

RuinsOfAlphResearchCenter_AcademicBooksText:
	.string "There are many academic books.\p"
	.string "Ancient Ruins… Mysteries of the\n"
	.string "Ancients…$"

RuinsOfAlphResearchCenter_ComputerText_Placeholder:
	.string "RUINS OF ALPH Exploration Year 10$"

RuinsOfAlphResearchCenter_PrinterText_DoesntWork_Placeholder:
	.string "This doesn't seem to work yet.$"
@ END ditto:import_crystal_events
