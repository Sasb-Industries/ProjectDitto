@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EarlsPokemonAcademy, translated by tools/ditto/import_crystal_events.py.

EarlsPokemonAcademy_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; Crystal AcademyEarl)
EarlsPokemonAcademy_AcademyEarl::
	msgbox EarlsPokemonAcademy_AcademyEarlIntroText_Placeholder, MSGBOX_NPC
	end

EarlsPokemonAcademy_Youngster1Script::
	msgbox EarlsPokemonAcademy_Youngster1Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal EarlsPokemonAcademyGameboyKid1Script)
EarlsPokemonAcademy_GameboyKid1Script::
	msgbox EarlsPokemonAcademy_GameboyKid1Text_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal EarlsPokemonAcademyGameboyKid2Script)
EarlsPokemonAcademy_GameboyKid2Script::
	msgbox EarlsPokemonAcademy_GameboyKid2Text_Placeholder, MSGBOX_NPC
	end

EarlsPokemonAcademy_Youngster2Script::
	msgbox EarlsPokemonAcademy_Youngster2Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: iffalse; Crystal AcademyNotebook)
EarlsPokemonAcademy_AcademyNotebook::
	msgbox EarlsPokemonAcademy_AcademyNotebookText_Placeholder, MSGBOX_NPC
	end

EarlsPokemonAcademy_AcademyBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

@ Project Ditto placeholder: needs hand script (depends on story state: iffalse; Crystal AcademyBlackboard)
EarlsPokemonAcademy_AcademyBlackboard::
	msgbox EarlsPokemonAcademy_AcademyBlackboardText_Placeholder, MSGBOX_SIGN
	end

EarlsPokemonAcademy_AcademyEarlIntroText_Placeholder:
	.string "EARL, I am!$"

EarlsPokemonAcademy_Youngster1Text:
	.string "I'm taking notes of the teacher's\n"
	.string "lecture.\p"
	.string "I'd better copy the stuff on the\n"
	.string "blackboard too.$"

EarlsPokemonAcademy_GameboyKid1Text_Placeholder:
	.string "I traded my best POKéMON to the guy\n"
	.string "beside me.$"

EarlsPokemonAcademy_GameboyKid2Text_Placeholder:
	.string "Huh? The POKéMON I just got is holding\n"
	.string "something!$"

EarlsPokemonAcademy_Youngster2Text:
	.string "A POKéMON holding a BERRY will heal\n"
	.string "itself in battle.\p"
	.string "Many other items can be held by\n"
	.string "POKéMON…\p"
	.string "It sure is tough taking notes…$"

EarlsPokemonAcademy_AcademyNotebookText_Placeholder:
	.string "It's this kid's notebook…$"

EarlsPokemonAcademy_AcademyBlackboardText_Placeholder:
	.string "The blackboard describes POKéMON\n"
	.string "status changes in battle.$"
@ END ditto:import_crystal_events
