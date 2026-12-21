GoldenrodDeptStore4F_ElevatorButton::
	goto GoldenrodDeptStoreElevator_ButtonScript
	end

GoldenrodDeptStore4F_GameboyKidScript::
	lock
	faceplayer
	msgbox GoldenrodDeptStore4F_Text_GameboyKid, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceDown
	waitmovement 0
	release
	end

@ Project Ditto: NEW LINE for Sasha's review (Crystal's "Game Link cable" reworded for the Game Boy Advance)
GoldenrodDeptStore4F_Text_GameboyKid:
	.string "Some POKéMON evolve only by being\n"
	.string "traded with a friend's Game Boy Advance.\p"
	.string "I know of four: MACHOKE, KADABRA,\n"
	.string "HAUNTER and, um, GRAVELER.\p"
	.string "I heard there are others too.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore4F, translated by tools/ditto/import_crystal_events.py.

GoldenrodDeptStore4F_MapScripts::
	.byte 0

GoldenrodDeptStore4F_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore4F_Items_Goldenrod4F
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore4F_CooltrainerMScript::
	msgbox GoldenrodDeptStore4F_CooltrainerMText, MSGBOX_NPC
	end

GoldenrodDeptStore4F_BugCatcherScript::
	msgbox GoldenrodDeptStore4F_BugCatcherText, MSGBOX_NPC
	end

GoldenrodDeptStore4F_Directory::
	msgbox GoldenrodDeptStore4F_DirectoryText, MSGBOX_SIGN
	end

GoldenrodDeptStore4F_Items_Goldenrod4F:
	.align 2
	.2byte ITEM_PROTEIN
	.2byte ITEM_IRON
	.2byte ITEM_CARBOS
	.2byte ITEM_CALCIUM
	.2byte ITEM_HP_UP
	pokemartlistend

GoldenrodDeptStore4F_CooltrainerMText:
	.string "Hey. I love strong POKéMON.\p"
	.string "I feed them PRO-TEIN to crank up their\n"
	.string "ATTACK.$"

GoldenrodDeptStore4F_BugCatcherText:
	.string "IRON adds to your POKéMON's DEFENSE.$"

GoldenrodDeptStore4F_DirectoryText:
	.string "Let Us Pump Up Your POKéMON!\p"
	.string "4F MEDICINE BOX$"
@ END ditto:import_crystal_events
