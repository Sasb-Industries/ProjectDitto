@ Project Ditto: Route 40, hand-scripted from Crystal (johto_scripting.md, area 5).
@ MONICA of Monday is only on the route on Mondays (the real calendar, through getweekday) and gives
@ a SHARP BEAK once. Crystal's mobile-adapter branch of the pokefan is dropped.
Route40_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route40_OnTransition
	.byte 0

Route40_OnTransition:
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_MONDAY, Route40_MondayShowMonica
	setflag FLAG_JOHTO_HIDE_ROUTE_40_MONICA_OF_MONDAY
	end

Route40_MondayShowMonica::
	clearflag FLAG_JOHTO_HIDE_ROUTE_40_MONICA_OF_MONDAY
	end

Route40_MonicaScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_SHARP_BEAK, Route40_MonicaGaveGift
	goto_if_set FLAG_JOHTO_STORY_MET_MONICA, Route40_MonicaMetAlready
	msgbox Route40_Text_MeetMonica, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_MET_MONICA
Route40_MonicaMetAlready::
	msgbox Route40_Text_MonicaGivesGift, MSGBOX_DEFAULT
	checkitemspace ITEM_SHARP_BEAK
	goto_if_eq VAR_RESULT, FALSE, Route40_MonicaNoRoom
	giveitem ITEM_SHARP_BEAK
	setflag FLAG_JOHTO_STORY_GOT_SHARP_BEAK
	msgbox Route40_Text_MonicaGaveGift, MSGBOX_DEFAULT
	release
	end

Route40_MonicaGaveGift::
	msgbox Route40_Text_MonicaMonday, MSGBOX_DEFAULT
	release
	end

Route40_MonicaNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

Route40_PokefanMScript::
	msgbox Route40_Text_PokefanM, MSGBOX_NPC
	end

Route40_Text_MeetMonica:
	.string "MONICA: Glad to meet you. I'm MONICA of\n"
	.string "Monday.$"

Route40_Text_MonicaGivesGift:
	.string "As a token of our friendship, I have a\n"
	.string "gift for you!$"

Route40_Text_MonicaGaveGift:
	.string "MONICA: It's an item that raises the\n"
	.string "power of flying-type moves.\p"
	.string "You should equip a bird POKéMON with\n"
	.string "that item.$"

Route40_Text_MonicaMonday:
	.string "MONICA: My brothers and sisters are all\n"
	.string "over the place.\p"
	.string "See if you could find them all!$"

Route40_Text_MonicaNotMonday:
	.string "MONICA: I don't think today is Monday.\n"
	.string "How sad…$"

Route40_Text_PokefanM:
	.string "Hm! There's a big building up ahead!\p"
	.string "What is it?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route40, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route40MonicaCallback

Route40_TrainerSwimmermSimon::
	trainerbattle_single TRAINER_JOHTO_SWIMMERM_SIMON, Route40_SwimmermSimonSeenText, Route40_SwimmermSimonBeatenText
	msgbox Route40_SwimmermSimonAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route40_TrainerSwimmermRandall::
	trainerbattle_single TRAINER_JOHTO_SWIMMERM_RANDALL, Route40_SwimmermRandallSeenText, Route40_SwimmermRandallBeatenText
	msgbox Route40_SwimmermRandallAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route40_TrainerSwimmerfElaine::
	trainerbattle_single TRAINER_JOHTO_SWIMMERF_ELAINE, Route40_SwimmerfElaineSeenText, Route40_SwimmerfElaineBeatenText
	msgbox Route40_SwimmerfElaineAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route40_TrainerSwimmerfPaula::
	trainerbattle_single TRAINER_JOHTO_SWIMMERF_PAULA, Route40_SwimmerfPaulaSeenText, Route40_SwimmerfPaulaBeatenText
	msgbox Route40_SwimmerfPaulaAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route40_Lass1Script::
	msgbox Route40_Lass1Text, MSGBOX_NPC
	end

Route40_Lass2Script::
	msgbox Route40_Lass2Text, MSGBOX_NPC
	end

Route40_StandingYoungsterScript::
	msgbox Route40_StandingYoungsterText, MSGBOX_NPC
	end

Route40_Sign::
	msgbox Route40_SignText, MSGBOX_SIGN
	end

Route40_SwimmermSimonSeenText:
	.string "You have to warm up before going into\n"
	.string "the water.\p"
	.string "That's basic.$"

Route40_SwimmermSimonBeatenText:
	.string "OK! Uncle! I give!$"

Route40_SwimmermSimonAfterBattleText:
	.string "CIANWOOD CITY is a good distance away\n"
	.string "from here.$"

Route40_SwimmermRandallSeenText:
	.string "Hey, you're young and fit!\p"
	.string "Don't ride your POKéMON! Swim!$"

Route40_SwimmermRandallBeatenText:
	.string "Uh-oh. I lost…$"

Route40_SwimmermRandallAfterBattleText:
	.string "Swimming exercises your entire body.\n"
	.string "It's healthy.$"

Route40_SwimmerfElaineSeenText:
	.string "Are you going to CIANWOOD?\p"
	.string "How about a quick battle first?$"

Route40_SwimmerfElaineBeatenText:
	.string "I lost that one!$"

Route40_SwimmerfElaineAfterBattleText:
	.string "I'd say I'm a better swimmer than you.\n"
	.string "Yeah!$"

Route40_SwimmerfPaulaSeenText:
	.string "No inner tube for me.\p"
	.string "I'm hanging on to a sea POKéMON!$"

Route40_SwimmerfPaulaBeatenText:
	.string "Ooh, I'm feeling dizzy!$"

Route40_SwimmerfPaulaAfterBattleText:
	.string "While I float like this, the waves carry\n"
	.string "me along.$"

Route40_Lass1Text:
	.string "Although you can't see it from here,\n"
	.string "CIANWOOD is across the sea.$"

Route40_Lass2Text:
	.string "I came to OLIVINE by ship to see the\n"
	.string "sights and soak up the atmosphere.\p"
	.string "Being a port, it feels so different from\n"
	.string "a big city.$"

Route40_StandingYoungsterText:
	.string "Have you gone to the BATTLE TOWER?\p"
	.string "I think a lot of tough trainers have\n"
	.string "gathered there already.\p"
	.string "But since you have so many BADGES, you\n"
	.string "shouldn't do badly at all.$"

Route40_SignText:
	.string "ROUTE 40\n"
	.string "CIANWOOD CITY - OLIVINE CITY$"
@ END ditto:import_crystal_events
