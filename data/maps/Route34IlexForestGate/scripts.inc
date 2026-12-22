@ ---- Area 2: the gate teacher (Crystal Route34IlexForestGateTeacherScript). Gen 3 has no Sweet Scent TM; substitute: the
@ WHITE FLUTE, which also draws out wild POKéMON. The "forest is restless" turn-back is area 9's, below.
Route34IlexForestGate_TeacherScript::
	lock
	faceplayer
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 3, Route34IlexForestGate_TeacherRestless
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 4, Route34IlexForestGate_TeacherRestless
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

@ ---- Area 9: the restless forest (Crystal's Route34IsForestRestlessCallback and Route34IlexForestGateCelebiEvent).
@ A player coming from Route 34 is turned back; one coming out of the forest is not.
.set Route34IlexForestGate_Obj_WalkwayTeacher, 4

Route34IlexForestGate_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34IlexForestGate_OnTransition
	.byte 0

Route34IlexForestGate_OnTransition:
	clearflag FLAG_JOHTO_HIDE_ROUTE_34_ILEX_FOREST_GATE_TEACHER_BEHIND_COUNTER
	setflag FLAG_JOHTO_HIDE_ROUTE_34_ILEX_FOREST_GATE_TEACHER_IN_WALKWAY
	call_if_eq VAR_JOHTO_CELEBI_CHAIN, 3, Route34IlexForestGate_Restless
	call_if_eq VAR_JOHTO_CELEBI_CHAIN, 4, Route34IlexForestGate_Restless
	end

Route34IlexForestGate_Restless:
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ge VAR_TEMP_3, 6, Route34IlexForestGate_RestlessDone
	setflag FLAG_JOHTO_HIDE_ROUTE_34_ILEX_FOREST_GATE_TEACHER_BEHIND_COUNTER
	clearflag FLAG_JOHTO_HIDE_ROUTE_34_ILEX_FOREST_GATE_TEACHER_IN_WALKWAY
	setvar VAR_TEMP_1, 1
Route34IlexForestGate_RestlessDone:
	return

Route34IlexForestGate_TurnBack::
	lockall
	applymovement Route34IlexForestGate_Obj_WalkwayTeacher, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement Route34IlexForestGate_Obj_WalkwayTeacher, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Route34IlexForestGate_Movement_Back
	waitmovement 0
	applymovement Route34IlexForestGate_Obj_WalkwayTeacher, Route34IlexForestGate_Movement_StepOut
	waitmovement 0
	msgbox Route34IlexForestGate_Text_Restless, MSGBOX_DEFAULT
	closemessage
	applymovement Route34IlexForestGate_Obj_WalkwayTeacher, Route34IlexForestGate_Movement_StepBack
	waitmovement 0
	releaseall
	end

Route34IlexForestGate_Movement_Back:
	walk_up
	walk_up
	face_down
	step_end

Route34IlexForestGate_Movement_StepOut:
	walk_left
	face_up
	step_end

Route34IlexForestGate_Movement_StepBack:
	walk_right
	face_up
	step_end

Route34IlexForestGate_Text_Restless:
	.string "Something's wrong in ILEX FOREST…\p"
	.string "You should stay away right now.$"

Route34IlexForestGate_TeacherRestless::
	msgbox Route34IlexForestGate_Text_Restless, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route34IlexForestGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route34IsForestRestlessCallback
@ Crystal trigger not placed: (4, 7) SCENE_ROUTE34ILEXFORESTGATE_TEACHER_BLOCKS_IF_FOREST_IS_RESTLESS -> Route34IlexForestGateCelebiEvent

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
