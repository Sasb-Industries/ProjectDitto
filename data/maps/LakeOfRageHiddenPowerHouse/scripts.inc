@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for LakeOfRageHiddenPowerHouse, translated by tools/ditto/import_crystal_events.py.

LakeOfRageHiddenPowerHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal HiddenPowerGuy)
LakeOfRageHiddenPowerHouse_HiddenPowerGuy::
	msgbox LakeOfRageHiddenPowerHouse_HiddenPowerGuyText1_Placeholder, MSGBOX_NPC
	end

LakeOfRageHiddenPowerHouse_HiddenPowerHouseBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

LakeOfRageHiddenPowerHouse_HiddenPowerGuyText1_Placeholder:
	.string "…You have strayed far…$"
@ END ditto:import_crystal_events
