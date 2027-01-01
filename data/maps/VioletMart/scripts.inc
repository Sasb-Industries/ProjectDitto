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

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletMart, translated by tools/ditto/import_crystal_events.py.

VioletMart_MapScripts::
	.byte 0

VioletMart_GrannyScript::
	msgbox VioletMart_GrannyText, MSGBOX_NPC
	end

VioletMart_CooltrainerMScript::
	msgbox VioletMart_CooltrainerMText, MSGBOX_NPC
	end

VioletMart_GrannyText:
	.string "When you first catch a POKéMON, it may\n"
	.string "be weak.\p"
	.string "But it will eventually grow to be strong.\p"
	.string "It's important to treat POKéMON with\n"
	.string "love.$"

VioletMart_CooltrainerMText:
	.string "POKéMON can hold items like POTION and\n"
	.string "ANTIDOTE.\p"
	.string "But they don't appear to know how to\n"
	.string "use manmade items.$"
@ END ditto:import_crystal_events
