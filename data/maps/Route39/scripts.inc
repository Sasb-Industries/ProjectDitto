Route39_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route39, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSailorEugene)
Route39_TrainerSailorEugene::
	msgbox Route39_SailorEugeneSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanmDerek)
Route39_TrainerPokefanmDerek::
	msgbox Route39_PokefanmDerekSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanfRuth)
Route39_TrainerPokefanfRuth::
	msgbox Route39_PokefanfRuthSeenText_Placeholder, MSGBOX_NPC
	end

Route39_Miltank::
	lock
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox Route39_MiltankText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPsychicNorman)
Route39_TrainerPsychicNorman::
	msgbox Route39_PsychicNormanSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_39; Crystal Route39FruitTree)
Route39_FruitTree::
	end

@ Project Ditto placeholder: needs hand script (static encounter: startbattle; Crystal TrainerPokefanfJaime)
Route39_TrainerPokefanfJaime::
	msgbox Route39_PokefanfJaimeSeenText_Placeholder, MSGBOX_NPC
	end

Route39_TrainerTips::
	msgbox Route39_TrainerTipsText, MSGBOX_SIGN
	end

Route39_MoomooFarmSign::
	msgbox Route39_MoomooFarmSignText, MSGBOX_SIGN
	end

Route39_Sign::
	msgbox Route39_SignText, MSGBOX_SIGN
	end

Route39_SailorEugeneSeenText_Placeholder:
	.string "I just got back to OLIVINE.$"

Route39_PokefanmDerekSeenText_Placeholder:
	.string "This is a good time to brag about my\n"
	.string "PIKACHU!$"

Route39_PokefanfRuthSeenText_Placeholder:
	.string "Such darling POKéMON.$"

Route39_MiltankText:
	.string "MILTANK: Mooo!$"

Route39_PsychicNormanSeenText_Placeholder:
	.string "Let me see what your POKéMON are\n"
	.string "capable of.$"

Route39_PokefanfJaimeSeenText_Placeholder:
	.string "You came at just the right time.$"

Route39_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "Use HEADBUTT on trees to shake\n"
	.string "POKéMON out.\p"
	.string "Different kinds of POKéMON drop out of\n"
	.string "trees.\p"
	.string "Use HEADBUTT on any tree you see!$"

Route39_MoomooFarmSignText:
	.string "MOOMOO FARM\p"
	.string "Enjoy Our Fresh and Tasty Milk$"

Route39_SignText:
	.string "ROUTE 39\p"
	.string "OLIVINE CITY -ECRUTEAK CITY$"
@ END ditto:import_crystal_events
