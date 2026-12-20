GoldenrodDeptStoreRoof_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStoreRoof, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback

@ Project Ditto placeholder: needs hand script (shop: MARTTYPE_ROOFTOP 0; Crystal GoldenrodDeptStoreRoofClerkScript)
GoldenrodDeptStoreRoof_ClerkScript::
	end

GoldenrodDeptStoreRoof_PokefanFScript::
	msgbox GoldenrodDeptStoreRoof_PokefanFText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodDeptStoreRoofFisherScript)
GoldenrodDeptStoreRoof_FisherScript::
	msgbox GoldenrodDeptStoreRoof_FisherText_Placeholder, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_TwinScript::
	msgbox GoldenrodDeptStoreRoof_TwinText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodDeptStoreRoofSuperNerdScript)
GoldenrodDeptStoreRoof_SuperNerdScript::
	msgbox GoldenrodDeptStoreRoof_SuperNerdOhWowText_Placeholder, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_PokefanMScript::
	msgbox GoldenrodDeptStoreRoof_PokefanMText, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_TeacherScript::
	msgbox GoldenrodDeptStoreRoof_TeacherText, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_BugCatcherScript::
	msgbox GoldenrodDeptStoreRoof_BugCatcherText, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_Binoculars1::
	msgbox GoldenrodDeptStoreRoof_Binoculars1Text, MSGBOX_SIGN
	end

GoldenrodDeptStoreRoof_Binoculars2::
	msgbox GoldenrodDeptStoreRoof_Binoculars2Text, MSGBOX_SIGN
	end

GoldenrodDeptStoreRoof_Binoculars3::
	msgbox GoldenrodDeptStoreRoof_Binoculars3Text, MSGBOX_SIGN
	end

GoldenrodDeptStoreRoof_PokeDollVendingMachine::
	msgbox GoldenrodDeptStoreRoof_PokeDollVendingMachineText, MSGBOX_SIGN
	end

GoldenrodDeptStoreRoof_PokefanFText:
	.string "Whew, I'm tired.\p"
	.string "I sometimes come up to the rooftop\p"
	.string "to take a break from shopping.$"

GoldenrodDeptStoreRoof_FisherText_Placeholder:
	.string "Pardon? Who says an adult can't get\n"
	.string "into this?$"

GoldenrodDeptStoreRoof_TwinText:
	.string "They have bargain sales here every so\n"
	.string "often.$"

GoldenrodDeptStoreRoof_SuperNerdOhWowText_Placeholder:
	.string "Oh, wow!$"

GoldenrodDeptStoreRoof_PokefanMText:
	.string "There's something I really want, but\p"
	.string "I don't have the necessary cash…\p"
	.string "Maybe I'll sell off the BERRIES I've\n"
	.string "collected…$"

GoldenrodDeptStoreRoof_TeacherText:
	.string "Oh, everything is so cheap!\p"
	.string "I bought so much, my PACK's crammed!$"

GoldenrodDeptStoreRoof_BugCatcherText:
	.string "My POKéMON always get paralyzed or\p"
	.string "poisoned when the chips are down…\p"
	.string "So I came to buy some FULL HEAL.\p"
	.string "I wonder if there's any left?$"

GoldenrodDeptStoreRoof_Binoculars1Text:
	.string "These binoculars let me see far\p"
	.string "away. Maybe I can see my own house.\p"
	.string "Is it the one with the green roof?$"

GoldenrodDeptStoreRoof_Binoculars2Text:
	.string "Hey! Some trainers are battling on the\n"
	.string "road!\p"
	.string "A POKéMON fired a flurry of leaves!\p"
	.string "That makes me feel like battling right\n"
	.string "now!$"

GoldenrodDeptStoreRoof_Binoculars3Text:
	.string "A FISHER caught a lot of MAGIKARP…\p"
	.string "They're SPLASHing at the same time!\p"
	.string "Look at the water going everywhere!$"

GoldenrodDeptStoreRoof_PokeDollVendingMachineText:
	.string "A vending machine for POKéMON dolls?\p"
	.string "Insert money, then turn the crank…\p"
	.string "But it's almost empty…$"
@ END ditto:import_crystal_events
