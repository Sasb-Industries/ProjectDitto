@ Project Ditto: one shop sells each TM (design.md, "TMs"): ZAP CANNON is sold here.
BlackthornMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart BlackthornMart_DittoItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
BlackthornMart_DittoItems:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_MAX_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_TM59
	.2byte ITEM_TM02
	.2byte ITEM_TM01
	pokemartlistend

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornMart, translated by tools/ditto/import_crystal_events.py.

BlackthornMart_MapScripts::
	.byte 0

BlackthornMart_CooltrainerMScript::
	msgbox BlackthornMart_CooltrainerMText, MSGBOX_NPC
	end

BlackthornMart_BlackBeltScript::
	msgbox BlackthornMart_BlackBeltText, MSGBOX_NPC
	end

BlackthornMart_CooltrainerMText:
	.string "You can't buy MAX REVIVE, but it fully\n"
	.string "restores a fainted POKéMON.\p"
	.string "Beware--it won't restore PP, the POWER\n"
	.string "POINTS needed for moves.$"

BlackthornMart_BlackBeltText:
	.string "MAX REPEL keeps weak POKéMON away\n"
	.string "from you.\p"
	.string "It's the longest lasting of the REPEL\n"
	.string "sprays.$"
@ END ditto:import_crystal_events
