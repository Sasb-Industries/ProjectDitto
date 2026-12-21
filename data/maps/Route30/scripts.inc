@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route30, translated by tools/ditto/import_crystal_events.py.

Route30_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special RestartMapMusic; Crystal YoungsterJoey_ImportantBattleScript)
Route30_YoungsterJoey_ImportantBattleScript::
	msgbox Route30_Text_UseTackle_Placeholder, MSGBOX_NPC
	end

Route30_TrainerYoungsterJoey::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_JOEY1, Route30_YoungsterJoey1SeenText, Route30_YoungsterJoey1BeatenText
	msgbox Route30_YoungsterJoey1AfterText, MSGBOX_AUTOCLOSE
	end

Route30_TrainerYoungsterMikey::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_MIKEY, Route30_YoungsterMikeySeenText, Route30_YoungsterMikeyBeatenText
	msgbox Route30_YoungsterMikeyAfterText, MSGBOX_AUTOCLOSE
	end

Route30_TrainerBugCatcherDon::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_DON, Route30_BugCatcherDonSeenText, Route30_BugCatcherDonBeatenText
	msgbox Route30_BugCatcherDonAfterText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal Route30YoungsterScript)
Route30_YoungsterScript::
	msgbox Route30_YoungsterText_DirectionsToMrPokemonsHouse_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
Route30_ObjectEvent::
	end

Route30_FruitTree1::
	setvar VAR_0x8008, ITEM_ORAN_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_1, Route30_FruitTree1_PickedToday
	goto Route30_FruitTree1_Bears

Route30_FruitTree1_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route30_FruitTree1_Picked
	end

Route30_FruitTree1_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_1
	end

Route30_FruitTree1_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route30_FruitTree2::
	setvar VAR_0x8008, ITEM_PECHA_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_2, Route30_FruitTree2_PickedToday
	goto Route30_FruitTree2_Bears

Route30_FruitTree2_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route30_FruitTree2_Picked
	end

Route30_FruitTree2_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_30_2
	end

Route30_FruitTree2_PickedToday::
	setvar VAR_0x8009, TRUE
	return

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

Route30_YoungsterJoey1SeenText:
	.string "I just lost, so I'm trying to find more\n"
	.string "POKéMON.\p"
	.string "Wait! You look weak! Come on, let's\n"
	.string "battle!$"

Route30_YoungsterJoey1BeatenText:
	.string "Ack! I lost again! Doggone it!$"

Route30_YoungsterJoey1AfterText:
	.string "Do I have to have more POKéMON in order\n"
	.string "to battle better?\p"
	.string "No! I'm sticking with this one no matter\n"
	.string "what!$"

Route30_YoungsterMikeySeenText:
	.string "You're a POKéMON trainer, right?\p"
	.string "Then you have to battle!$"

Route30_YoungsterMikeyBeatenText:
	.string "That's strange. I won before.$"

Route30_YoungsterMikeyAfterText:
	.string "Becoming a good trainer is really tough.\p"
	.string "I'm going to battle other people to get\n"
	.string "better.$"

Route30_BugCatcherDonSeenText:
	.string "Instead of a bug POKéMON, I found a\n"
	.string "trainer!$"

Route30_BugCatcherDonBeatenText:
	.string "Argh! You're too strong!$"

Route30_BugCatcherDonAfterText:
	.string "I ran out of POKé BALLS while I was\n"
	.string "catching POKéMON.\p"
	.string "I should've bought some more…$"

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
