@ ---- Area 2: the gate teacher (Crystal Route34IlexForestGateTeacherScript). Gen 3 has no Sweet Scent TM; substitute: the
@ WHITE FLUTE, which also draws out wild POKéMON. Crystal's "forest is restless" trigger belongs to the Celebi event (area 9).
Route34IlexForestGate_TeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_SWEET_SCENT_GIFT, Route34IlexForestGate_TeacherGiven
	msgbox Route34IlexForestGate_Text_Teacher, MSGBOX_DEFAULT
	checkitemspace ITEM_WHITE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, Route34IlexForestGate_TeacherNoRoom
	giveitem ITEM_WHITE_FLUTE
	setflag FLAG_JOHTO_A2_GOT_SWEET_SCENT_GIFT
Route34IlexForestGate_TeacherGiven::
	msgbox Route34IlexForestGate_Text_TeacherGiven, MSGBOX_DEFAULT
	release
	end

Route34IlexForestGate_TeacherNoRoom::
	msgbox Route34IlexForestGate_Text_TeacherNoRoom, MSGBOX_DEFAULT
	release
	end

Route34IlexForestGate_Text_Teacher:
	@ Project Ditto: NEW LINE for Sasha's review (the last two sentences replace "Try using this TM.")
	.string "Oh, honey. You're making a POKéDEX?\p"
	.string "It must be hard if POKéMON won't\n"
	.string "appear. Take this FLUTE.$"

Route34IlexForestGate_Text_TeacherGiven:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "Blow it, and wild POKéMON will be\n"
	.string "drawn to you.$"

Route34IlexForestGate_Text_TeacherNoRoom:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "Your BAG is full, honey.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route34IlexForestGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route34IsForestRestlessCallback
@ Crystal trigger not placed: (4, 7) SCENE_ROUTE34ILEXFORESTGATE_TEACHER_BLOCKS_IF_FOREST_IS_RESTLESS -> Route34IlexForestGateCelebiEvent

Route34IlexForestGate_MapScripts::
	.byte 0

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

Route34IlexForestGate_ButterfreeText:
	.string "BUTTERFREE: Freeh!$"

Route34IlexForestGate_LassText:
	.string "Did you see the shrine honoring the\n"
	.string "protector?\p"
	.string "It watches over the FOREST from across\n"
	.string "time.\p"
	.string "I think that it must be a grasstype\n"
	.string "POKéMON.$"
@ END ditto:import_crystal_events
