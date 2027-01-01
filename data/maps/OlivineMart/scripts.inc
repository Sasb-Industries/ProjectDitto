@ Project Ditto: one shop sells each TM (design.md, "TMs"): IRON TAIL is sold here.
OlivineMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart OlivineMart_DittoItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
OlivineMart_DittoItems:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_MAX_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	.2byte ITEM_TM23
	pokemartlistend

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineMart, translated by tools/ditto/import_crystal_events.py.

OlivineMart_MapScripts::
	.byte 0

OlivineMart_CooltrainerFScript::
	msgbox OlivineMart_CooltrainerFText, MSGBOX_NPC
	end

OlivineMart_LassScript::
	msgbox OlivineMart_LassText, MSGBOX_NPC
	end

OlivineMart_CooltrainerFText:
	.string "Do your POKéMON already know the move\n"
	.string "for carrying people on water?$"

OlivineMart_LassText:
	.string "My BUTTERFREE came from my boyfriend\n"
	.string "overseas.\p"
	.string "It carried some MAIL from him.\p"
	.string "Want to know what it says?\p"
	.string "Let's see… Nope! It's a secret!$"
@ END ditto:import_crystal_events
