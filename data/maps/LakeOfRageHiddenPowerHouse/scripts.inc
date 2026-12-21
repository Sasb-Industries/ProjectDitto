
@ Hand script (Project Ditto, Johto area 6). Crystal's HiddenPowerGuy: TM10 Hidden Power is Emerald's TM10.
LakeOfRageHiddenPowerHouse_HiddenPowerGuy::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A6_GOT_HIDDEN_POWER, LakeOfRageHiddenPowerHouse_AlreadyGotItem
	msgbox LakeOfRageHiddenPowerHouse_Text_HiddenPowerGuyText1, MSGBOX_DEFAULT
	giveitem ITEM_TM10
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_JOHTO_A6_GOT_HIDDEN_POWER
	msgbox LakeOfRageHiddenPowerHouse_Text_HiddenPowerGuyText2, MSGBOX_DEFAULT
	release
	end

LakeOfRageHiddenPowerHouse_AlreadyGotItem::
	msgbox LakeOfRageHiddenPowerHouse_Text_HiddenPowerGuyText3, MSGBOX_DEFAULT
	release
	end

LakeOfRageHiddenPowerHouse_Text_HiddenPowerGuyText1:
	.string "…You have strayed far…\p"
	.string "Here I have meditated. Inside me, a new\n"
	.string "power has been awakened.\p"
	.string "Let me share my power with your\n"
	.string "POKéMON. Take this, child.$"

LakeOfRageHiddenPowerHouse_Text_HiddenPowerGuyText2:
	.string "Do you see it? It is HIDDEN POWER!\p"
	.string "It draws out the power of POKéMON for\n"
	.string "attacking.\p"
	.string "Remember this: its type and power\n"
	.string "depend on the POKé MON using it.$"

LakeOfRageHiddenPowerHouse_Text_HiddenPowerGuyText3:
	.string "I am meditating…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for LakeOfRageHiddenPowerHouse, translated by tools/ditto/import_crystal_events.py.

LakeOfRageHiddenPowerHouse_MapScripts::
	.byte 0

LakeOfRageHiddenPowerHouse_HiddenPowerHouseBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf
@ END ditto:import_crystal_events
