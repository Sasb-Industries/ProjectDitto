@ Project Ditto: area 4. The radio is flavour text (no radio in this game).
EcruteakLugiaSpeechHouse_LugiaSpeechHouseRadio::
	msgbox EcruteakLugiaSpeechHouse_Text_Radio, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review (no radio shows in this game)
EcruteakLugiaSpeechHouse_Text_Radio:
	.string "It's a radio. It's only playing static.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakLugiaSpeechHouse, translated by tools/ditto/import_crystal_events.py.

EcruteakLugiaSpeechHouse_MapScripts::
	.byte 0

EcruteakLugiaSpeechHouse_GrampsScript::
	msgbox EcruteakLugiaSpeechHouse_GrampsText, MSGBOX_NPC
	end

EcruteakLugiaSpeechHouse_YoungsterScript::
	msgbox EcruteakLugiaSpeechHouse_YoungsterText, MSGBOX_NPC
	end

EcruteakLugiaSpeechHouse_GrampsText:
	.string "This happened when I was young.\p"
	.string "The sky suddenly turned black. A giant\n"
	.string "flying POKé MON was blocking out the\l"
	.string "sun.\p"
	.string "I wonder what that POKéMON was?\p"
	.string "It was like a bird and a dragon.$"

EcruteakLugiaSpeechHouse_YoungsterText:
	.string "Is there really a POKéMON that big?\p"
	.string "If it exists, it must be powerful.$"
@ END ditto:import_crystal_events
