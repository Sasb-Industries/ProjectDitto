@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyRedGyaradosSpeechHouse, translated by tools/ditto/import_crystal_events.py.

MahoganyRedGyaradosSpeechHouse_MapScripts::
	.byte 0

MahoganyRedGyaradosSpeechHouse_BlackBeltScript::
	msgbox MahoganyRedGyaradosSpeechHouse_BlackBeltText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal MahoganyRedGyaradosSpeechHouseTeacherScript)
MahoganyRedGyaradosSpeechHouse_TeacherScript::
	msgbox MahoganyRedGyaradosSpeechHouse_TeacherText_Placeholder, MSGBOX_NPC
	end

MahoganyRedGyaradosSpeechHouse_BlackBeltText:
	.string "I heard that a red GYARADOS appeared\n"
	.string "at the LAKE.\p"
	.string "That's odd, since even ordinary\n"
	.string "GYARADOS are rare in that lake…$"

MahoganyRedGyaradosSpeechHouse_TeacherText_Placeholder:
	.string "My favorite radio program? I'd say\n"
	.string "POKéMON MUSIC.$"
@ END ditto:import_crystal_events
