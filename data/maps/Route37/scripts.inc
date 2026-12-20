@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route37, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route37SunnyCallback

Route37_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsAnnandanne1)
Route37_TrainerTwinsAnnandanne1::
	msgbox Route37_TwinsAnnandanne1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsAnnandanne2)
Route37_TrainerTwinsAnnandanne2::
	msgbox Route37_TwinsAnnandanne2SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPsychicGreg)
Route37_TrainerPsychicGreg::
	msgbox Route37_PsychicGregSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_37_1; Crystal Route37FruitTree1)
Route37_FruitTree1::
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal SunnyScript)
Route37_SunnyScript::
	msgbox Route37_MeetSunnyText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_37_2; Crystal Route37FruitTree2)
Route37_FruitTree2::
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_37_3; Crystal Route37FruitTree3)
Route37_FruitTree3::
	end

Route37_Sign::
	msgbox Route37_SignText, MSGBOX_SIGN
	end

Route37_TwinsAnnandanne1SeenText_Placeholder:
	.string "ANN: ANNE and I are in this to-gether!$"

Route37_TwinsAnnandanne2SeenText_Placeholder:
	.string "ANNE: ANN and I are in this to-gether!$"

Route37_PsychicGregSeenText_Placeholder:
	.string "POKéMON can't do a thing if they are\n"
	.string "asleep.$"

Route37_MeetSunnyText_Placeholder:
	.string "SUNNY: Hi!$"

Route37_SignText:
	.string "ROUTE 37$"
@ END ditto:import_crystal_events
