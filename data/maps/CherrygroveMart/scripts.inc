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

@ Project Ditto: NEW LINE for Sasha's review
CherrygroveMart_CooltrainerBalls:
	.string "ULTRA BALLS are in stock! Now nothing\n"
	.string "will get away from me!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal's youngster teaches the ANTIDOTE)
CherrygroveMart_YoungsterScript::
	msgbox CherrygroveMart_Text_Youngster, MSGBOX_NPC
	end

CherrygroveMart_Text_Youngster:
	.string "I once walked home from VIOLET with a\n"
	.string "poisoned POKéMON. Never again!\p"
	.string "Now I don't leave town without a\n"
	.string "FULL HEAL.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveMart, translated by tools/ditto/import_crystal_events.py.

CherrygroveMart_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
