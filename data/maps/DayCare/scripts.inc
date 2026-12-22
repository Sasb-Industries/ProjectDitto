@ Hand-written (Project Ditto, Johto area 3). Crystal's Day-Care house run by Emerald's day-care engine:
@ the LADY inside takes the Pokémon in and out (Emerald's woman, Route117_PokemonDayCare_EventScript_DaycareWoman,
@ shared with Hoenn); the MAN gives the ODD EGG first, then checks on the Pokémon; when an egg is waiting
@ (FLAG_PENDING_DAYCARE_EGG) he stands outside on Route 34 instead and gives it there.
@ The engine keeps the saved state (gSaveBlock1Ptr->daycare), so this uses no story flag beyond the Odd Egg.
DayCare_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DayCare_OnTransition
	.byte 0

DayCare_OnTransition::
	goto_if_set FLAG_PENDING_DAYCARE_EGG, DayCare_EventScript_ManIsOutside
	clearflag FLAG_JOHTO_HIDE_DAY_CARE_MAN_IN_DAY_CARE
	end

DayCare_EventScript_ManIsOutside::
	setflag FLAG_JOHTO_HIDE_DAY_CARE_MAN_IN_DAY_CARE
	end

DayCare_ManScript_Inside::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_ODD_EGG, DayCare_EventScript_ManAlreadyGaveOddEgg
	msgbox DayCare_Text_GiveOddEgg, MSGBOX_DEFAULT
	specialvar VAR_RESULT, DittoHasRoomForEgg
	goto_if_eq VAR_RESULT, FALSE, DayCare_EventScript_PartyFull
	special GiveOddEgg
	message DayCare_Text_GotOddEgg
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	waitbuttonpress
	call DittoIncubator_EventScript_TellWhereSent
	msgbox DayCare_Text_DescribeOddEgg, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_GOT_ODD_EGG
	release
	end

DayCare_EventScript_PartyFull::
	msgbox DayCare_Text_PartyFull, MSGBOX_DEFAULT
	release
	end

@ After the egg: the same man as Hoenn's Route 117 (nicknames, "doing fine", MAIL).
DayCare_EventScript_ManAlreadyGaveOddEgg::
	goto Route117_EventScript_DaycareMan
	end

DayCare_LadyScript::
	goto Route117_PokemonDayCare_EventScript_DaycareWoman
	end

DayCare_Text_GotOddEgg:
	.string "{PLAYER} received the ODD EGG!$"
DayCare_Text_GiveOddEgg:
	.string "I'm the DAY-CARE MAN.\p"
	.string "Do you know about EGGS?\p"
	.string "I was raising POKéMON with my wife, you\n"
	.string "see.\p"
	.string "We were shocked to find an EGG!\p"
	.string "How incredible is that?\p"
	.string "Well, wouldn't you like this EGG?\p"
	.string "Then fine, this is yours to keep!$"

DayCare_Text_DescribeOddEgg:
	.string "I found that when I was caring for\n"
	.string "someone's POKéMON before.\p"
	.string "But the trainer didn't want the EGG, so\n"
	.string "I'd kept it around.$"

DayCare_Text_PartyFull:
	.string "You've no room for this.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DayCare, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, DayCareEggCheckCallback

DayCare_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf
@ END ditto:import_crystal_events
