GoldenrodDeptStore3F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore3F, translated by tools/ditto/import_crystal_events.py.

GoldenrodDeptStore3F_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore3F_Items_Goldenrod3F
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore3F_SuperNerdScript::
	msgbox GoldenrodDeptStore3F_SuperNerdText, MSGBOX_NPC
	end

GoldenrodDeptStore3F_RockerScript::
	msgbox GoldenrodDeptStore3F_RockerText, MSGBOX_NPC
	end

GoldenrodDeptStore3F_Directory::
	msgbox GoldenrodDeptStore3F_DirectoryText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (standard script ElevatorButtonScript; Crystal GoldenrodDeptStore3FElevatorButton)
GoldenrodDeptStore3F_ElevatorButton::
	end

GoldenrodDeptStore3F_Items_Goldenrod3F:
	.align 2
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_SPECIAL
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_X_ACCURACY
	pokemartlistend

GoldenrodDeptStore3F_SuperNerdText:
	.string "I, I, I'm really impatient!\p"
	.string "I use X SPEED in battle to speed up my\n"
	.string "POKéMON.$"

GoldenrodDeptStore3F_RockerText:
	.string "Hey! When you bat-tle, do you use X\n"
	.string "SPECIAL?\p"
	.string "It's awesome. It really jacks up\n"
	.string "SPECIAL ATTACK!$"

GoldenrodDeptStore3F_DirectoryText:
	.string "For Victory Seekers\p"
	.string "3F BATTLE COLLECTION$"
@ END ditto:import_crystal_events
