@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore2F, translated by tools/ditto/import_crystal_events.py.

GoldenrodDeptStore2F_MapScripts::
	.byte 0

GoldenrodDeptStore2F_Clerk1Script::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore2F_Items_Goldenrod2F1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

@ Crystal's stock also had FLOWER_MAIL, which this game does not have.
GoldenrodDeptStore2F_Clerk2Script::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore2F_Items_Goldenrod2F2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore2F_YoungsterScript::
	msgbox GoldenrodDeptStore2F_YoungsterText, MSGBOX_NPC
	end

GoldenrodDeptStore2F_CooltrainerFScript::
	msgbox GoldenrodDeptStore2F_CooltrainerFText, MSGBOX_NPC
	end

GoldenrodDeptStore2F_GentlemanScript::
	msgbox GoldenrodDeptStore2F_GentlemanText, MSGBOX_NPC
	end

GoldenrodDeptStore2F_Directory::
	msgbox GoldenrodDeptStore2F_DirectoryText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (standard script ElevatorButtonScript; Crystal GoldenrodDeptStore2FElevatorButton)
GoldenrodDeptStore2F_ElevatorButton::
	end

GoldenrodDeptStore2F_Items_Goldenrod2F1:
	.align 2
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	pokemartlistend

GoldenrodDeptStore2F_Items_Goldenrod2F2:
	.align 2
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_POKE_DOLL
	pokemartlistend

GoldenrodDeptStore2F_YoungsterText:
	.string "POKéGEAR can store up to ten phone\n"
	.string "numbers.\p"
	.string "It's hard to de-cide which numbers to\n"
	.string "keep.$"

GoldenrodDeptStore2F_CooltrainerFText:
	.string "I got my ABRA at the GAME CORNER.\p"
	.string "Now it's my best partner.$"

GoldenrodDeptStore2F_GentlemanText:
	.string "This DEPT.STORE makes me realize\p"
	.string "that GOLDENROD is a big city.\p"
	.string "The selection here is unmatched\n"
	.string "any-where else.$"

GoldenrodDeptStore2F_DirectoryText:
	.string "Your Travel Companion\p"
	.string "2F TRAINER'S MARKET$"
@ END ditto:import_crystal_events
