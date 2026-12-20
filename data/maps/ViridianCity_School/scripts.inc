@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ViridianCity_School, translated by tools/ditto/import_frlg_events.py.

ViridianCity_School_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed ViridianCity_School_EventScript_Woman)
ViridianCity_School_EventScript_Woman::
	msgbox ViridianCity_School_Text_ReadBlackboardCarefully_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed ViridianCity_School_EventScript_Lass)
ViridianCity_School_EventScript_Lass::
	msgbox ViridianCity_School_Text_TryingToMemorizeNotes_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed ViridianCity_School_EventScript_Notebook)
ViridianCity_School_EventScript_Notebook::
	msgbox ViridianCity_School_Text_NotebookFirstPage_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (depends on story state: switch; FireRed ViridianCity_School_EventScript_Blackboard)
ViridianCity_School_EventScript_Blackboard::
	msgbox ViridianCity_School_Text_BlackboardListsStatusProblems_Placeholder, MSGBOX_SIGN
	end

ViridianCity_School_EventScript_PokemonJournal::
	lock
	faceplayer
	msgbox ViridianCity_School_PokemonJournal_Text_SpecialFeatureProfOak
	release
	end

ViridianCity_School_Text_ReadBlackboardCarefully_Placeholder:
	.string "Okay!$"

ViridianCity_School_Text_TryingToMemorizeNotes_Placeholder:
	.string "Whew! I'm trying to memorize all my\n"
	.string "notes.$"

ViridianCity_School_Text_NotebookFirstPage_Placeholder:
	.string "Let's check out the notebook.$"

ViridianCity_School_Text_BlackboardListsStatusProblems_Placeholder:
	.string "The blackboard lists POKéMON\n"
	.string "STATUS problems during battles.$"

ViridianCity_School_PokemonJournal_Text_SpecialFeatureProfOak:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: PROF. OAK,\n"
	.string "the POKéMON Researcher!\p"
	.string "PROF. OAK reportedly lives with his\n"
	.string "grandchildren DAISY and {KANTO_RIVAL}.$"
@ END ditto:import_frlg_events
