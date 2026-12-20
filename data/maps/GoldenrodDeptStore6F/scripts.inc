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

@ Project Ditto placeholder: needs hand script (standard script ElevatorButtonScript; Crystal GoldenrodDeptStore6FElevatorButton)
GoldenrodDeptStore6F_ElevatorButton::
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special PlaceMoneyTopRight; Crystal GoldenrodVendingMachine)
GoldenrodDeptStore6F_GoldenrodVendingMachine::
	msgbox GoldenrodDeptStore6F_GoldenrodVendingText_Placeholder, MSGBOX_SIGN
	end

GoldenrodDeptStore6F_LassText:
	.string "Do you listen to LUCKY CHANNEL?\p"
	.string "If you want to win, trade POKéMON\p"
	.string "with as many peo-ple as possible to\p"
	.string "get different ID numbers.$"

GoldenrodDeptStore6F_SuperNerdText:
	.string "If you're tired, try the vending\n"
	.string "machine's drinks.\p"
	.string "Your POKéMON will love them too.$"

GoldenrodDeptStore6F_DirectoryText:
	.string "Take a Break from Shopping!\p"
	.string "6F TRANQUIL SQUARE$"

GoldenrodDeptStore6F_GoldenrodVendingText_Placeholder:
	.string "A vending machine! Here's the menu.$"
@ END ditto:import_crystal_events
