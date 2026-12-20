Route36_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route36, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route36Noop1Scene, SCENE_ROUTE36_NOOP
@ Crystal scene script not ported (story state): Route36Noop2Scene, SCENE_ROUTE36_SUICUNE
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route36ArthurCallback
@ Crystal trigger not placed: (20, 7) SCENE_ROUTE36_SUICUNE -> Route36SuicuneScript
@ Crystal trigger not placed: (22, 7) SCENE_ROUTE36_SUICUNE -> Route36SuicuneScript

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPsychicMark)
Route36_TrainerPsychicMark::
	msgbox Route36_PsychicMarkSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSchoolboyAlan1)
Route36_TrainerSchoolboyAlan1::
	msgbox Route36_SchoolboyAlan1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal SudowoodoScript)
Route36_SudowoodoScript::
	msgbox Route36_UseSquirtbottleText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal Route36LassScript)
Route36_LassScript::
	msgbox Route36_LassText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route36RockSmashGuyScript)
Route36_RockSmashGuyScript::
	msgbox Route36_RockSmashGuyText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_36; Crystal Route36FruitTree)
Route36_FruitTree::
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal ArthurScript)
Route36_ArthurScript::
	msgbox Route36_MeetArthurText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal Route36FloriaScript)
Route36_FloriaScript::
	msgbox Route36_FloriaText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
Route36_ObjectEvent::
	end

Route36_TrainerTips2::
	msgbox Route36_TrainerTips2Text, MSGBOX_SIGN
	end

Route36_RuinsOfAlphNorthSign::
	msgbox Route36_RuinsOfAlphNorthSignText, MSGBOX_SIGN
	end

Route36_Sign::
	msgbox Route36_SignText, MSGBOX_SIGN
	end

Route36_TrainerTips1::
	msgbox Route36_TrainerTips1Text, MSGBOX_SIGN
	end

Route36_PsychicMarkSeenText_Placeholder:
	.string "I'm going to read your thoughts!$"

Route36_SchoolboyAlan1SeenText_Placeholder:
	.string "Thanks to my stud-ies, I'm ready for\n"
	.string "any POKéMON!$"

Route36_UseSquirtbottleText_Placeholder:
	.string "It's a weird tree. Use SQUIRTBOTTLE?$"

Route36_LassText_Placeholder:
	.string "An odd tree is blocking the way to\n"
	.string "GOLDENROD CITY.$"

Route36_RockSmashGuyText1_Placeholder:
	.string "Wa-hey!$"

Route36_MeetArthurText_Placeholder:
	.string "ARTHUR: Who are you?$"

Route36_FloriaText1_Placeholder:
	.string "I'm the FLOWER SHOP's FLORIA!$"

Route36_TrainerTips2Text:
	.string "TRAINER TIPS\p"
	.string "Use DIG to return to the entrance of\n"
	.string "any place.\p"
	.string "It is convenient for exploring\p"
	.string "caves and other landmarks.$"

Route36_RuinsOfAlphNorthSignText:
	.string "RUINS OF ALPH NORTH ENTRANCE$"

Route36_SignText:
	.string "ROUTE 36$"

Route36_TrainerTips1Text:
	.string "TRAINER TIPS\p"
	.string "POKéMON stats vary--even within the\n"
	.string "same species.\p"
	.string "Their stats may be similar at first.\p"
	.string "However, differ-ences will become\p"
	.string "pronounced as the POKéMON grow.$"
@ END ditto:import_crystal_events
