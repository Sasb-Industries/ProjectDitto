@ Project Ditto: one shop sells each TM (design.md, "TMs"): CURSE and DAZZLING GLEAM are sold here.
EcruteakMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart EcruteakMart_DittoItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
EcruteakMart_DittoItems:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_TM58
	.2byte ITEM_TM22
	.2byte ITEM_TM62
	pokemartlistend

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakMart, translated by tools/ditto/import_crystal_events.py.

EcruteakMart_MapScripts::
	.byte 0

EcruteakMart_SuperNerdScript::
	msgbox EcruteakMart_SuperNerdText, MSGBOX_NPC
	end

EcruteakMart_GrannyScript::
	msgbox EcruteakMart_GrannyText, MSGBOX_NPC
	end

EcruteakMart_SuperNerdText:
	.string "My EEVEE evolved into an ESPEON.\p"
	.string "But my friend's EEVEE turned into an\n"
	.string "UMBREON.\p"
	.string "I wonder why? We both were raising our\n"
	.string "EEVEE in the same way…$"

EcruteakMart_GrannyText:
	.string "If you use REVIVE, a POKéMON that's\n"
	.string "fainted will wake right up.$"
@ END ditto:import_crystal_events
