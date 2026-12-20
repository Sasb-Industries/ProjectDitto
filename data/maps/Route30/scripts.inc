@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route30, translated by tools/ditto/import_crystal_events.py.

Route30_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special RestartMapMusic; Crystal YoungsterJoey_ImportantBattleScript)
Route30_YoungsterJoey_ImportantBattleScript::
	msgbox Route30_Text_UseTackle_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerYoungsterJoey)
Route30_TrainerYoungsterJoey::
	msgbox Route30_YoungsterJoey1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerYoungsterMikey)
Route30_TrainerYoungsterMikey::
	msgbox Route30_YoungsterMikeySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBugCatcherDon)
Route30_TrainerBugCatcherDon::
	msgbox Route30_BugCatcherDonSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal Route30YoungsterScript)
Route30_YoungsterScript::
	msgbox Route30_YoungsterText_DirectionsToMrPokemonsHouse_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
Route30_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_30_1; Crystal Route30FruitTree1)
Route30_FruitTree1::
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_30_2; Crystal Route30FruitTree2)
Route30_FruitTree2::
	end

Route30_CooltrainerFScript::
	msgbox Route30_CooltrainerFText, MSGBOX_NPC
	end

Route30_Antidote::
	finditem ITEM_ANTIDOTE
	end

Route30_Sign::
	msgbox Route30_SignText, MSGBOX_SIGN
	end

Route30_MrPokemonsHouseDirectionsSign::
	msgbox Route30_MrPokemonsHouseDirectionsSignText, MSGBOX_SIGN
	end

Route30_MrPokemonsHouseSign::
	msgbox Route30_MrPokemonsHouseSignText, MSGBOX_SIGN
	end

Route30_TrainerTips::
	msgbox Route30_TrainerTipsText, MSGBOX_SIGN
	end

Route30_Text_UseTackle_Placeholder:
	.string "Go, RATTATA!$"

Route30_YoungsterJoey1SeenText_Placeholder:
	.string "I just lost, so I'm trying to find more\n"
	.string "POKéMON.$"

Route30_YoungsterMikeySeenText_Placeholder:
	.string "You're a POKéMON trainer, right?$"

Route30_BugCatcherDonSeenText_Placeholder:
	.string "Instead of a bug POKéMON, I found a\n"
	.string "trainer!$"

Route30_YoungsterText_DirectionsToMrPokemonsHouse_Placeholder:
	.string "MR.POKéMON's house? It's a bit farther\n"
	.string "ahead.$"

Route30_CooltrainerFText:
	.string "I'm not a trainer.\p"
	.string "But if you look one in the eyes, prepare\n"
	.string "to battle.$"

Route30_SignText:
	.string "ROUTE 30 VIOLET CITY - CHERRYGROVE\n"
	.string "CITY$"

Route30_MrPokemonsHouseDirectionsSignText:
	.string "MR.POKéMON'S HOUSE STRAIGHT AHEAD!$"

Route30_MrPokemonsHouseSignText:
	.string "MR.POKéMON'S HOUSE$"

Route30_TrainerTipsText:
	.string "TRAINER TIPS No stealing other\n"
	.string "people's POKéMON!\p"
	.string "POKé BALLS are to be thrown only at wild\n"
	.string "POKéMON!$"
@ END ditto:import_crystal_events
