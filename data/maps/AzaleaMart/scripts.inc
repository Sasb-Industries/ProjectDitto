@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaMart, translated by tools/ditto/import_crystal_events.py.

AzaleaMart_MapScripts::
	.byte 0

@ Crystal's stock also had FLOWER_MAIL, which this game does not have.
AzaleaMart_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart AzaleaMart_Items_Azalea
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

AzaleaMart_CooltrainerMScript::
	msgbox AzaleaMart_CooltrainerMText, MSGBOX_NPC
	end

AzaleaMart_BugCatcherScript::
	msgbox AzaleaMart_BugCatcherText, MSGBOX_NPC
	end

AzaleaMart_Items_Azalea:
	.align 2
	.2byte ITEM_CHARCOAL
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	pokemartlistend

AzaleaMart_CooltrainerMText:
	.string "There's no GREAT BALL here. POKé\p"
	.string "BALLS will have to do.\p"
	.string "I wish KURT would make me some of his\n"
	.string "custom BALLS.$"

AzaleaMart_BugCatcherText:
	.string "A GREAT BALL is better for catch-ing\n"
	.string "POKéMON than a POKé BALL.\p"
	.string "But KURT's might be better some-times.$"
@ END ditto:import_crystal_events
