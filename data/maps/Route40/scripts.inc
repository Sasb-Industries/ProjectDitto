@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route40, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route40MonicaCallback

Route40_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSwimmermSimon)
Route40_TrainerSwimmermSimon::
	msgbox Route40_SwimmermSimonSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSwimmermRandall)
Route40_TrainerSwimmermRandall::
	msgbox Route40_SwimmermRandallSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSwimmerfElaine)
Route40_TrainerSwimmerfElaine::
	msgbox Route40_SwimmerfElaineSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSwimmerfPaula)
Route40_TrainerSwimmerfPaula::
	msgbox Route40_SwimmerfPaulaSeenText_Placeholder, MSGBOX_NPC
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

Route40_SwimmermSimonSeenText_Placeholder:
	.string "You have to warm up before going into\n"
	.string "the water.$"

Route40_SwimmermRandallSeenText_Placeholder:
	.string "Hey, you're young and fit!$"

Route40_SwimmerfElaineSeenText_Placeholder:
	.string "Are you going to CIANWOOD?$"

Route40_SwimmerfPaulaSeenText_Placeholder:
	.string "No inner tube for me.$"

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
