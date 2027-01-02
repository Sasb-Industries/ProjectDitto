@ Hand-written (Project Ditto, Johto area 3): Goldenrod Dept. Store's rooftop. Crystal's bargain sale is on
@ Sundays here (it was started by a phone call, and there is no phone): on Sundays the sale clerk and
@ the shoppers stand there and the two doll-collectors are gone; on other days the reverse. Not ported:
@ the cheaper sale prices (the stock sells at the normal price) and the boxes and booth drawn on the rooftop.
GoldenrodDeptStoreRoof_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodDeptStoreRoof_OnTransition
	.byte 0

GoldenrodDeptStoreRoof_OnTransition:
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_SUNDAY, GoldenrodDeptStoreRoof_OnTransition_SaleOn
	setflag FLAG_JOHTO_HIDE_GOLDENROD_SALE_OFF
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_SALE_ON
	end

GoldenrodDeptStoreRoof_OnTransition_SaleOn:
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_SALE_OFF
	setflag FLAG_JOHTO_HIDE_GOLDENROD_SALE_ON
	end

GoldenrodDeptStoreRoof_ClerkScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStoreRoof_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodDeptStoreRoof_Items:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_PROTEIN
	pokemartlistend

GoldenrodDeptStoreRoof_FisherScript::
	lock
	faceplayer
	msgbox GoldenrodDeptStoreRoof_Text_FisherCollects, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceUp
	waitmovement 0
	release
	end

GoldenrodDeptStoreRoof_SuperNerdScript::
	lock
	msgbox GoldenrodDeptStoreRoof_Text_NerdOhWow, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceUp
	waitmovement 0
	msgbox GoldenrodDeptStoreRoof_Text_NerdQuit, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceRight
	waitmovement 0
	release
	end

GoldenrodDeptStoreRoof_Text_FisherCollects:
	.string "Pardon? Who says an adult can't get\n"
	.string "into this?\p"
	.string "I'm going to be back every day to\n"
	.string "collect all the dolls!$"

GoldenrodDeptStoreRoof_Text_NerdOhWow:
	.string "Oh, wow!$"

GoldenrodDeptStoreRoof_Text_NerdQuit:
	.string "Will you quit bothering me?$"

GoldenrodDeptStoreRoof_TeacherScript::
	msgbox GoldenrodDeptStoreRoof_Text_Teacher, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodDeptStoreRoof_Text_Teacher:
	.string "Oh, everything is so cheap!\p"
	.string "I bought so much, my BAG's crammed!$"

GoldenrodDeptStoreRoof_Binoculars1::
	msgbox GoldenrodDeptStoreRoof_Text_Binoculars1, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodDeptStoreRoof_Text_Binoculars1:
	.string "These binoculars let me see far away.\n"
	.string "Is that NEW BARK TOWN over there?\p"
	.string "That's where we lived before HOENN.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStoreRoof, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodDeptStoreRoofCheckSaleChangeBlockCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodDeptStoreRoofCheckSaleChangeClerkCallback

GoldenrodDeptStoreRoof_PokefanFScript::
	msgbox GoldenrodDeptStoreRoof_PokefanFText, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_TwinScript::
	msgbox GoldenrodDeptStoreRoof_TwinText, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_PokefanMScript::
	msgbox GoldenrodDeptStoreRoof_PokefanMText, MSGBOX_NPC
	end

GoldenrodDeptStoreRoof_BugCatcherScript::
	msgbox GoldenrodDeptStoreRoof_BugCatcherText, MSGBOX_NPC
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
	.string "I sometimes come up to the rooftop to\n"
	.string "take a break from shopping.$"

GoldenrodDeptStoreRoof_TwinText:
	.string "They have bargain sales here every so\n"
	.string "often.$"

GoldenrodDeptStoreRoof_PokefanMText:
	.string "There's something I really want, but I\n"
	.string "don't have the necessary cash…\p"
	.string "Maybe I'll sell off the BERRIES I've\n"
	.string "collected…$"

GoldenrodDeptStoreRoof_BugCatcherText:
	.string "My POKéMON always get paralyzed or\n"
	.string "poisoned when the chips are down…\p"
	.string "So I came to buy some FULL HEAL.\p"
	.string "I wonder if there's any left?$"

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
