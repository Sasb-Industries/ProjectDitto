@ Project Ditto: the badge each field move needs (FIELD_MOVE_BADGE_*) is set in
@ include/constants/ditto_field_moves.h.

@ Interact with cuttable tree
EventScript_CutTree::
	lockall
	goto_if_unset FIELD_MOVE_BADGE_CUT, EventScript_CheckTreeCantCut
	checkpartymove MOVE_CUT
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CheckTreeCantCut
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_CUT
	msgbox Text_WantToCut, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_CancelCut
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_CUT_ON_TREE
	waitstate
	goto EventScript_CutTreeDown
	end

@ Use cut from party menu
EventScript_UseCut::
	lockall
	dofieldeffect FLDEFF_USE_CUT_ON_TREE
	waitstate
	goto EventScript_CutTreeDown
	end

EventScript_CutTreeDown::
	applywaitmovement VAR_LAST_TALKED, Movement_CutTreeDown
	special DittoRememberClearedObstacle @ Project Ditto
	removeobject VAR_LAST_TALKED
	releaseall
	end

Movement_CutTreeDown:
	cut_tree
	step_end

EventScript_CheckTreeCantCut::
	msgbox Text_CantCut, MSGBOX_DEFAULT
	releaseall
	end

EventScript_CancelCut::
	closemessage
	releaseall
	end

Text_WantToCut:
	.string "This tree looks like it can be\n"
	.string "CUT down!\p"
	.string "Would you like to CUT it?$"

Text_MonUsedFieldMove:
	.string "{STR_VAR_1} used {STR_VAR_2}!$"

Text_CantCut:
	.string "This tree looks like it can be\n"
	.string "CUT down!$"

@ Interact with smashable rock
EventScript_RockSmash::
	lockall
	goto_if_unset FIELD_MOVE_BADGE_ROCK_SMASH, EventScript_CantSmashRock
	checkpartymove MOVE_ROCK_SMASH
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantSmashRock
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_ROCK_SMASH
	msgbox Text_WantToSmash, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_CancelSmash
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_ROCK_SMASH
	waitstate
	goto EventScript_SmashRock
	end

@ Use rock smash from party menu
EventScript_UseRockSmash::
	lockall
	dofieldeffect FLDEFF_USE_ROCK_SMASH
	waitstate
	goto EventScript_SmashRock
	end

EventScript_SmashRock::
	applywaitmovement VAR_LAST_TALKED, Movement_SmashRock
	special DittoRememberClearedObstacle @ Project Ditto
	removeobject VAR_LAST_TALKED
	specialvar VAR_RESULT, TryUpdateRusturfTunnelState
	goto_if_eq VAR_RESULT, TRUE, EventScript_EndSmash
	special RockSmashWildEncounter
	goto_if_eq VAR_RESULT, FALSE, EventScript_EndSmash
	waitstate
	releaseall
	end

EventScript_EndSmash::
	releaseall
	end

Movement_SmashRock:
	rock_smash_break
	step_end

EventScript_CantSmashRock::
	msgbox Text_CantSmash, MSGBOX_DEFAULT
	releaseall
	end

EventScript_CancelSmash::
	closemessage
	releaseall
	end

Text_WantToSmash:
	.string "This rock appears to be breakable.\n"
	.string "Would you like to use ROCK SMASH?$"

Text_CantSmash:
	.string "It's a rugged rock, but a POKéMON\n"
	.string "may be able to smash it.$"

EventScript_StrengthBoulder::
	lockall
	goto_if_unset FIELD_MOVE_BADGE_STRENGTH, EventScript_CantStrength
	goto_if_set FLAG_SYS_USE_STRENGTH, EventScript_CheckActivatedBoulder
	checkpartymove MOVE_STRENGTH
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantStrength
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToStrength, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_CancelStrength
	closemessage
	dofieldeffect FLDEFF_USE_STRENGTH
	waitstate
	goto EventScript_ActivateStrength
	end

EventScript_UseStrength::
	lockall
	dofieldeffect FLDEFF_USE_STRENGTH
	waitstate
	goto EventScript_ActivateStrength
	end

EventScript_ActivateStrength::
	setflag FLAG_SYS_USE_STRENGTH
	msgbox Text_MonUsedStrength, MSGBOX_DEFAULT
	releaseall
	end

EventScript_CantStrength::
	msgbox Text_CantStrength, MSGBOX_DEFAULT
	releaseall
	end

EventScript_CheckActivatedBoulder::
	msgbox Text_StrengthActivated, MSGBOX_DEFAULT
	releaseall
	end

EventScript_CancelStrength::
	closemessage
	releaseall
	end

Text_WantToStrength:
	.string "It's a big boulder, but a POKéMON\n"
	.string "may be able to push it aside.\p"
	.string "Would you like to use STRENGTH?$"

Text_MonUsedStrength:
	.string "{STR_VAR_1} used STRENGTH!\p"
	.string "{STR_VAR_1}'s STRENGTH made it\n"
	.string "possible to move boulders around!$"

Text_CantStrength:
	.string "It's a big boulder, but a POKéMON\n"
	.string "may be able to push it aside.$"

Text_StrengthActivated:
	.string "STRENGTH made it possible to move\n"
	.string "boulders around.$"

EventScript_UseWaterfall::
	lockall
	checkpartymove MOVE_WATERFALL
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantWaterfall
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToWaterfall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndWaterfall
	msgbox Text_MonUsedWaterfall, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_WATERFALL
	goto EventScript_EndWaterfall

EventScript_CannotUseWaterfall::
	lockall

EventScript_CantWaterfall::
	msgbox Text_CantWaterfall, MSGBOX_DEFAULT

EventScript_EndWaterfall::
	releaseall
	end

Text_CantWaterfall:
	.string "A wall of water is crashing down with\n"
	.string "a mighty roar.\p"
	.string "A POKéMON may be able to climb it.$"

@ Project Ditto: hints for Surf and Dive when the player lacks the means.
EventScript_CannotUseSurf::
	lockall
	msgbox Text_CantSurf, MSGBOX_DEFAULT
	releaseall
	end

Text_CantSurf:
	.string "The water is a deep blue.\p"
	.string "A POKéMON may be able to carry you\n"
	.string "across it.$"

EventScript_CannotUseDive::
	lockall
	goto EventScript_CantDive

Text_WantToWaterfall:
	.string "It's a large waterfall.\n"
	.string "Would you like to use WATERFALL?$"

Text_MonUsedWaterfall:
	.string "{STR_VAR_1} used WATERFALL.$"

EventScript_UseDive::
	lockall
	checkpartymove MOVE_DIVE
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantDive
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	setfieldeffectargument 1, 1
	msgbox Text_WantToDive, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndDive
	msgbox Text_MonUsedDive, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_DIVE
	goto EventScript_EndDive
	end

EventScript_CantDive::
	msgbox Text_CantDive, MSGBOX_DEFAULT
	releaseall
	end

EventScript_EndDive::
	releaseall
	end

EventScript_UseDiveUnderwater::
	lockall
	checkpartymove MOVE_DIVE
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantSurface
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	setfieldeffectargument 1, 1
	msgbox Text_WantToSurface, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndSurface
	msgbox Text_MonUsedDive, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_DIVE
	goto EventScript_EndSurface
	end

EventScript_CantSurface::
	lockall
	msgbox Text_CantSurface, MSGBOX_DEFAULT
	goto EventScript_EndSurface
	end

EventScript_EndSurface::
	releaseall
	end

Text_CantDive:
	.string "The sea is deep here. A POKéMON\n"
	.string "may be able to go underwater.$"

Text_WantToDive:
	.string "The sea is deep here.\n"
	.string "Would you like to use DIVE?$"

Text_MonUsedDive:
	.string "{STR_VAR_1} used DIVE.$"

Text_CantSurface:
	.string "Light is filtering down from above.\n"
	.string "A POKéMON may be able to surface.$"

Text_WantToSurface:
	.string "Light is filtering down from above.\n"
	.string "Would you like to use DIVE?$"

EventScript_FailSweetScent::
	msgbox Text_FailSweetScent, MSGBOX_SIGN
	end

Text_FailSweetScent:
	.string "Looks like there's nothing here…$"

@ Project Ditto: HM09 Whirlpool. Needs HM09 in the bag, its badge, and a party Pokemon that knows or can learn it.
EventScript_Whirlpool::
	lockall
	special DittoFindWhirlpoolUser
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantWhirlpool
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToWhirlpool, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndWhirlpool
	msgbox Text_MonUsedWhirlpool, MSGBOX_DEFAULT
	closemessage
	special DittoStartFieldMoveShowMon
	waitstate
	special DittoClearWhirlpool
	goto EventScript_EndWhirlpool

@ Whirlpool chosen from the party menu
EventScript_UseWhirlpool::
	lockall
	special DittoStartFieldMoveShowMon
	waitstate
	special DittoClearWhirlpool
	goto EventScript_EndWhirlpool

EventScript_CantWhirlpool::
	msgbox Text_CantWhirlpool, MSGBOX_DEFAULT

EventScript_EndWhirlpool::
	releaseall
	end

Text_CantWhirlpool:
	.string "It's a vicious whirlpool!\n"
	.string "A POKéMON may be able to pass it.$"

Text_WantToWhirlpool:
	.string "It's a vicious whirlpool!\n"
	.string "Would you like to use WHIRLPOOL?$"

Text_MonUsedWhirlpool:
	.string "{STR_VAR_1} used WHIRLPOOL!$"

@ Project Ditto: Headbutt trees (Johto). Needs a party Pokemon that knows Headbutt.
EventScript_HeadbuttTree::
	lockall
	checkpartymove MOVE_HEADBUTT
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_HeadbuttNoMon
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToHeadbutt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_HeadbuttEnd
	msgbox Text_MonDidHeadbutt, MSGBOX_DEFAULT
	closemessage
	special DittoStartFieldMoveShowMon
	waitstate
	playse SE_M_HEADBUTT
	waitse
	special DittoHeadbuttTree
	goto_if_eq VAR_RESULT, FALSE, EventScript_HeadbuttNothing
	dowildbattle
	releaseall
	end

EventScript_HeadbuttNothing::
	msgbox Text_HeadbuttNothing, MSGBOX_DEFAULT
	goto EventScript_HeadbuttEnd

EventScript_HeadbuttNoMon::
	msgbox Text_HeadbuttNoMon, MSGBOX_DEFAULT

EventScript_HeadbuttEnd::
	releaseall
	end

Text_HeadbuttNoMon:
	.string "A POKéMON could be living in this\n"
	.string "tree. A HEADBUTT might shake it out.$"

Text_WantToHeadbutt:
	.string "A POKéMON could be in this tree.\n"
	.string "Would you like to use HEADBUTT?$"

Text_MonDidHeadbutt:
	.string "{STR_VAR_1} did a HEADBUTT!$"

Text_HeadbuttNothing:
	.string "Nope. Nothing...$"

@ Project Ditto: HM10 Rock Climb. Runs when the player presses A facing a climbable wall
@ (MB_ROCK_CLIMB_WALL, or an entry in src/data/ditto_rock_climb_spots.h).
@ Needs HM10 in the bag, its badge, and a party Pokemon that knows or can learn it.
EventScript_RockClimb::
	lockall
	special DittoFindRockClimbUser
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantRockClimb
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToRockClimb, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndRockClimb
	msgbox Text_MonUsedRockClimb, MSGBOX_DEFAULT
	closemessage
	goto EventScript_DoRockClimb

@ Rock Climb chosen from the party menu
EventScript_UseRockClimb::
	lockall

EventScript_DoRockClimb::
	special DittoStartFieldMoveShowMon
	waitstate
	special DittoStartRockClimb
	waitstate
	goto EventScript_EndRockClimb

EventScript_CantRockClimb::
	msgbox Text_CantRockClimb, MSGBOX_DEFAULT

EventScript_EndRockClimb::
	releaseall
	end

Text_CantRockClimb:
	.string "The wall is very rocky…\n"
	.string "A POKéMON may be able to climb it.$"

Text_WantToRockClimb:
	.string "The wall is very rocky…\n"
	.string "Would you like to use ROCK CLIMB?$"

Text_MonUsedRockClimb:
	.string "{STR_VAR_1} used ROCK CLIMB!$"

@ Project Ditto: HM11 Dig between soft-ground spots. Runs when the player presses A while
@ standing on or facing a spot listed in src/data/ditto_dig_spots.h.
@ Needs HM11 in the bag, its badge, and a party Pokemon that knows or can learn Dig.
EventScript_DigSpot::
	lockall
	special DittoFindDigSpotUser
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantDigSpot
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToDigSpot, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndDigSpot
	msgbox Text_MonUsedDig, MSGBOX_DEFAULT
	closemessage
	special DittoPrepareDigSpotWarp
	dofieldeffect FLDEFF_USE_DIG
	goto EventScript_EndDigSpot

EventScript_CantDigSpot::
	msgbox Text_CantDigSpot, MSGBOX_DEFAULT

EventScript_EndDigSpot::
	releaseall
	end

Text_CantDigSpot:
	.string "The ground here is soft.\n"
	.string "A POKéMON may be able to DIG through.$"

Text_WantToDigSpot:
	.string "The ground here is soft.\n"
	.string "Would you like to use DIG?$"

Text_MonUsedDig:
	.string "{STR_VAR_1} used DIG!$"
