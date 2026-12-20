@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletMart, translated by tools/ditto/import_crystal_events.py.

VioletMart_MapScripts::
	.byte 0

@ Crystal's stock also had FLOWER_MAIL, which this game does not have.
VioletMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart VioletMart_Items_Violet
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VioletMart_GrannyScript::
	msgbox VioletMart_GrannyText, MSGBOX_NPC
	end

VioletMart_CooltrainerMScript::
	msgbox VioletMart_CooltrainerMText, MSGBOX_NPC
	end

VioletMart_Items_Violet:
	.align 2
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_X_DEFEND
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_SPEED
	pokemartlistend

VioletMart_GrannyText:
	.string "When you first catch a POKéMON, it may\n"
	.string "be weak.\p"
	.string "But it will even-tually grow to be\n"
	.string "strong.\p"
	.string "It's important to treat POKéMON with\n"
	.string "love.$"

VioletMart_CooltrainerMText:
	.string "POKéMON can hold items like POTION and\n"
	.string "ANTIDOTE.\p"
	.string "But they don't appear to know how\p"
	.string "to use manmade items.$"
@ END ditto:import_crystal_events
