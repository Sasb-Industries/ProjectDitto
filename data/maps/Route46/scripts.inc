Route46_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route46, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerBailey)
Route46_TrainerHikerBailey::
	msgbox Route46_HikerBaileySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCamperTed)
Route46_TrainerCamperTed::
	msgbox Route46_CamperTedSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPicnickerErin1)
Route46_TrainerPicnickerErin1::
	msgbox Route46_PicnickerErin1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_46_1; Crystal Route46FruitTree1)
Route46_FruitTree1::
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_46_2; Crystal Route46FruitTree2)
Route46_FruitTree2::
	end

Route46_XSpeed::
	finditem ITEM_X_SPEED
	end

Route46_Sign::
	msgbox Route46_SignText, MSGBOX_SIGN
	end

Route46_HikerBaileySeenText_Placeholder:
	.string "Awright! I'll show you the power of\n"
	.string "mountain POKéMON!$"

Route46_CamperTedSeenText_Placeholder:
	.string "I'm raising POKé MON too!$"

Route46_PicnickerErin1SeenText_Placeholder:
	.string "I raise POKéMON too!$"

Route46_SignText:
	.string "ROUTE 46 MOUNTAIN RD. AHEAD$"
@ END ditto:import_crystal_events
