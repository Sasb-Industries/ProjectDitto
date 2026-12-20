@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route29Route46Gate, translated by tools/ditto/import_crystal_events.py.

Route29Route46Gate_MapScripts::
	.byte 0

Route29Route46Gate_OfficerScript::
	msgbox Route29Route46Gate_OfficerText, MSGBOX_NPC
	end

Route29Route46Gate_YoungsterScript::
	msgbox Route29Route46Gate_YoungsterText, MSGBOX_NPC
	end

Route29Route46Gate_OfficerText:
	.string "You can't climb ledges.\p"
	.string "But you can jump down from them to take\n"
	.string "a shortcut.$"

Route29Route46Gate_YoungsterText:
	.string "Different kinds of POKéMON appear past\n"
	.string "here.\p"
	.string "If you want to catch them all,\p"
	.string "you have to look everywhere.$"
@ END ditto:import_crystal_events
