@ Project Ditto: one shop sells each TM (design.md, "TMs").
AzaleaMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart AzaleaMart_DittoItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
AzaleaMart_DittoItems:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	.2byte ITEM_CHARCOAL
	.2byte ITEM_TM19
	.2byte ITEM_TM36
	pokemartlistend

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaMart, translated by tools/ditto/import_crystal_events.py.

AzaleaMart_MapScripts::
	.byte 0

AzaleaMart_CooltrainerMScript::
	msgbox AzaleaMart_CooltrainerMText, MSGBOX_NPC
	end

AzaleaMart_BugCatcherScript::
	msgbox AzaleaMart_BugCatcherText, MSGBOX_NPC
	end

AzaleaMart_CooltrainerMText:
	.string "There's no GREAT BALL here. POKé BALLS\n"
	.string "will have to do.\p"
	.string "I wish KURT would make me some of his\n"
	.string "custom BALLS.$"

AzaleaMart_BugCatcherText:
	.string "A GREAT BALL is better for catching\n"
	.string "POKéMON than a POKé BALL.\p"
	.string "But KURT's might be better sometimes.$"
@ END ditto:import_crystal_events
