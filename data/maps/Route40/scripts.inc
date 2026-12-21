@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route40, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route40MonicaCallback

Route40_MapScripts::
	.byte 0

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

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal MonicaScript)
Route40_MonicaScript::
	msgbox Route40_MeetMonicaText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special CheckMobileAdapterStatusSpecial; Crystal Route40PokefanMScript)
Route40_PokefanMScript::
	msgbox Route40_PokefanMText_Placeholder, MSGBOX_NPC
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

Route40_MeetMonicaText_Placeholder:
	.string "MONICA: Glad to meet you. I'm MONICA of\n"
	.string "Monday.$"

Route40_PokefanMText_Placeholder:
	.string "Hm! There's a big building up ahead!$"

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
	.string "ROUTE 40 CIANWOOD CITY - OLIVINE CITY$"
@ END ditto:import_crystal_events
