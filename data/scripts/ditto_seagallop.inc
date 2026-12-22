@ Project Ditto: the Seagallop ferry to the Sevii Islands. FireRed's ferry scene (src/seagallop.c) is
@ not ported: the screen fades and the player steps off at the destination. Stops 4-7 are offered only
@ once the Indigo league is beaten (FLAG_DITTO_INDIGO_CLEARED). Departures from FireRed: VERMILION is
@ offered from the islands before the 1-3 quest is over (the way back must always work), and FireRed's
@ Rainbow Pass is not needed for islands 4-7.
@
@ DittoSeagallop_Choose: VAR_0x8004 = where the player is (SEAGALLOP_* below). Returns the chosen stop in
@ VAR_0x8006, or DITTO_SEA_NONE when cancelled. DittoSeagallop_Go sails there.

	.set DITTO_SEA_VERMILION, 0
	.set DITTO_SEA_ONE, 1
	.set DITTO_SEA_TWO, 2
	.set DITTO_SEA_THREE, 3
	.set DITTO_SEA_FOUR, 4
	.set DITTO_SEA_FIVE, 5
	.set DITTO_SEA_SIX, 6
	.set DITTO_SEA_SEVEN, 7
	.set DITTO_SEA_CINNABAR, 8
	.set DITTO_SEA_NONE, 255

DittoSeagallop_Choose::
	setvar VAR_0x8006, DITTO_SEA_NONE
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, DittoSeagallop_PageOne
	switch VAR_0x8004
	case DITTO_SEA_VERMILION, DittoSeagallop_FromVermilion
	case DITTO_SEA_ONE, DittoSeagallop_FromOne
	case DITTO_SEA_TWO, DittoSeagallop_FromTwo
	case DITTO_SEA_THREE, DittoSeagallop_FromThree
	goto DittoSeagallop_PageOne
	end

DittoSeagallop_FromVermilion::
	multichoice 19, 5, MULTI_DITTO_SEA_123, FALSE
	switch VAR_RESULT
	case 0, DittoSeagallop_PickOne
	case 1, DittoSeagallop_PickTwo
	case 2, DittoSeagallop_PickThree
	return

DittoSeagallop_FromOne::
	multichoice 17, 5, MULTI_DITTO_SEA_V23, FALSE
	switch VAR_RESULT
	case 0, DittoSeagallop_PickVermilion
	case 1, DittoSeagallop_PickTwo
	case 2, DittoSeagallop_PickThree
	return

DittoSeagallop_FromTwo::
	multichoice 17, 5, MULTI_DITTO_SEA_V13, FALSE
	switch VAR_RESULT
	case 0, DittoSeagallop_PickVermilion
	case 1, DittoSeagallop_PickOne
	case 2, DittoSeagallop_PickThree
	return

DittoSeagallop_FromThree::
	multichoice 17, 5, MULTI_DITTO_SEA_V12, FALSE
	switch VAR_RESULT
	case 0, DittoSeagallop_PickVermilion
	case 1, DittoSeagallop_PickOne
	case 2, DittoSeagallop_PickTwo
	return

DittoSeagallop_PageOne::
	multichoice 17, 0, MULTI_DITTO_SEA_ALL_MORE, FALSE
	switch VAR_RESULT
	case 0, DittoSeagallop_PickVermilion
	case 1, DittoSeagallop_PickOne
	case 2, DittoSeagallop_PickTwo
	case 3, DittoSeagallop_PickThree
	case 4, DittoSeagallop_PageTwo
	return

DittoSeagallop_PageTwo::
	multichoice 17, 0, MULTI_DITTO_SEA_4567, FALSE
	switch VAR_RESULT
	case 0, DittoSeagallop_PickFour
	case 1, DittoSeagallop_PickFive
	case 2, DittoSeagallop_PickSix
	case 3, DittoSeagallop_PickSeven
	case 4, DittoSeagallop_PageOne
	return

DittoSeagallop_PickVermilion::
	setvar VAR_0x8006, DITTO_SEA_VERMILION
	return
DittoSeagallop_PickOne::
	setvar VAR_0x8006, DITTO_SEA_ONE
	return
DittoSeagallop_PickTwo::
	setvar VAR_0x8006, DITTO_SEA_TWO
	return
DittoSeagallop_PickThree::
	setvar VAR_0x8006, DITTO_SEA_THREE
	return
DittoSeagallop_PickFour::
	setvar VAR_0x8006, DITTO_SEA_FOUR
	return
DittoSeagallop_PickFive::
	setvar VAR_0x8006, DITTO_SEA_FIVE
	return
DittoSeagallop_PickSix::
	setvar VAR_0x8006, DITTO_SEA_SIX
	return
DittoSeagallop_PickSeven::
	setvar VAR_0x8006, DITTO_SEA_SEVEN
	return

@ Announces the SEAGALLOP (FireRed's numbers) and sails to VAR_0x8006. Does not return.
DittoSeagallop_Go::
	setvar VAR_0x8005, 6
	goto_if_eq VAR_0x8004, DITTO_SEA_VERMILION, DittoSeagallop_NumberSeven
	goto_if_eq VAR_0x8006, DITTO_SEA_VERMILION, DittoSeagallop_NumberSeven
	goto_if_gt VAR_0x8004, DITTO_SEA_THREE, DittoSeagallop_Announce
	goto_if_gt VAR_0x8006, DITTO_SEA_THREE, DittoSeagallop_Announce
	setvar VAR_0x8005, 2
	goto DittoSeagallop_Announce
	end

DittoSeagallop_NumberSeven::
	setvar VAR_0x8005, 7
	goto DittoSeagallop_Announce
	end

DittoSeagallop_Announce::
	buffernumberstring STR_VAR_1, VAR_0x8005
	msgbox DittoSeagallop_Text_AllAboard
	closemessage
	goto DittoSeagallop_Sail
	end

@ Sails to VAR_0x8006 with no announcement.
DittoSeagallop_Sail::
	delay 20
	fadescreen FADE_TO_BLACK
	playse SE_SHIP
	delay 60
	switch VAR_0x8006
	case DITTO_SEA_VERMILION, DittoSeagallop_ToVermilion
	case DITTO_SEA_ONE, DittoSeagallop_ToOne
	case DITTO_SEA_TWO, DittoSeagallop_ToTwo
	case DITTO_SEA_THREE, DittoSeagallop_ToThree
	case DITTO_SEA_FOUR, DittoSeagallop_ToFour
	case DITTO_SEA_FIVE, DittoSeagallop_ToFive
	case DITTO_SEA_SIX, DittoSeagallop_ToSix
	case DITTO_SEA_SEVEN, DittoSeagallop_ToSeven
	case DITTO_SEA_CINNABAR, DittoSeagallop_ToCinnabar
	releaseall
	end

DittoSeagallop_ToVermilion::
	warpsilent MAP_VERMILION_CITY, 23, 32
	goto DittoSeagallop_Arrive
DittoSeagallop_ToOne::
	warpsilent MAP_ONE_ISLAND_HARBOR, 8, 5
	goto DittoSeagallop_Arrive
DittoSeagallop_ToTwo::
	warpsilent MAP_TWO_ISLAND_HARBOR, 8, 5
	goto DittoSeagallop_Arrive
DittoSeagallop_ToThree::
	warpsilent MAP_THREE_ISLAND_HARBOR, 8, 5
	goto DittoSeagallop_Arrive
DittoSeagallop_ToFour::
	warpsilent MAP_FOUR_ISLAND_HARBOR, 8, 5
	goto DittoSeagallop_Arrive
DittoSeagallop_ToFive::
	warpsilent MAP_FIVE_ISLAND_HARBOR, 8, 5
	goto DittoSeagallop_Arrive
DittoSeagallop_ToSix::
	warpsilent MAP_SIX_ISLAND_HARBOR, 8, 5
	goto DittoSeagallop_Arrive
DittoSeagallop_ToSeven::
	warpsilent MAP_SEVEN_ISLAND_HARBOR, 8, 5
	goto DittoSeagallop_Arrive
DittoSeagallop_ToCinnabar::
	warpsilent MAP_CINNABAR_ISLAND, 21, 7
	goto DittoSeagallop_Arrive

DittoSeagallop_Arrive::
	waitstate
	releaseall
	end

@ An island harbor's sailor. VAR_0x8004 = that island.
DittoSeagallop_Sailor::
	lock
	faceplayer
	message DittoSeagallop_Text_WhereTo
	waitmessage
	call DittoSeagallop_Choose
	goto_if_eq VAR_0x8006, DITTO_SEA_NONE, DittoSeagallop_Cancelled
	goto_if_eq VAR_0x8006, VAR_0x8004, DittoSeagallop_Cancelled
	goto DittoSeagallop_Go
	end

DittoSeagallop_Cancelled::
	release
	end

DittoSeagallop_Text_WhereTo:
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"

DittoSeagallop_Text_AllAboard:
	.string "Okay!\p"
	.string "All aboard SEAGALLOP\n"
	.string "HI-SPEED {STR_VAR_1}!$"
