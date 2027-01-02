@ Project Ditto (leftovers): Randy's KENYA (Route 35 gate) reaches his sleepy friend. Mail is not built, so
@ any SPEAROW the player hands over serves. Crystal's TM50 NIGHTMARE is TM57 here. FLAG_JOHTO_STORY_GAVE_KENYA turns Randy's thanks into the HP UP.
Route31_MailRecipientScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_NIGHTMARE_TM, Route31_MailDone
	goto_if_set FLAG_JOHTO_STORY_GAVE_KENYA, Route31_MailReward
	goto_if_set FLAG_JOHTO_STORY_GOT_KENYA, Route31_MailOffer
	msgbox Route31_Text_Sleepy, MSGBOX_DEFAULT
	release
	end

Route31_MailOffer::
	msgbox Route31_Text_GotMail, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route31_MailDeclined
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, Route31_MailDeclined
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_ne VAR_RESULT, SPECIES_SPEAROW, Route31_MailWrong
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_eq VAR_RESULT, 0, Route31_MailLastMon
	special DittoHandOverSelectedMon
	goto_if_eq VAR_RESULT, FALSE, Route31_MailHoldsItem
	msgbox Route31_Text_HandOver, MSGBOX_DEFAULT
	msgbox Route31_Text_ReadMail, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_GAVE_KENYA
Route31_MailReward::
	checkitemspace ITEM_TM57
	goto_if_eq VAR_RESULT, FALSE, Route31_MailNoRoom
	giveitem ITEM_TM57
	setflag FLAG_JOHTO_A1_GOT_NIGHTMARE_TM
Route31_MailDone::
	msgbox Route31_Text_Nightmare, MSGBOX_DEFAULT
	release
	end

Route31_MailNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

Route31_MailDeclined::
	msgbox Route31_Text_Declined, MSGBOX_DEFAULT
	release
	end

Route31_MailWrong::
	msgbox Route31_Text_WrongMail, MSGBOX_DEFAULT
	release
	end

Route31_MailLastMon::
	msgbox Route31_Text_LastMon, MSGBOX_DEFAULT
	release
	end

Route31_MailHoldsItem::
	msgbox Route31_Text_HoldsItem, MSGBOX_DEFAULT
	release
	end

Route31_Text_Sleepy:
	.string "… Hnuurg… Huh?\p"
	.string "I walked too far today looking for\n"
	.string "POKéMON.\p"
	.string "My feet hurt and I'm sleepy…\p"
	.string "If I were a wild POKéMON, I'd be easy to\n"
	.string "catch…\p"
	.string "…Zzzz…$"

Route31_Text_GotMail:
	.string "…Zzzz… Huh?\p"
	.string "What's that? You have MAIL for me?$"

Route31_Text_HandOver:
	.string "{PLAYER} handed over the POKéMON\n"
	.string "holding the MAIL.$"

Route31_Text_ReadMail:
	.string "Let's see…\p"
	.string "…DARK CAVE leads to another road…\p"
	.string "That's good to know.\p"
	.string "Thanks for bringing this to me.\p"
	.string "My friend's a good guy, and you're\n"
	.string "swell too!$"

Route31_Text_Declined:
	.string "What? You don't want anything?$"

Route31_Text_WrongMail:
	.string "This MAIL isn't for me.$"

Route31_Text_LastMon:
	.string "If I take that POKéMON from you, what\n"
	.string "are you going to use in battle?$"

@ Project Ditto: NEW LINE for Sasha's review (nothing can be taken along with the POKéMON)
Route31_Text_HoldsItem:
	.string "It's still holding something of yours.\n"
	.string "Take that back first.$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal's TM50 NIGHTMARE text, numbered TM57)
Route31_Text_Nightmare:
	.string "TM57 is NIGHTMARE.\p"
	.string "It's a wicked move that steadily\n"
	.string "cuts the HP of a sleeping foe.\p"
	.string "Ooooh… That's scary…\p"
	.string "I don't want to have bad dreams.$"

@ Project Ditto: NEW LINE for Sasha's review
Route31_CooltrainerMScript::
	msgbox Route31_Text_Larvitar, MSGBOX_NPC
	end

Route31_Text_Larvitar:
	.string "DARK CAVE…\p"
	.string "They say LARVITAR live somewhere in\n"
	.string "all that black.\p"
	.string "I'd want a POKéMON that knows FLASH\n"
	.string "before I went looking!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal explains the BOX)
Route31_TrainerBugCatcherWade1::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_WADE1, Route31_BugCatcherWade1SeenText, Route31_BugCatcherWade1BeatenText
	msgbox Route31_Text_WadeAfter, MSGBOX_AUTOCLOSE
	end

Route31_BugCatcherWade1SeenText:
	.string "I caught a bunch of POKéMON. Let me\n"
	.string "battle with you!$"

Route31_BugCatcherWade1BeatenText:
	.string "Awwwww…$"

Route31_Text_WadeAfter:
	.string "I caught so many bugs today that my\n"
	.string "BOX is crawling with them.\p"
	.string "Don't you dare tell my mom!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route31, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route31CheckMomCallCallback

Route31_MapScripts::
	.byte 0

Route31_YoungsterScript::
	msgbox Route31_YoungsterText, MSGBOX_NPC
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
	finditem ITEM_HP_UP
	end

Route31_PokeBall::
	finditem ITEM_ULTRA_BALL, 5
	end

Route31_Sign::
	msgbox Route31_SignText, MSGBOX_SIGN
	end

Route31_DarkCaveSign::
	msgbox Route31_DarkCaveSignText, MSGBOX_SIGN
	end

Route31_YoungsterText:
	.string "I found a good POKéMON in DARK CAVE.\p"
	.string "I'm going to raise it to take on\n"
	.string "FALKNER.\p"
	.string "He's the leader of VIOLET CITY's GYM.$"

Route31_SignText:
	.string "ROUTE 31\n"
	.string "VIOLET CITY - CHERRYGROVE CITY$"

Route31_DarkCaveSignText:
	.string "DARK CAVE$"
@ END ditto:import_crystal_events
