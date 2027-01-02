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

BlackthornMart_CooltrainerMScript::
	msgbox BlackthornMart_CooltrainerMText, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
BlackthornMart_CooltrainerMText:
	.string "I found a MAX REVIVE in the ICE PATH\n"
	.string "once.\p"
	.string "I've walked it looking at my feet ever\n"
	.string "since.$"

BlackthornMart_BlackBeltScript::
	msgbox BlackthornMart_BlackBeltText, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
BlackthornMart_BlackBeltText:
	.string "ULTRA REPEL lasts five hundred steps.\p"
	.string "I cross ROUTE 45 without meeting a\n"
	.string "thing.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornMart, translated by tools/ditto/import_crystal_events.py.

BlackthornMart_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
