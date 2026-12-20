@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route33, translated by tools/ditto/import_crystal_events.py.

Route33_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerAnthony)
Route33_TrainerHikerAnthony::
	msgbox Route33_HikerAnthony2SeenText_Placeholder, MSGBOX_NPC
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

Route33_HikerAnthony2SeenText_Placeholder:
	.string "I came through the tunnel, but I still\n"
	.string "have plenty of energy left.$"

Route33_LassText:
	.string "Pant, pant…\p"
	.string "I finally got through that cave.\p"
	.string "It was much bigger than I'd expected.\p"
	.string "I got too tired to explore the whole\n"
	.string "thing, so I came outside.$"

Route33_SignText:
	.string "ROUTE 33$"
@ END ditto:import_crystal_events
