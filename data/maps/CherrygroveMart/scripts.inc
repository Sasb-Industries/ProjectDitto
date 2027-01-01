@ Project Ditto: one stock from the start, fit for the levels here (design.md, "Marts"). Crystal sells no
@ POKE BALLS until ELM has the egg, but here the player is a veteran.
CherrygroveMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CherrygroveMart_Items_Balls
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

CherrygroveMart_CooltrainerMScript::
	lock
	faceplayer
	msgbox CherrygroveMart_CooltrainerBalls, MSGBOX_DEFAULT
	release
	end

	.align 2
CherrygroveMart_Items_Balls:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	pokemartlistend

CherrygroveMart_CooltrainerBalls:
	.string "POKé BALLS are in stock! Now I can\n"
	.string "catch POKéMON!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveMart, translated by tools/ditto/import_crystal_events.py.

CherrygroveMart_MapScripts::
	.byte 0

CherrygroveMart_YoungsterScript::
	msgbox CherrygroveMart_YoungsterText, MSGBOX_NPC
	end

CherrygroveMart_YoungsterText:
	.string "When I was walking in the grass, a bug\n"
	.string "POKéMON poisoned my POKéMON!\p"
	.string "I just kept going, but then my POKéMON\n"
	.string "fainted.\p"
	.string "You should keep an ANTIDOTE with you.$"
@ END ditto:import_crystal_events
