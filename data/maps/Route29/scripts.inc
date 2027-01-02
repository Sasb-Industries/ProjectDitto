@ Project Ditto: Route 29 (johto_scripting.md, area 1). The catching tutorial is skipped (this player
@ knows how to catch; its triggers at (53,8) and (53,9) are not placed). Tuscany appears on
@ Tuesdays only, by the weekday special. Crystal's PINK BOW is not in Gen 3: SILK SCARF (the
@ same Normal-type boost) stands in for it (substitute reward, Sasha reviews).
Route29_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route29_OnTransition
	.byte 0

Route29_OnTransition:
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_TUESDAY, Route29_EventScript_TuscanyHere
	setflag FLAG_JOHTO_HIDE_ROUTE_29_TUSCANY_OF_TUESDAY
	end

Route29_EventScript_TuscanyHere::
	clearflag FLAG_JOHTO_HIDE_ROUTE_29_TUSCANY_OF_TUESDAY
	end

Route29_CatchingTutorialDudeScript::
	lock
	faceplayer
@ Project Ditto: NEW LINE for Sasha's review (the catching tutorial is skipped)
	msgbox Route29_Text_DudeSkipped, MSGBOX_DEFAULT
	release
	end

Route29_Text_DudeSkipped:
	.string "I was going to teach newcomers how to\n"
	.string "catch POKéMON here.\p"
	.string "But you look like you've done plenty of\n"
	.string "that already!$"

Route29_TuscanyScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_PINK_BOW, Route29_EventScript_TuscanyTuesday
	getweekday
	goto_if_ne VAR_RESULT, WEEKDAY_TUESDAY, Route29_EventScript_TuscanyNotTuesday
	goto_if_set FLAG_JOHTO_A1_MET_TUSCANY, Route29_EventScript_TuscanyGives
	msgbox Route29_MeetTuscany, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A1_MET_TUSCANY
Route29_EventScript_TuscanyGives::
	msgbox Route29_TuscanyGives, MSGBOX_DEFAULT
	checkitemspace ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, Route29_EventScript_NoRoom
	giveitem ITEM_SILK_SCARF
	setflag FLAG_JOHTO_A1_GOT_PINK_BOW
	msgbox Route29_TuscanyGave, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_TuscanyTuesday::
	msgbox Route29_TuscanyTuesday, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_TuscanyNotTuesday::
	msgbox Route29_TuscanyNotTuesday, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

@ Crystal: day and morning, "waiting for night"; night, "waiting for morning".
Route29_CooltrainerMScript::
	lock
	faceplayer
	gettimeofday
	goto_if_eq VAR_RESULT, TIME_NIGHT, Route29_EventScript_CooltrainerNight
	msgbox Route29_CooltrainerNight, MSGBOX_DEFAULT
	release
	end

Route29_EventScript_CooltrainerNight::
	msgbox Route29_CooltrainerMorning, MSGBOX_DEFAULT
	release
	end

Route29_TutorialDeclined:
	.string "Oh. Fine, then.\p"
	.string "Anyway, if you want to catch POKéMON,\n"
	.string "you have to walk a lot.$"

Route29_MeetTuscany:
	.string "TUSCANY: I do believe that this is the\n"
	.string "first time we've met?\p"
	.string "Please allow me to introduce myself.\p"
	.string "I am TUSCANY of Tuesday.$"

@ Project Ditto: NEW LINE for Sasha's review (names the SILK SCARF that is given)
Route29_TuscanyGives:
	.string "By way of introduction, please accept\n"
	.string "this gift, a SILK SCARF.$"

@ Project Ditto: NEW LINE for Sasha's review
Route29_TuscanyGave:
	.string "TUSCANY: Wouldn't you agree that it is\n"
	.string "most elegant?\p"
	.string "It strengthens normal-type moves.\p"
	.string "I am certain it will be of use.$"

Route29_TuscanyTuesday:
	.string "TUSCANY: Have you met MONICA, my older\n"
	.string "sister?\p"
	.string "Or my younger brother, WESLEY?\p"
	.string "I am the second of seven children.$"

Route29_TuscanyNotTuesday:
	.string "TUSCANY: Today is not Tuesday. That is\n"
	.string "unfortunate…$"

Route29_CooltrainerNight:
	.string "I'm waiting for POKéMON that appear\n"
	.string "only at night.$"

Route29_CooltrainerMorning:
	.string "I'm waiting for POKéMON that appear\n"
	.string "only in the morning.$"

@ Project Ditto: NEW LINE for Sasha's review
Route29_YoungsterScript::
	msgbox Route29_Text_LookStrong, MSGBOX_NPC
	end

Route29_Text_LookStrong:
	.string "Yo. How are your POKéMON?\p"
	.string "Whoa, don't even answer. They look\n"
	.string "seriously strong!$"

@ Project Ditto: NEW LINE for Sasha's review
Route29_TeacherScript::
	msgbox Route29_Text_Ledges, MSGBOX_NPC
	end

Route29_Text_Ledges:
	.string "See those ledges? I shut my eyes every\n"
	.string "time I jump off one.\p"
	.string "Still beats walking to NEW BARK through\n"
	.string "all that grass!$"

@ Project Ditto: NEW LINE for Sasha's review
Route29_FisherScript::
	msgbox Route29_Text_Rustling, MSGBOX_NPC
	end

Route29_Text_Rustling:
	.string "I came out here to catch my breath.\p"
	.string "Something keeps rustling in those trees.\p"
	.string "A POKéMON that knows HEADBUTT could\n"
	.string "shake it down.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route29, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route29Noop1Scene, SCENE_ROUTE29_NOOP
@ Crystal scene script not ported (story state): Route29Noop2Scene, SCENE_ROUTE29_CATCH_TUTORIAL
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route29TuscanyCallback
@ Crystal trigger not placed: (53, 8) SCENE_ROUTE29_CATCH_TUTORIAL -> Route29Tutorial1
@ Crystal trigger not placed: (53, 9) SCENE_ROUTE29_CATCH_TUTORIAL -> Route29Tutorial2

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

Route29_Potion::
	finditem ITEM_NUGGET
	end

Route29_Sign1::
	msgbox Route29_Sign1Text, MSGBOX_SIGN
	end

Route29_Sign2::
	msgbox Route29_Sign2Text, MSGBOX_SIGN
	end

Route29_Sign1Text:
	.string "ROUTE 29 CHERRYGROVE CITY - NEW BARK\n"
	.string "TOWN$"

Route29_Sign2Text:
	.string "ROUTE 29 CHERRYGROVE CITY - NEW BARK\n"
	.string "TOWN$"
@ END ditto:import_crystal_events
