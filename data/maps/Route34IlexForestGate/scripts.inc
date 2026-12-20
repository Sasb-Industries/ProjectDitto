Route34IlexForestGate_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route34IlexForestGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route34IsForestRestlessCallback
@ Crystal trigger not placed: (4, 7) SCENE_ROUTE34ILEXFORESTGATE_TEACHER_BLOCKS_IF_FOREST_IS_RESTLESS -> Route34IlexForestGateCelebiEvent

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route34IlexForestGateTeacherScript)
Route34IlexForestGate_TeacherScript::
	msgbox Route34IlexForestGate_TeacherText_Placeholder, MSGBOX_NPC
	end

Route34IlexForestGate_ButterfreeScript::
	lock
	playmoncry SPECIES_BUTTERFREE, CRY_MODE_NORMAL
	msgbox Route34IlexForestGate_ButterfreeText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route34IlexForestGate_LassScript::
	msgbox Route34IlexForestGate_LassText, MSGBOX_NPC
	end

Route34IlexForestGate_TeacherText_Placeholder:
	.string "Oh, honey. You're making a POKéDEX?$"

Route34IlexForestGate_ButterfreeText:
	.string "BUTTERFREE: Freeh!$"

Route34IlexForestGate_LassText:
	.string "Did you see the shrine honoring the\n"
	.string "protector?\p"
	.string "It watches over the FOREST from across\n"
	.string "time.\p"
	.string "I think that it must be a grass-type\n"
	.string "POKéMON.$"
@ END ditto:import_crystal_events
