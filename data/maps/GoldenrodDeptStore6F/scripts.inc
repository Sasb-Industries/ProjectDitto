GoldenrodDeptStore6F_ElevatorButton::
	goto GoldenrodDeptStoreElevator_ButtonScript
	end

@ Crystal's vending machine sells FRESH WATER, SODA POP and LEMONADE at 200/300/350: the same machine
@ as Lilycove's rooftop, so this reuses its script.
GoldenrodDeptStore6F_GoldenrodVendingMachine::
	goto LilycoveCity_DepartmentStoreRooftop_EventScript_VendingMachine
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore6F, translated by tools/ditto/import_crystal_events.py.

GoldenrodDeptStore6F_MapScripts::
	.byte 0

GoldenrodDeptStore6F_LassScript::
	msgbox GoldenrodDeptStore6F_LassText, MSGBOX_NPC
	end

GoldenrodDeptStore6F_SuperNerdScript::
	msgbox GoldenrodDeptStore6F_SuperNerdText, MSGBOX_NPC
	end

GoldenrodDeptStore6F_Directory::
	msgbox GoldenrodDeptStore6F_DirectoryText, MSGBOX_SIGN
	end

GoldenrodDeptStore6F_LassText:
	.string "Do you listen to LUCKY CHANNEL?\p"
	.string "If you want to win, trade POKéMON with\n"
	.string "as many people as possible to get\l"
	.string "different ID numbers.$"

GoldenrodDeptStore6F_SuperNerdText:
	.string "If you're tired, try the vending\n"
	.string "machine's drinks.\p"
	.string "Your POKéMON will love them too.$"

GoldenrodDeptStore6F_DirectoryText:
	.string "Take a Break from Shopping!\p"
	.string "6F TRANQUIL SQUARE$"
@ END ditto:import_crystal_events
