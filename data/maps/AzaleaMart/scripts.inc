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

AzaleaMart_CooltrainerMScript::
	msgbox AzaleaMart_Text_Cooltrainer, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
AzaleaMart_Text_Cooltrainer:
	.string "There's no plain POKé BALL on these\n"
	.string "shelves. Just GREAT and ULTRA BALLS.\p"
	.string "I still wish KURT would make me some of\n"
	.string "his custom BALLS.$"

AzaleaMart_BugCatcherScript::
	msgbox AzaleaMart_Text_BugCatcher, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
AzaleaMart_Text_BugCatcher:
	.string "KURT's BALLS can beat anything here, if\n"
	.string "you pick the right one.\p"
	.string "A FAST BALL is great on a quick\n"
	.string "POKéMON.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaMart, translated by tools/ditto/import_crystal_events.py.

AzaleaMart_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
