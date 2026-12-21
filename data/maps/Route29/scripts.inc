@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route29, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route29Noop1Scene, SCENE_ROUTE29_NOOP
@ Crystal scene script not ported (story state): Route29Noop2Scene, SCENE_ROUTE29_CATCH_TUTORIAL
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route29TuscanyCallback
@ Crystal trigger not placed: (53, 8) SCENE_ROUTE29_CATCH_TUTORIAL -> Route29Tutorial1
@ Crystal trigger not placed: (53, 9) SCENE_ROUTE29_CATCH_TUTORIAL -> Route29Tutorial2

Route29_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal CatchingTutorialDudeScript)
Route29_CatchingTutorialDudeScript::
	msgbox Route29_CatchingTutorialRepeatText_Placeholder, MSGBOX_NPC
	end

Route29_YoungsterScript::
	msgbox Route29_YoungsterText, MSGBOX_NPC
	end

Route29_TeacherScript::
	msgbox Route29_TeacherText, MSGBOX_NPC
	end

Route29_FruitTree::
	setvar VAR_0x8008, ITEM_ORAN_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_29, Route29_FruitTree_PickedToday
	goto Route29_FruitTree_Bears

Route29_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route29_FruitTree_Picked
	end

Route29_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_29
	end

Route29_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route29_FisherScript::
	msgbox Route29_FisherText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: checktime; Crystal Route29CooltrainerMScript)
Route29_CooltrainerMScript::
	msgbox Route29_CooltrainerMText_WaitingForNight_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal TuscanyScript)
Route29_TuscanyScript::
	msgbox Route29_MeetTuscanyText_Placeholder, MSGBOX_NPC
	end

Route29_Potion::
	finditem ITEM_POTION
	end

Route29_Sign1::
	msgbox Route29_Sign1Text, MSGBOX_SIGN
	end

Route29_Sign2::
	msgbox Route29_Sign2Text, MSGBOX_SIGN
	end

Route29_CatchingTutorialRepeatText_Placeholder:
	.string "Huh? You want me to show you how to\n"
	.string "catch POKéMON?$"

Route29_YoungsterText:
	.string "Yo. How are your POKéMON?\p"
	.string "If they're weak and not ready for\n"
	.string "battle, keep out of the grass.$"

Route29_TeacherText:
	.string "See those ledges? It's scary to jump\n"
	.string "off them.\p"
	.string "But you can go to NEW BARK without\n"
	.string "walking through the grass.$"

Route29_FisherText:
	.string "I wanted to take a break, so I saved to\n"
	.string "record my progress.$"

Route29_CooltrainerMText_WaitingForNight_Placeholder:
	.string "I'm waiting for POKéMON that appear\n"
	.string "only at night.$"

Route29_MeetTuscanyText_Placeholder:
	.string "TUSCANY: I do believe that this is the\n"
	.string "first time we've met?$"

Route29_Sign1Text:
	.string "ROUTE 29 CHERRYGROVE CITY - NEW BARK\n"
	.string "TOWN$"

Route29_Sign2Text:
	.string "ROUTE 29 CHERRYGROVE CITY - NEW BARK\n"
	.string "TOWN$"
@ END ditto:import_crystal_events
