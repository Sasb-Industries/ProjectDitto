@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletNicknameSpeechHouse, translated by tools/ditto/import_crystal_events.py.

VioletNicknameSpeechHouse_MapScripts::
	.byte 0

VioletNicknameSpeechHouse_TeacherScript::
	msgbox VioletNicknameSpeechHouse_TeacherText, MSGBOX_NPC
	end

VioletNicknameSpeechHouse_LassScript::
	msgbox VioletNicknameSpeechHouse_LassText, MSGBOX_NPC
	end

VioletNicknameSpeechHouse_BirdScript::
	lock
	faceplayer
	playmoncry SPECIES_PIDGEY, CRY_MODE_NORMAL
	msgbox VioletNicknameSpeechHouse_BirdText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletNicknameSpeechHouse_TeacherText:
	.string "She uses the names of her favorite\n"
	.string "things to eat.\p"
	.string "For the nicknames she gives to her\n"
	.string "POKéMON, I mean.$"

VioletNicknameSpeechHouse_LassText:
	.string "I call my PIDGEY STRAWBERRY!$"

VioletNicknameSpeechHouse_BirdText:
	.string "STRAWBERRY: Pijji!$"
@ END ditto:import_crystal_events
