Route26HealHouse_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route26HealHouse, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (Crystal special: special FadeOutToBlack; Crystal Route26HealHouseTeacherScript)
Route26HealHouse_TeacherScript::
	msgbox Route26HealHouse_RestAWhileText_Placeholder, MSGBOX_NPC
	end

Route26HealHouse_Bookshelf::
	goto DittoJohto_EventScript_PictureBookshelf

Route26HealHouse_RestAWhileText_Placeholder:
	.string "Your POKéMON look a little tired.$"
@ END ditto:import_crystal_events
