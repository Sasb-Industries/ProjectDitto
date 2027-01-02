@ Project Ditto: area 4. SUNNY of Sunday appears on Sundays only and gives a MAGNET once (as Crystal).
Route37_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route37_OnTransition
	.byte 0

Route37_OnTransition:
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_SUNDAY, Route37_SunnyHere
	setflag FLAG_JOHTO_HIDE_ROUTE_37_SUNNY_OF_SUNDAY
	end

Route37_SunnyHere:
	clearflag FLAG_JOHTO_HIDE_ROUTE_37_SUNNY_OF_SUNDAY
	end

Route37_SunnyScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_MAGNET, Route37_SunnyAfter
	getweekday
	goto_if_ne VAR_RESULT, WEEKDAY_SUNDAY, Route37_SunnyNotSunday
	goto_if_set FLAG_JOHTO_STORY_MET_SUNNY, Route37_SunnyGift
	msgbox Route37_Text_MeetSunny, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_MET_SUNNY
Route37_SunnyGift:
	msgbox Route37_Text_SunnyGivesGift, MSGBOX_DEFAULT
	checkitemspace ITEM_MAGNET
	goto_if_eq VAR_RESULT, FALSE, Route37_SunnyBagFull
	giveitem ITEM_MAGNET
	setflag FLAG_JOHTO_STORY_GOT_MAGNET
	msgbox Route37_Text_SunnyGave, MSGBOX_DEFAULT
	release
	end

Route37_SunnyAfter:
	msgbox Route37_Text_SunnySunday, MSGBOX_DEFAULT
	release
	end

Route37_SunnyNotSunday:
	msgbox Route37_Text_SunnyNotSunday, MSGBOX_DEFAULT
	release
	end

Route37_SunnyBagFull:
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

Route37_Text_MeetSunny:
	.string "SUNNY: Hi!\p"
	.string "I'm SUNNY of Sunday, meaning it's\n"
	.string "Sunday today!$"

Route37_Text_SunnyGivesGift:
	.string "I was told to give you this if I saw\n"
	.string "you!$"

Route37_Text_SunnyGave:
	.string "SUNNY: That thing…\p"
	.string "Um…\p"
	.string "… What was it now…\p"
	.string "…\p"
	.string "Oh! I remember now!\p"
	.string "A POKéMON that knows electric moves\n"
	.string "should hold it.\p"
	.string "My sis MONICA said it powers up\n"
	.string "electric moves!$"

Route37_Text_SunnySunday:
	.string "SUNNY: My sisters and brothers are\n"
	.string "MONICA, TUSCANY, WESLEY, ARTHUR,\l"
	.string "FRIEDA and SANTOS.\p"
	.string "They're all older than me!$"

Route37_Text_SunnyNotSunday:
	.string "SUNNY: Isn't today Sunday?\n"
	.string "Um… I forgot!$"

@ Project Ditto: NEW LINE for Sasha's review
Route37_PsychicGregAfterBattleText:
	.string "I can read minds, you know. Yours is\n"
	.string "full of places far from here.\p"
	.string "HOENN? KANTO? You've really traveled!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route37, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route37SunnyCallback

Route37_TrainerTwinsAnnandanne1::
	trainerbattle_single TRAINER_JOHTO_TWINS_ANNANDANNE1, Route37_TwinsAnnandanne1SeenText, Route37_TwinsAnnandanne1BeatenText
	msgbox Route37_TwinsAnnandanne1AfterBattleText, MSGBOX_AUTOCLOSE
	end

Route37_TrainerTwinsAnnandanne2::
	trainerbattle_single TRAINER_JOHTO_TWINS_ANNANDANNE2, Route37_TwinsAnnandanne2SeenText, Route37_TwinsAnnandanne2BeatenText
	msgbox Route37_TwinsAnnandanne2AfterBattleText, MSGBOX_AUTOCLOSE
	end

Route37_TrainerPsychicGreg::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_GREG, Route37_PsychicGregSeenText, Route37_PsychicGregBeatenText
	msgbox Route37_PsychicGregAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route37_FruitTree1::
	setvar VAR_0x8008, ITEM_RED_APRICORN
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_37_1, Route37_FruitTree1_PickedToday
	goto Route37_FruitTree1_Bears

Route37_FruitTree1_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route37_FruitTree1_Picked
	end

Route37_FruitTree1_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_37_1
	end

Route37_FruitTree1_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route37_FruitTree2::
	setvar VAR_0x8008, ITEM_BLUE_APRICORN
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_37_2, Route37_FruitTree2_PickedToday
	goto Route37_FruitTree2_Bears

Route37_FruitTree2_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route37_FruitTree2_Picked
	end

Route37_FruitTree2_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_37_2
	end

Route37_FruitTree2_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route37_FruitTree3::
	setvar VAR_0x8008, ITEM_BLACK_APRICORN
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_37_3, Route37_FruitTree3_PickedToday
	goto Route37_FruitTree3_Bears

Route37_FruitTree3_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route37_FruitTree3_Picked
	end

Route37_FruitTree3_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_37_3
	end

Route37_FruitTree3_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route37_Sign::
	msgbox Route37_SignText, MSGBOX_SIGN
	end

Route37_TwinsAnnandanne1SeenText:
	.string "ANN: ANNE and I are in this together!$"

Route37_TwinsAnnandanne1BeatenText:
	.string "ANN & ANNE: Nnn… A little too strong.$"

Route37_TwinsAnnandanne1AfterBattleText:
	.string "ANN: I can tell what my sister and my\n"
	.string "POKéMON are thinking.$"

Route37_TwinsAnnandanne2SeenText:
	.string "ANNE: ANN and I are in this together!$"

Route37_TwinsAnnandanne2BeatenText:
	.string "ANN & ANNE: Nnn… A little too strong.$"

Route37_TwinsAnnandanne2AfterBattleText:
	.string "ANNE: We share the same feelings as our\n"
	.string "POKéMON.$"

Route37_PsychicGregSeenText:
	.string "POKéMON can't do a thing if they are\n"
	.string "asleep.\p"
	.string "I'll show you how scary that is!$"

Route37_PsychicGregBeatenText:
	.string "I lost. That's pretty sad…$"

Route37_SignText:
	.string "ROUTE 37$"
@ END ditto:import_crystal_events
