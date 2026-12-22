@ Hand script (Project Ditto, Johto area 6). Crystal's teacher: her second line follows the Radio Tower
@ takeover (Crystal's ENGINE_ROCKETS_IN_RADIO_TOWER; here FLAG_JOHTO_STORY_ROCKET_TAKEOVER, set when the
@ Mahogany base is cleared, which is when Crystal's gym leader count would call it).
MahoganyRedGyaradosSpeechHouse_TeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_ROCKET_TAKEOVER, MahoganyRedGyaradosSpeechHouse_RocketsInRadioTower
	msgbox MahoganyRedGyaradosSpeechHouse_Text_Teacher, MSGBOX_DEFAULT
	release
	end

MahoganyRedGyaradosSpeechHouse_RocketsInRadioTower::
	msgbox MahoganyRedGyaradosSpeechHouse_Text_TeacherRocketsInRadioTower, MSGBOX_DEFAULT
	release
	end


MahoganyRedGyaradosSpeechHouse_Text_Teacher:
	.string "My favorite radio program? I'd say\n"
	.string "POKéMON MUSIC.$"

MahoganyRedGyaradosSpeechHouse_Text_TeacherRocketsInRadioTower:
	.string "I've been hearing laughter on the\n"
	.string "radio… It's creepy.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyRedGyaradosSpeechHouse, translated by tools/ditto/import_crystal_events.py.

MahoganyRedGyaradosSpeechHouse_MapScripts::
	.byte 0

MahoganyRedGyaradosSpeechHouse_BlackBeltScript::
	msgbox MahoganyRedGyaradosSpeechHouse_BlackBeltText, MSGBOX_NPC
	end

MahoganyRedGyaradosSpeechHouse_BlackBeltText:
	.string "I heard that a red GYARADOS appeared\n"
	.string "at the LAKE.\p"
	.string "That's odd, since even ordinary\n"
	.string "GYARADOS are rare in that lake…$"
@ END ditto:import_crystal_events
