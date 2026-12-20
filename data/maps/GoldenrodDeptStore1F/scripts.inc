GoldenrodDeptStore1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore1F, translated by tools/ditto/import_crystal_events.py.

GoldenrodDeptStore1F_ReceptionistScript::
	msgbox GoldenrodDeptStore1F_ReceptionistText, MSGBOX_NPC
	end

GoldenrodDeptStore1F_PokefanFScript::
	msgbox GoldenrodDeptStore1F_PokefanFText, MSGBOX_NPC
	end

GoldenrodDeptStore1F_BugCatcherScript::
	msgbox GoldenrodDeptStore1F_BugCatcherText, MSGBOX_NPC
	end

GoldenrodDeptStore1F_GentlemanScript::
	msgbox GoldenrodDeptStore1F_GentlemanText, MSGBOX_NPC
	end

GoldenrodDeptStore1F_Directory::
	msgbox GoldenrodDeptStore1F_DirectoryText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (standard script ElevatorButtonScript; Crystal GoldenrodDeptStore1FElevatorButton)
GoldenrodDeptStore1F_ElevatorButton::
	end

GoldenrodDeptStore1F_ReceptionistText:
	.string "Welcome to GOLDEN-ROD DEPT.STORE.$"

GoldenrodDeptStore1F_PokefanFText:
	.string "I'm raring to shop again today!$"

GoldenrodDeptStore1F_BugCatcherText:
	.string "Mom's good at bargain hunting.\p"
	.string "She always buys stuff at lower prices.$"

GoldenrodDeptStore1F_GentlemanText:
	.string "The DEPT.STORE has a decent\n"
	.string "se-lection.\p"
	.string "But some items are only available\p"
	.string "as GAME CORNER prizes.$"

GoldenrodDeptStore1F_DirectoryText:
	.string "1F SERVICE COUNTER\p"
	.string "2F TRAINER'S MARKET\p"
	.string "3F BATTLE COLLECTION\p"
	.string "4F MEDICINE BOX\p"
	.string "5F TM CORNER\p"
	.string "6F TRANQUIL SQUARE\p"
	.string "ROOFTOP LOOKOUT$"
@ END ditto:import_crystal_events
