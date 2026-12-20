GoldenrodDeptStore5F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore5F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodDeptStore5FCheckIfSundayCallback

@ Project Ditto placeholder: needs hand script (shop: pokemart MARTTYPE_STANDARD; Crystal GoldenrodDeptStore5FClerkScript)
GoldenrodDeptStore5F_ClerkScript::
	end

GoldenrodDeptStore5F_LassScript::
	msgbox GoldenrodDeptStore5F_LassText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (in-game trade: trade NPC_TRADE_MIKE; Crystal Mike)
GoldenrodDeptStore5F_Mike::
	end

GoldenrodDeptStore5F_PokefanMScript::
	msgbox GoldenrodDeptStore5F_PokefanMText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special GameboyCheck; Crystal Carrie)
GoldenrodDeptStore5F_Carrie::
	msgbox GoldenrodDeptStore5F_CarrieMysteryGiftExplanationText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special GetFirstPokemonHappiness; Crystal GoldenrodDeptStore5FReceptionistScript)
GoldenrodDeptStore5F_ReceptionistScript::
	msgbox GoldenrodDeptStore5F_ReceptionistOhYourMonDotDotDotText_Placeholder, MSGBOX_NPC
	end

GoldenrodDeptStore5F_Directory::
	msgbox GoldenrodDeptStore5F_DirectoryText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (standard script ElevatorButtonScript; Crystal GoldenrodDeptStore5FElevatorButton)
GoldenrodDeptStore5F_ElevatorButton::
	end

GoldenrodDeptStore5F_LassText:
	.string "On Sundays, a lady comes to check out\n"
	.string "POKéMON.\p"
	.string "She even gives away TMs!$"

GoldenrodDeptStore5F_PokefanMText:
	.string "You can't rename a POKéMON you get in a\n"
	.string "trade.\p"
	.string "The name is a re-flection of the\p"
	.string "original trainer's feelings for it.$"

GoldenrodDeptStore5F_CarrieMysteryGiftExplanationText_Placeholder:
	.string "MYSTERY GIFT.$"

GoldenrodDeptStore5F_ReceptionistOhYourMonDotDotDotText_Placeholder:
	.string "Hello. Oh, your POKéMON…$"

GoldenrodDeptStore5F_DirectoryText:
	.string "Customize Your POKéMON\p"
	.string "5F TM CORNER$"
@ END ditto:import_crystal_events
