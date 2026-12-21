@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route31, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route31CheckMomCallCallback

Route31_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route31MailRecipientScript)
Route31_MailRecipientScript::
	msgbox Route31_Text_Route31SleepyMan_Placeholder, MSGBOX_NPC
	end

Route31_YoungsterScript::
	msgbox Route31_YoungsterText, MSGBOX_NPC
	end

Route31_TrainerBugCatcherWade1::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_WADE1, Route31_BugCatcherWade1SeenText, Route31_BugCatcherWade1BeatenText
	msgbox Route31_BugCatcherWade1AfterText, MSGBOX_AUTOCLOSE
	end

Route31_CooltrainerMScript::
	msgbox Route31_CooltrainerMText, MSGBOX_NPC
	end

Route31_FruitTree::
	setvar VAR_0x8008, ITEM_PERSIM_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_31, Route31_FruitTree_PickedToday
	goto Route31_FruitTree_Bears

Route31_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route31_FruitTree_Picked
	end

Route31_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_31
	end

Route31_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route31_Potion::
	finditem ITEM_POTION
	end

Route31_PokeBall::
	finditem ITEM_POKE_BALL
	end

Route31_Sign::
	msgbox Route31_SignText, MSGBOX_SIGN
	end

Route31_DarkCaveSign::
	msgbox Route31_DarkCaveSignText, MSGBOX_SIGN
	end

Route31_Text_Route31SleepyMan_Placeholder:
	.string "… Hnuurg… Huh?$"

Route31_YoungsterText:
	.string "I found a good POKéMON in DARK CAVE.\p"
	.string "I'm going to raise it to take on\n"
	.string "FALKNER.\p"
	.string "He's the leader of VIOLET CITY's GYM.$"

Route31_BugCatcherWade1SeenText:
	.string "I caught a bunch of POKéMON. Let me\n"
	.string "battle with you!$"

Route31_BugCatcherWade1BeatenText:
	.string "Awwwww…$"

Route31_BugCatcherWade1AfterText:
	.string "You can catch POKéMON even if you have\n"
	.string "six with you.\p"
	.string "If you catch one, it'll go to your BOX\n"
	.string "automatically.$"

Route31_CooltrainerMText:
	.string "DARK CAVE…\p"
	.string "If POKéMON could light it up, I'd explore\n"
	.string "it.$"

Route31_SignText:
	.string "ROUTE 31 VIOLET CITY - CHERRYGROVE\n"
	.string "CITY$"

Route31_DarkCaveSignText:
	.string "DARK CAVE$"
@ END ditto:import_crystal_events
