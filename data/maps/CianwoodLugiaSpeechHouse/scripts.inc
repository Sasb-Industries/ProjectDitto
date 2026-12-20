@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodLugiaSpeechHouse, translated by tools/ditto/import_crystal_events.py.

CianwoodLugiaSpeechHouse_MapScripts::
	.byte 0

CianwoodLugiaSpeechHouse_TeacherScript::
	msgbox CianwoodLugiaSpeechHouse_TeacherText, MSGBOX_NPC
	end

CianwoodLugiaSpeechHouse_LassScript::
	msgbox CianwoodLugiaSpeechHouse_LassText, MSGBOX_NPC
	end

CianwoodLugiaSpeechHouse_TwinScript::
	msgbox CianwoodLugiaSpeechHouse_TwinText, MSGBOX_NPC
	end

CianwoodLugiaSpeechHouse_Bookshelf::
	goto DittoJohto_EventScript_PictureBookshelf

CianwoodLugiaSpeechHouse_TeacherText:
	.string "You came from OLIVINE?\p"
	.string "Do you remember the four islands along\n"
	.string "the way?\p"
	.string "I heard that a mythical sea crea-ture\n"
	.string "is hiding in them.$"

CianwoodLugiaSpeechHouse_LassText:
	.string "I heard that you can only see it if\p"
	.string "you have a SILVER WING.\p"
	.string "It must have the same scent as the\n"
	.string "creature.$"

CianwoodLugiaSpeechHouse_TwinText:
	.string "I've heard that the whirlpools\p"
	.string "around the islands are caused by the\n"
	.string "sea creature.\p"
	.string "You might need a special move to get\n"
	.string "past them.$"
@ END ditto:import_crystal_events
