@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route36, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route36Noop1Scene, SCENE_ROUTE36_NOOP
@ Crystal scene script not ported (story state): Route36Noop2Scene, SCENE_ROUTE36_SUICUNE
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route36ArthurCallback
@ Crystal trigger not placed: (20, 7) SCENE_ROUTE36_SUICUNE -> Route36SuicuneScript
@ Crystal trigger not placed: (22, 7) SCENE_ROUTE36_SUICUNE -> Route36SuicuneScript

Route36_MapScripts::
	.byte 0

Route36_TrainerPsychicMark::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_MARK, Route36_PsychicMarkSeenText, Route36_PsychicMarkBeatenText
	msgbox Route36_PsychicMarkAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route36_TrainerSchoolboyAlan1::
	trainerbattle_single TRAINER_JOHTO_SCHOOLBOY_ALAN1, Route36_SchoolboyAlan1SeenText, Route36_SchoolboyAlan1BeatenText
	msgbox Route36_SchoolboyAlanBooksText, MSGBOX_AUTOCLOSE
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

Route36_FruitTree::
	setvar VAR_0x8008, ITEM_RAWST_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_36, Route36_FruitTree_PickedToday
	goto Route36_FruitTree_Bears

Route36_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route36_FruitTree_Picked
	end

Route36_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_36
	end

Route36_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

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

Route36_PsychicMarkSeenText:
	.string "I'm going to read your thoughts!$"

Route36_PsychicMarkBeatenText:
	.string "I misread you!$"

Route36_PsychicMarkAfterBattleText:
	.string "I'd be strong if only I could tell what\n"
	.string "my opponent was thinking.$"

Route36_SchoolboyAlan1SeenText:
	.string "Thanks to my studies, I'm ready for any\n"
	.string "POKéMON!$"

Route36_SchoolboyAlan1BeatenText:
	.string "Oops! Computation error?$"

Route36_SchoolboyAlanBooksText:
	.string "Darn. I study five hours a day too.\p"
	.string "There's more to learning than just\n"
	.string "reading books.$"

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
	.string "TRAINER TIPS Use DIG to return to the\n"
	.string "entrance of any place.\p"
	.string "It is convenient for exploring caves\n"
	.string "and other landmarks.$"

Route36_RuinsOfAlphNorthSignText:
	.string "RUINS OF ALPH NORTH ENTRANCE$"

Route36_SignText:
	.string "ROUTE 36$"

Route36_TrainerTips1Text:
	.string "TRAINER TIPS POKéMON stats\n"
	.string "vary--even within the same species.\p"
	.string "Their stats may be similar at first.\p"
	.string "However, differences will become\n"
	.string "pronounced as the POKéMON grow.$"
@ END ditto:import_crystal_events
