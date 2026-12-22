@ Project Ditto: the siblings' note (text only); the siblings give their gifts on their own days elsewhere.
DayOfWeekSiblingsHouse_DayOfWeekSiblingsHousePokedexScript::
	lockall
	msgbox DayOfWeekSiblingsHouse_T1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DayOfWeekSiblingsHouse_EventScript_End
	msgbox DayOfWeekSiblingsHouse_T2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DayOfWeekSiblingsHouse_EventScript_End
	msgbox DayOfWeekSiblingsHouse_T3, MSGBOX_DEFAULT
DayOfWeekSiblingsHouse_EventScript_End::
	releaseall
	end

DayOfWeekSiblingsHouse_T1:
	.string "There's something written here.\p"
	.string "Read it?$"

DayOfWeekSiblingsHouse_T2:
	.string "To my brothers and sisters:\p"
	.string "We take pride in serving POKéMON\n"
	.string "trainers.\p"
	.string "When trainers talk to you, give them\n"
	.string "something useful.\p"
	.string "Love, MONICA\p"
	.string "Keep reading?$"

DayOfWeekSiblingsHouse_T3:
	.string "MONDAY: MONICA, ROUTE 40\n"
	.string "TUESDAY: TUSCANY, ROUTE 29\l"
	.string "WEDNESDAY: WESLEY, LAKE OF RAGE\l"
	.string "THURSDAY: ARTHUR, ROUTE 36\p"
	.string "FRIDAY: FRIEDA, ROUTE 32\n"
	.string "SATURDAY: SANTOS, BLACKTHORN CITY\l"
	.string "SUNDAY: SUNNY, ROUTE 37$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DayOfWeekSiblingsHouse, translated by tools/ditto/import_crystal_events.py.

DayOfWeekSiblingsHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on story state: iffalse; Crystal DayOfWeekSiblingsHousePokedexScript)
DayOfWeekSiblingsHouse_PokedexScript::
	msgbox DayOfWeekSiblingsHouse_PokedexText1_Placeholder, MSGBOX_NPC
	end

DayOfWeekSiblingsHouse_PokedexText1_Placeholder:
	.string "There's something written here.$"
@ END ditto:import_crystal_events
