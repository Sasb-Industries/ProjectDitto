@ Project Ditto: Crystal's TM Snore, which does not exist in Gen 3.
DarkCaveBlackthornEntrance_EventScript_ItemSubstitute::
	finditem ITEM_PP_MAX
	end

DarkCaveBlackthornEntrance_PharmacistScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A8_GOT_BLACKGLASSES, DarkCaveBlackthornEntrance_Had
	msgbox DarkCaveBlackthornEntrance_Text_Meet, MSGBOX_DEFAULT
	checkitemspace ITEM_BLACK_GLASSES
	goto_if_eq VAR_RESULT, FALSE, DarkCaveBlackthornEntrance_NoRoom
	giveitem ITEM_BLACK_GLASSES
	setflag FLAG_JOHTO_A8_GOT_BLACKGLASSES
DarkCaveBlackthornEntrance_Had::
	msgbox DarkCaveBlackthornEntrance_Text_Info, MSGBOX_DEFAULT
	release
	end

DarkCaveBlackthornEntrance_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

DarkCaveBlackthornEntrance_Text_Meet:
	.string "Whoa! You startled me there!\p"
	.string "I had my BLACK-GLASSES on, so I didn't\n"
	.string "notice you at all.\p"
	.string "What am I doing here?\p"
	.string "Hey, don't you worry about it.\p"
	.string "I'll give you a pair of BLACK-GLASSES,\n"
	.string "so forget you saw me, OK?$"

DarkCaveBlackthornEntrance_Text_Info:
	.string "BLACKGLASSES ups the power of\n"
	.string "darktype moves.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DarkCaveBlackthornEntrance, translated by tools/ditto/import_crystal_events.py.

DarkCaveBlackthornEntrance_MapScripts::
	.byte 0

DarkCaveBlackthornEntrance_Revive::
	finditem ITEM_MAX_REVIVE
	end
@ END ditto:import_crystal_events
