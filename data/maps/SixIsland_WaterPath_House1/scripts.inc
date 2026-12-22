@ Project Ditto (leftovers): FireRed's HERACROSS measurer. The record is kept in an unused Emerald var
@ through the size-record code Hoenn's LOTAD and SEEDOT use (src/pokemon_size_record.c).
SixIsland_WaterPath_House1_EventScript_Beauty::
	lock
	faceplayer
	setvar VAR_0x8004, 0
SixIsland_WaterPath_House1_EventScript_FindHeracross::
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_HERACROSS, SixIsland_WaterPath_House1_EventScript_Measure
	addvar VAR_0x8004, 1
	goto_if_lt VAR_0x8004, PARTY_SIZE, SixIsland_WaterPath_House1_EventScript_FindHeracross
	msgbox SixIsland_WaterPath_House1_HeraText_LoveItNeedItHeracross, MSGBOX_DEFAULT
	release
	end

SixIsland_WaterPath_House1_EventScript_Measure::
	special GetHeracrossSizeRecordInfo
	msgbox SixIsland_WaterPath_House1_HeraText_MayIMeasureHeracross, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	copyvar VAR_RESULT, VAR_0x8004
	goto_if_eq VAR_RESULT, PARTY_NOTHING_CHOSEN, SixIsland_WaterPath_House1_EventScript_DontShowMon
	special CompareHeracrossSize
	goto_if_eq VAR_RESULT, COMPARE_SIZE_INCORRECT_SPECIES, SixIsland_WaterPath_House1_EventScript_ShownOther
	goto_if_eq VAR_RESULT, COMPARE_SIZE_LARGER, SixIsland_WaterPath_House1_EventScript_ShownBig
	@ Smaller or tied: the first one she measures still earns the NEST BALL, as in FireRed.
	goto_if_unset FLAG_JOHTO_LEFTOVER_GOT_HERACROSS_BALL, SixIsland_WaterPath_House1_EventScript_ShownBig
	msgbox SixIsland_WaterPath_House1_HeraText_ItsXInchesYInchesWasBiggest, MSGBOX_DEFAULT
	release
	end

SixIsland_WaterPath_House1_EventScript_DontShowMon::
	release
	end

SixIsland_WaterPath_House1_EventScript_ShownOther::
	msgbox SixIsland_WaterPath_House1_HeraText_ThisWontDo, MSGBOX_DEFAULT
	release
	end

SixIsland_WaterPath_House1_EventScript_ShownBig::
	msgbox SixIsland_WaterPath_House1_HeraText_ItsXInchesDeserveReward, MSGBOX_DEFAULT
	checkitemspace ITEM_NEST_BALL
	goto_if_eq VAR_RESULT, FALSE, SixIsland_WaterPath_House1_EventScript_NoRoom
	giveitem ITEM_NEST_BALL
	setflag FLAG_JOHTO_LEFTOVER_GOT_HERACROSS_BALL
	msgbox SixIsland_WaterPath_House1_HeraText_WantToSeeBiggerOne, MSGBOX_DEFAULT
	release
	end

SixIsland_WaterPath_House1_EventScript_NoRoom::
	msgbox SixIsland_WaterPath_House1_HeraText_YourBagIsFull, MSGBOX_DEFAULT
	release
	end

SixIsland_WaterPath_House1_EventScript_SizeRecord::
	lockall
	goto_if_unset FLAG_JOHTO_LEFTOVER_GOT_HERACROSS_BALL, SixIsland_WaterPath_House1_EventScript_BlankChart
	special GetHeracrossSizeRecordInfo
	msgbox SixIsland_WaterPath_House1_HeraText_BiggestHeracrossIsXInches, MSGBOX_DEFAULT
	releaseall
	end

SixIsland_WaterPath_House1_EventScript_BlankChart::
	msgbox SixIsland_WaterPath_House1_HeraText_BlankChartOfSomeSort, MSGBOX_DEFAULT
	releaseall
	end

SixIsland_WaterPath_House1_HeraText_LoveItNeedItHeracross:
    .string "Hera, hera, HERACROSS!\n"
    .string "Big and shiny, it's the bug boss!\l"
    .string "Love it, need it, HERACROSS!$"

SixIsland_WaterPath_House1_HeraText_MayIMeasureHeracross:
    .string "Eeeeek!\n"
    .string "That's a HERACROSS!\p"
    .string "Please, please, may I measure how\n"
    .string "big it is?$"

SixIsland_WaterPath_House1_HeraText_ItsXInchesDeserveReward:
    .string "Eeeek, it's {STR_VAR_2} inches!\n"
    .string "I've never seen anything like this!\l"
    .string "You deserve a reward!$"

SixIsland_WaterPath_House1_HeraText_WantToSeeBiggerOne:
    .string "I want to see a much, much bigger\n"
    .string "HERACROSS than that one.\p"
    .string "Oh, how I adore them, big\n"
    .string "HERACROSS!$"

SixIsland_WaterPath_House1_HeraText_ItsXInchesSameAsBefore:
    .string "Huh? This {STR_VAR_2}-inch measurement…\n"
    .string "Oh, boo! It's the same as before.$"

SixIsland_WaterPath_House1_HeraText_ItsXInchesYInchesWasBiggest:
    .string "Oh, it's just {STR_VAR_2} inches.\n"
    .string "The HERACROSS before was bigger.\p"
    .string "It was {STR_VAR_3} inches, the biggest\n"
    .string "HERACROSS you've brought me.$"

SixIsland_WaterPath_House1_HeraText_ThisWontDo:
    .string "Oh, no! This won't do!\p"
    .string "HERACROSS looks much more macho\n"
    .string "and cool, and has a lovely horn!$"

SixIsland_WaterPath_House1_HeraText_YourBagIsFull:
    .string "Your BAG is full.\n"
    .string "My reward won't fit.$"

SixIsland_WaterPath_House1_HeraText_BiggestHeracrossIsXInches:
    .string "The biggest HERACROSS that I have\n"
    .string "ever seen measured so far is:\p"
    .string "{STR_VAR_3} inches!$"

SixIsland_WaterPath_House1_HeraText_BlankChartOfSomeSort:
    .string "It's a blank chart of some sort.\p"
    .string "It has spaces for writing in\n"
    .string "records of some kind.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SixIsland_WaterPath_House1, translated by tools/ditto/import_frlg_events.py.

SixIsland_WaterPath_House1_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
