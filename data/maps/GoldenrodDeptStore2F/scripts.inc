GoldenrodDeptStore2F_ElevatorButton::
	goto GoldenrodDeptStoreElevator_ButtonScript
	end

@ Project Ditto: hand-written so the line fits this game.
GoldenrodDeptStore2F_YoungsterScript::
	msgbox GoldenrodDeptStore2F_Text_Numbers, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodDeptStore2F_Text_Numbers:
	.string "My POKéNAV keeps the numbers of\n"
	.string "TRAINERS I meet.\p"
	.string "It's hard to decide which ones to\n"
	.string "call.$"

@ Project Ditto: stock fits the levels here, not the original game's (design.md, "Marts").
GoldenrodDeptStore2F_Clerk1Script::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore2F_Items_Goldenrod2F1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodDeptStore2F_Items_Goldenrod2F1:
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	pokemartlistend

@ Project Ditto: stock fits the levels here, not the original game's (design.md, "Marts").
GoldenrodDeptStore2F_Clerk2Script::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore2F_Items_Goldenrod2F2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodDeptStore2F_Items_Goldenrod2F2:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POKE_BALL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_POKE_DOLL
	pokemartlistend

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore2F, translated by tools/ditto/import_crystal_events.py.

GoldenrodDeptStore2F_MapScripts::
	.byte 0

GoldenrodDeptStore2F_CooltrainerFScript::
	msgbox GoldenrodDeptStore2F_CooltrainerFText, MSGBOX_NPC
	end

GoldenrodDeptStore2F_GentlemanScript::
	msgbox GoldenrodDeptStore2F_GentlemanText, MSGBOX_NPC
	end

GoldenrodDeptStore2F_Directory::
	msgbox GoldenrodDeptStore2F_DirectoryText, MSGBOX_SIGN
	end

GoldenrodDeptStore2F_CooltrainerFText:
	.string "I got my ABRA at the GAME CORNER.\p"
	.string "Now it's my best partner.$"

GoldenrodDeptStore2F_GentlemanText:
	.string "This DEPT.STORE makes me realize that\n"
	.string "GOLDENROD is a big city.\p"
	.string "The selection here is unmatched\n"
	.string "anywhere else.$"

GoldenrodDeptStore2F_DirectoryText:
	.string "Your Travel Companion 2F TRAINER'S\n"
	.string "MARKET$"
@ END ditto:import_crystal_events
