Route39Barn_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route39Barn, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal Route39BarnTwin1Script)
Route39Barn_Twin1Script::
	msgbox Route39Barn_TwinMoomooIsSickText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal Route39BarnTwin2Script)
Route39Barn_Twin2Script::
	msgbox Route39Barn_TwinMoomooIsSickText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special PlaySlowCry; Crystal MoomooScript)
Route39Barn_MoomooScript::
	msgbox Route39Barn_MoomooWeakMooText_Placeholder, MSGBOX_NPC
	end

Route39Barn_TwinMoomooIsSickText_Placeholder:
	.string "MOOMOO is sick…$"

Route39Barn_MoomooWeakMooText_Placeholder:
	.string "MILTANK: …Moo…$"
@ END ditto:import_crystal_events
