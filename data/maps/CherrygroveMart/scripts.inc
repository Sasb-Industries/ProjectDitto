@ Project Ditto: Crystal's two stocks, switched by the same event: POKE BALLS go on sale once ELM
@ has the egg (FLAG_JOHTO_A1_GAVE_EGG_TO_ELM).
CherrygroveMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	goto_if_set FLAG_JOHTO_A1_GAVE_EGG_TO_ELM, CherrygroveMart_EventScript_ClerkBalls
	pokemart CherrygroveMart_Items_Plain
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

CherrygroveMart_EventScript_ClerkBalls::
	pokemart CherrygroveMart_Items_Balls
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

CherrygroveMart_CooltrainerMScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GAVE_EGG_TO_ELM, CherrygroveMart_EventScript_CooltrainerBalls
	msgbox CherrygroveMart_CooltrainerNoBalls, MSGBOX_DEFAULT
	release
	end

CherrygroveMart_EventScript_CooltrainerBalls::
	msgbox CherrygroveMart_CooltrainerBalls, MSGBOX_DEFAULT
	release
	end

	.align 2
CherrygroveMart_Items_Plain:
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	pokemartlistend

	.align 2
CherrygroveMart_Items_Balls:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	pokemartlistend

CherrygroveMart_CooltrainerNoBalls:
	.string "They're fresh out of POKé BALLS!\p"
	.string "When will they get more of them?$"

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
