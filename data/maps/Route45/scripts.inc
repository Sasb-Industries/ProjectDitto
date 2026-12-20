@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route45, translated by tools/ditto/import_crystal_events.py.

Route45_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerErik)
Route45_TrainerHikerErik::
	msgbox Route45_HikerErikSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerMichael)
Route45_TrainerHikerMichael::
	msgbox Route45_HikerMichaelSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerParry)
Route45_TrainerHikerParry::
	msgbox Route45_HikerParry3SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerTimothy)
Route45_TrainerHikerTimothy::
	msgbox Route45_HikerTimothySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBlackbeltKenji)
Route45_TrainerBlackbeltKenji::
	msgbox Route45_BlackbeltKenji3SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermRyan)
Route45_TrainerCooltrainermRyan::
	msgbox Route45_CooltrainermRyanSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfKelly)
Route45_TrainerCooltrainerfKelly::
	msgbox Route45_CooltrainerfKellySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_45; Crystal Route45FruitTree)
Route45_FruitTree::
	end

Route45_Nugget::
	finditem ITEM_NUGGET
	end

Route45_Revive::
	finditem ITEM_REVIVE
	end

Route45_Elixer::
	finditem ITEM_ELIXIR
	end

Route45_MaxPotion::
	finditem ITEM_MAX_POTION
	end

@ Project Ditto placeholder: needs hand script (static encounter: startbattle; Crystal TrainerCamperQuentin)
Route45_TrainerCamperQuentin::
	msgbox Route45_CamperQuentinSeenText_Placeholder, MSGBOX_NPC
	end

Route45_Sign::
	msgbox Route45_SignText, MSGBOX_SIGN
	end

Route45_HikerErikSeenText_Placeholder:
	.string "Be prepared for anything!$"

Route45_HikerMichaelSeenText_Placeholder:
	.string "Yo! You're spunky! But you know what?$"

Route45_HikerParry3SeenText_Placeholder:
	.string "My POKéMON are power packed!$"

Route45_HikerTimothySeenText_Placeholder:
	.string "Why do I climb mountains?$"

Route45_BlackbeltKenji3SeenText_Placeholder:
	.string "I was training here alone.$"

Route45_CooltrainermRyanSeenText_Placeholder:
	.string "What are your thoughts on rais-ing\n"
	.string "POKéMON?$"

Route45_CooltrainerfKellySeenText_Placeholder:
	.string "What is your battle strategy?$"

Route45_CamperQuentinSeenText_Placeholder:
	.string "I'm really, really tough!$"

Route45_SignText:
	.string "ROUTE 45 MOUNTAIN RD. AHEAD$"
@ END ditto:import_crystal_events
