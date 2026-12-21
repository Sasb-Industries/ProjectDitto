@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route37, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route37SunnyCallback

Route37_MapScripts::
	.byte 0

Route37_TrainerTwinsAnnandanne1::
	trainerbattle_single TRAINER_JOHTO_TWINS_ANNANDANNE1, Route37_TwinsAnnandanne1SeenText, Route37_TwinsAnnandanne1BeatenText
	msgbox Route37_TwinsAnnandanne1AfterBattleText, MSGBOX_AUTOCLOSE
	end

Route37_TrainerTwinsAnnandanne2::
	trainerbattle_single TRAINER_JOHTO_TWINS_ANNANDANNE2, Route37_TwinsAnnandanne2SeenText, Route37_TwinsAnnandanne2BeatenText
	msgbox Route37_TwinsAnnandanne2AfterBattleText, MSGBOX_AUTOCLOSE
	end

Route37_TrainerPsychicGreg::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_GREG, Route37_PsychicGregSeenText, Route37_PsychicGregBeatenText
	msgbox Route37_PsychicGregAfterBattleText, MSGBOX_AUTOCLOSE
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

Route37_TwinsAnnandanne1SeenText:
	.string "ANN: ANNE and I are in this together!$"

Route37_TwinsAnnandanne1BeatenText:
	.string "ANN & ANNE: Nnn… A little too strong.$"

Route37_TwinsAnnandanne1AfterBattleText:
	.string "ANN: I can tell what my sister and my\n"
	.string "POKéMON are thinking.$"

Route37_TwinsAnnandanne2SeenText:
	.string "ANNE: ANN and I are in this together!$"

Route37_TwinsAnnandanne2BeatenText:
	.string "ANN & ANNE: Nnn… A little too strong.$"

Route37_TwinsAnnandanne2AfterBattleText:
	.string "ANNE: We share the same feelings as our\n"
	.string "POKéMON.$"

Route37_PsychicGregSeenText:
	.string "POKéMON can't do a thing if they are\n"
	.string "asleep.\p"
	.string "I'll show you how scary that is!$"

Route37_PsychicGregBeatenText:
	.string "I lost. That's pretty sad…$"

Route37_PsychicGregAfterBattleText:
	.string "Putting POKéMON to sleep or paralyzing\n"
	.string "them are good battle techniques.$"

Route37_MeetSunnyText_Placeholder:
	.string "SUNNY: Hi!$"

Route37_SignText:
	.string "ROUTE 37$"
@ END ditto:import_crystal_events
