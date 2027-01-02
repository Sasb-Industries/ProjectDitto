Route36RuinsOfAlphGate_GrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO, Route36RuinsOfAlphGate_Gramps_TreeGone
	msgbox Route36RuinsOfAlphGate_GrampsText, MSGBOX_DEFAULT
	release
	end

Route36RuinsOfAlphGate_Gramps_TreeGone::
	msgbox Route36RuinsOfAlphGate_Text_TreeGone, MSGBOX_DEFAULT
	release
	end

@ Crystal's line, said while the tree stands.
Route36RuinsOfAlphGate_GrampsText:
	.string "Did you see that strange tree in the\n"
	.string "road?\p"
	.string "That may explain why fewer people are\n"
	.string "visiting the RUINS OF ALPH.$"

@ Project Ditto: NEW LINE for Sasha's review
Route36RuinsOfAlphGate_Text_TreeGone:
	.string "That strange tree is gone from the road.\p"
	.string "Now folks are coming back to the RUINS\n"
	.string "OF ALPH.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route36RuinsOfAlphGate, translated by tools/ditto/import_crystal_events.py.

Route36RuinsOfAlphGate_MapScripts::
	.byte 0

Route36RuinsOfAlphGate_OfficerScript::
	msgbox Route36RuinsOfAlphGate_OfficerText, MSGBOX_NPC
	end

Route36RuinsOfAlphGate_OfficerText:
	.string "Don't you wonder who'd make something\n"
	.string "like this? And why?$"
@ END ditto:import_crystal_events
