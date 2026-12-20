@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route42, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route42Noop1Scene, SCENE_ROUTE42_NOOP
@ Crystal scene script not ported (story state): Route42Noop2Scene, SCENE_ROUTE42_SUICUNE
@ Crystal trigger not placed: (24, 14) SCENE_ROUTE42_SUICUNE -> Route42SuicuneScript

Route42_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherTully)
Route42_TrainerFisherTully::
	msgbox Route42_FisherTullySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerHikerBenjamin)
Route42_TrainerHikerBenjamin::
	msgbox Route42_HikerBenjaminSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokemaniacShane)
Route42_TrainerPokemaniacShane::
	msgbox Route42_PokemaniacShaneSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_42_1; Crystal Route42FruitTree1)
Route42_FruitTree1::
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_42_2; Crystal Route42FruitTree2)
Route42_FruitTree2::
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_42_3; Crystal Route42FruitTree3)
Route42_FruitTree3::
	end

Route42_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

Route42_SuperPotion::
	finditem ITEM_SUPER_POTION
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
Route42_ObjectEvent::
	end

Route42_Sign1::
	msgbox Route42_Sign1Text, MSGBOX_SIGN
	end

Route42_MtMortarSign1::
	msgbox Route42_MtMortarSign1Text, MSGBOX_SIGN
	end

Route42_MtMortarSign2::
	msgbox Route42_MtMortarSign2Text, MSGBOX_SIGN
	end

Route42_Sign2::
	msgbox Route42_Sign2Text, MSGBOX_SIGN
	end

Route42_FisherTullySeenText_Placeholder:
	.string "Let me demonstrate the power of the\n"
	.string "POKéMON I caught!$"

Route42_HikerBenjaminSeenText_Placeholder:
	.string "Ah, it's good to be outside! I feel so\n"
	.string "free!$"

Route42_PokemaniacShaneSeenText_Placeholder:
	.string "HEY!$"

Route42_Sign1Text:
	.string "ROUTE 42\p"
	.string "ECRUTEAK CITY -MAHOGANY TOWN$"

Route42_MtMortarSign1Text:
	.string "MT.MORTAR\p"
	.string "WATERFALL CAVE INSIDE$"

Route42_MtMortarSign2Text:
	.string "MT.MORTAR\p"
	.string "WATERFALL CAVE INSIDE$"

Route42_Sign2Text:
	.string "ROUTE 42\p"
	.string "ECRUTEAK CITY -MAHOGANY TOWN$"
@ END ditto:import_crystal_events
