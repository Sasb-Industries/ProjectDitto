@ Project Ditto: Johto's fruit trees, after Crystal's FruitTreeScript. Hand-written; the
@ per-tree scripts (the item and the picked-today flag) are generated into each map's
@ scripts.inc by tools/ditto/import_crystal_events.py.
@
@ Input:  VAR_0x8008 = the item the tree bears, VAR_0x8009 = TRUE if the tree was already
@         picked today (its FLAG_DAILY_JOHTO_FRUIT_*, cleared when the in-game day changes).
@ Output: VAR_RESULT = TRUE if the player took the fruit now (the caller then sets the flag).
@ Text: Crystal's _FruitBearingTreeText, _HeyItsFruitText, _FruitPackIsFullText and
@ _NothingHereText. Crystal's "Obtained X!" is Emerald's own item message.

DittoJohto_EventScript_FruitTree::
	lock
	bufferitemname STR_VAR_1, VAR_0x8008
	msgbox DittoJohto_Text_FruitBearingTree, MSGBOX_DEFAULT
	goto_if_eq VAR_0x8009, TRUE, DittoJohto_EventScript_FruitTreeEmpty
	msgbox DittoJohto_Text_HeyItsFruit, MSGBOX_DEFAULT
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, DittoJohto_EventScript_FruitTreePackFull
	setvar VAR_RESULT, TRUE
	release
	return

DittoJohto_EventScript_FruitTreeEmpty::
	msgbox DittoJohto_Text_NothingHere, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	release
	return

DittoJohto_EventScript_FruitTreePackFull::
	msgbox DittoJohto_Text_FruitPackIsFull, MSGBOX_DEFAULT
	setvar VAR_RESULT, FALSE
	release
	return

DittoJohto_Text_FruitBearingTree:
	.string "It's a fruit-\n"
	.string "bearing tree.$"

DittoJohto_Text_HeyItsFruit:
	.string "Hey! It's\n"
	.string "{STR_VAR_1}!$"

DittoJohto_Text_FruitPackIsFull:
	.string "But the PACK is\n"
	.string "full…$"

DittoJohto_Text_NothingHere:
	.string "There's nothing\n"
	.string "here…$"
