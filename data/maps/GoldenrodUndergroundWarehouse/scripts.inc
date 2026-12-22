@ Hand-written (Project Ditto, Johto area 7): the real Director and the CARD KEY. Entering resets the switch
@ room's shutters (Crystal's NEWMAP callback).
GoldenrodUndergroundWarehouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodUndergroundWarehouse_OnTransition
	.byte 0

GoldenrodUndergroundWarehouse_OnTransition::
	call GoldenrodUnderground_EventScript_ResetSwitches
	call RadioTower_EventScript_SetObjects
	end

GoldenrodUndergroundWarehouse_DirectorScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A7_GOT_CARD_KEY, GoldenrodUndergroundWarehouse_EventScript_After
	msgbox GoldenrodUndergroundWarehouse_Text_DirectorIntroText, MSGBOX_DEFAULT
	giveitem ITEM_CARD_KEY
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUndergroundWarehouse_EventScript_NoRoom
	setflag FLAG_JOHTO_A7_GOT_CARD_KEY
	msgbox GoldenrodUndergroundWarehouse_Text_DirectorCardKeyText, MSGBOX_DEFAULT
GoldenrodUndergroundWarehouse_EventScript_After::
	msgbox GoldenrodUndergroundWarehouse_Text_DirectorAfterText, MSGBOX_DEFAULT
GoldenrodUndergroundWarehouse_EventScript_NoRoom::
	release
	end

GoldenrodUndergroundWarehouse_Text_DirectorIntroText:
	.string "DIRECTOR: Who? What? You came to\n"
	.string "rescue me?\p"
	.string "Thank you!\p"
	.string "The RADIO TOWER!\p"
	.string "What's happening there?\p"
	.string "Taken over by TEAM ROCKET?\p"
	.string "Here. Take this CARD KEY.$"

GoldenrodUndergroundWarehouse_Text_DirectorCardKeyText:
	.string "DIRECTOR: Use that to open the\n"
	.string "shutters on 3F.$"

GoldenrodUndergroundWarehouse_Text_DirectorAfterText:
	.string "I'm begging you to help.\p"
	.string "There's no telling what they'll do if\n"
	.string "they control the transmitter.\p"
	.string "They may even be able to control\n"
	.string "POKéMON using a special signal!\p"
	.string "You're the only one I can call on.\p"
	.string "Please save the RADIO TOWER…\p"
	.string "And all the POKé MON nationwide!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUndergroundWarehouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodUndergroundWarehouseResetSwitchesCallback

GoldenrodUndergroundWarehouse_TrainerGruntM24::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_24, GoldenrodUndergroundWarehouse_GruntM24SeenText, GoldenrodUndergroundWarehouse_GruntM24BeatenText
	msgbox GoldenrodUndergroundWarehouse_GruntM24AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundWarehouse_TrainerGruntM14::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_14, GoldenrodUndergroundWarehouse_GruntM14SeenText, GoldenrodUndergroundWarehouse_GruntM14BeatenText
	msgbox GoldenrodUndergroundWarehouse_GruntM14AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundWarehouse_TrainerGruntM15::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_15, GoldenrodUndergroundWarehouse_GruntM15SeenText, GoldenrodUndergroundWarehouse_GruntM15BeatenText
	msgbox GoldenrodUndergroundWarehouse_GruntM15AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundWarehouse_MaxEther::
	finditem ITEM_MAX_ETHER
	end

GoldenrodUndergroundWarehouse_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

GoldenrodUndergroundWarehouse_GruntM24SeenText:
	.string "How did you get this far?\p"
	.string "I guess it can't be helped. I'll dispose\n"
	.string "of you.$"

GoldenrodUndergroundWarehouse_GruntM24BeatenText:
	.string "I got disposed of…$"

GoldenrodUndergroundWarehouse_GruntM24AfterBattleText:
	.string "TEAM ROCKET will keep going, waiting for\n"
	.string "the return of GIOVANNI.\p"
	.string "We'll do whatever it takes.$"

GoldenrodUndergroundWarehouse_GruntM14SeenText:
	.string "You're not going any farther!\p"
	.string "I don't show mercy to my enemies, not\n"
	.string "even brats!$"

GoldenrodUndergroundWarehouse_GruntM14BeatenText:
	.string "Blast it!$"

GoldenrodUndergroundWarehouse_GruntM14AfterBattleText:
	.string "I lost…\p"
	.string "Please forgive me, GIOVANNI!$"

GoldenrodUndergroundWarehouse_GruntM15SeenText:
	.string "Hyuck-hyuck-hyuck! I remember you!\p"
	.string "You got me good at our hideout!$"

GoldenrodUndergroundWarehouse_GruntM15BeatenText:
	.string "Hyuck-hyuck-hyuck! So, that's how?$"

GoldenrodUndergroundWarehouse_GruntM15AfterBattleText:
	.string "Hyuck-hyuck-hyuck! That was a blast!\n"
	.string "I'll remember you!$"
@ END ditto:import_crystal_events
