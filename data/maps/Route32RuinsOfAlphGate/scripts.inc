@ Project Ditto: Crystal's two lines ran into one sentence ("Tourist Site Try the").
Route32RuinsOfAlphGate_OfficerScript::
	msgbox Route32RuinsOfAlphGate_Text_LookAndTouch, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
Route32RuinsOfAlphGate_Text_LookAndTouch:
	.string "The RUINS OF ALPH are a look-and-touch\n"
	.string "tourist site.\p"
	.string "Try the sliding stone panels!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route32RuinsOfAlphGate, translated by tools/ditto/import_crystal_events.py.

Route32RuinsOfAlphGate_MapScripts::
	.byte 0

Route32RuinsOfAlphGate_PokefanMScript::
	msgbox Route32RuinsOfAlphGate_PokefanMText, MSGBOX_NPC
	end

Route32RuinsOfAlphGate_YoungsterScript::
	msgbox Route32RuinsOfAlphGate_YoungsterText, MSGBOX_NPC
	end

Route32RuinsOfAlphGate_PokefanMText:
	.string "You're studying the RUINS?\p"
	.string "I see a scientist in the making.$"

Route32RuinsOfAlphGate_YoungsterText:
	.string "There are drawings on stone panels.\p"
	.string "I tried moving them. I wonder what they\n"
	.string "are.$"
@ END ditto:import_crystal_events
