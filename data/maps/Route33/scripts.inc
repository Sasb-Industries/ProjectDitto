@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route33, translated by tools/ditto/import_crystal_events.py.

Route33_MapScripts::
	.byte 0

Route33_TrainerHikerAnthony::
	trainerbattle_single TRAINER_JOHTO_HIKER_ANTHONY2, Route33_HikerAnthony2SeenText, Route33_HikerAnthony2BeatenText
	msgbox Route33_HikerAnthony2AfterText, MSGBOX_AUTOCLOSE
	end

Route33_LassScript::
	msgbox Route33_LassText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_33; Crystal Route33FruitTree)
Route33_FruitTree::
	end

Route33_Sign::
	msgbox Route33_SignText, MSGBOX_SIGN
	end

Route33_HikerAnthony2SeenText:
	.string "I came through the tunnel, but I still\n"
	.string "have plenty of energy left.$"

Route33_HikerAnthony2BeatenText:
	.string "Whoa! You've got more zip than me!$"

Route33_HikerAnthony2AfterText:
	.string "We HIKERS are at our best in the\n"
	.string "mountains.$"

Route33_LassText:
	.string "Pant, pant…\p"
	.string "I finally got through that cave.\p"
	.string "It was much bigger than I'd expected.\p"
	.string "I got too tired to explore the whole\n"
	.string "thing, so I came outside.$"

Route33_SignText:
	.string "ROUTE 33$"
@ END ditto:import_crystal_events
