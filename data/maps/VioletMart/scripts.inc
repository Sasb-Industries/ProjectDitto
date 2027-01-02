@ Project Ditto: one shop sells each TM (design.md, "TMs"): SWEET SCENT is sold here.
VioletMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VioletMart_DittoItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
VioletMart_DittoItems:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_SPEED
	.2byte ITEM_TM60
	pokemartlistend

@ Project Ditto: NEW LINE for Sasha's review
VioletMart_GrannyScript::
	msgbox VioletMart_Text_SweetScent, MSGBOX_NPC
	end

VioletMart_Text_SweetScent:
	.string "I've shopped here since it was one\n"
	.string "little stall.\p"
	.string "Now they even sell SWEET SCENT on a\n"
	.string "TM!$"

@ Project Ditto: NEW LINE for Sasha's review
VioletMart_CooltrainerMScript::
	msgbox VioletMart_Text_FruitTrees, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review (the fruit tree news was said four times)
VioletMart_Text_FruitTrees:
	.string "I came in to buy one REVIVE.\n"
	.string "I'm leaving with a BAG full of things.\p"
	.string "How do they do it?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletMart, translated by tools/ditto/import_crystal_events.py.

VioletMart_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
