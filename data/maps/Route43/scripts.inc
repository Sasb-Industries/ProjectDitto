@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route43, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route43CheckIfRocketsScene

Route43_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacBen)
Route43_TrainerPokemaniacBen::
	msgbox Route43_PokemaniacBenSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacBrent)
Route43_TrainerPokemaniacBrent::
	msgbox Route43_PokemaniacBrentSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacRon)
Route43_TrainerPokemaniacRon::
	msgbox Route43_PokemaniacRonSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherMarvin)
Route43_TrainerFisherMarvin::
	msgbox Route43_FisherMarvinSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPicnickerTiffany)
Route43_TrainerPicnickerTiffany::
	msgbox Route43_PicnickerTiffanySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCamperSpencer)
Route43_TrainerCamperSpencer::
	msgbox Route43_CamperSpencerSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_43; Crystal Route43FruitTree)
Route43_FruitTree::
	end

Route43_MaxEther::
	finditem ITEM_MAX_ETHER
	end

Route43_Sign1::
	msgbox Route43_Sign1Text, MSGBOX_SIGN
	end

Route43_Sign2::
	msgbox Route43_Sign2Text, MSGBOX_SIGN
	end

Route43_TrainerTips::
	msgbox Route43_TrainerTipsText, MSGBOX_SIGN
	end

Route43_PokemaniacBenSeenText_Placeholder:
	.string "I love POKéMON!$"

Route43_PokemaniacBrentSeenText_Placeholder:
	.string "Hey! Do you have any rare POKéMON?$"

Route43_PokemaniacRonSeenText_Placeholder:
	.string "Would you get this?$"

Route43_FisherMarvinSeenText_Placeholder:
	.string "I'm in a slump.$"

Route43_PicnickerTiffanySeenText_Placeholder:
	.string "Are you going to LAKE OF RAGE too?$"

Route43_CamperSpencerSeenText_Placeholder:
	.string "I can do so much with my POKéMON--it's\n"
	.string "super-fun!$"

Route43_Sign1Text:
	.string "ROUTE 43\p"
	.string "LAKE OF RAGE -MAHOGANY TOWN$"

Route43_Sign2Text:
	.string "ROUTE 43\p"
	.string "LAKE OF RAGE -MAHOGANY TOWN$"

Route43_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "All POKéMON have pros and cons\p"
	.string "depending on their types.\p"
	.string "If their types differ, a higher-\p"
	.string "level POKéMON may lose in battle.\p"
	.string "Learn which types are strong and\p"
	.string "weak against your POKéMON's type.$"
@ END ditto:import_crystal_events
