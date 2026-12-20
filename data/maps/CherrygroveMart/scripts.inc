CherrygroveMart_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveMart, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (shop: pokemart MARTTYPE_STANDARD; Crystal CherrygroveMartClerkScript)
CherrygroveMart_ClerkScript::
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal CherrygroveMartCooltrainerMScript)
CherrygroveMart_CooltrainerMScript::
	msgbox CherrygroveMart_CooltrainerMText_Placeholder, MSGBOX_NPC
	end

CherrygroveMart_YoungsterScript::
	msgbox CherrygroveMart_YoungsterText, MSGBOX_NPC
	end

CherrygroveMart_CooltrainerMText_Placeholder:
	.string "They're fresh out of POKé BALLS!$"

CherrygroveMart_YoungsterText:
	.string "When I was walking in the grass, a\p"
	.string "bug POKéMON poi-soned my POKéMON!\p"
	.string "I just kept going, but then my POKéMON\n"
	.string "fainted.\p"
	.string "You should keep an ANTIDOTE with you.$"
@ END ditto:import_crystal_events
