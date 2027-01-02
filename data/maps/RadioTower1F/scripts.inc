@ Hand-written (Project Ditto, Johto area 7): the Radio Tower before, during and after the Rocket takeover.
@
@ RadioTower_EventScript_SetObjects is called by every tower floor's OnTransition (and by the switch room's
@ and warehouse's, whose Rockets use the same hide flag). It uses the same condition as Goldenrod City's
@ OnTransition (area 3): the takeover is on while FLAG_JOHTO_STORY_ROCKET_TAKEOVER is set and
@ FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED is not.
@   - before: civilians, no Rockets, the black belt stands at the 2F stairs (the upper floors are shut);
@   - takeover (Crystal's RadioTowerRocketsScript): civilians gone, Rockets, the black belt gone;
@   - cleared: civilians back, the other black belt and the civilians Crystal adds afterwards.
RadioTower_EventScript_SetObjects::
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower_EventScript_SetObjectsCleared
	goto_if_set FLAG_JOHTO_STORY_ROCKET_TAKEOVER, RadioTower_EventScript_SetObjectsTakeover
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER
	clearflag FLAG_JOHTO_HIDE_RADIO_TOWER_BLACKBELT_BLOCKS_STAIRS
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_CIVILIANS_AFTER
	return

RadioTower_EventScript_SetObjectsTakeover::
	setflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS
	clearflag FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_BLACKBELT_BLOCKS_STAIRS
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_CIVILIANS_AFTER
	@ Crystal's RadioTowerRocketsScript also ends the merchant scene in Mahogany and clears the man
	@ blocking the way east of it.
	setvar VAR_JOHTO_A6_TOWN_SCENE, 1
	setflag FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_EAST
	return

RadioTower_EventScript_SetObjectsCleared::
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_BLACKBELT_BLOCKS_STAIRS
	clearflag FLAG_JOHTO_HIDE_RADIO_TOWER_CIVILIANS_AFTER
	return

RadioTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RadioTower1F_OnTransition
	.byte 0

RadioTower1F_OnTransition::
	call RadioTower_EventScript_SetObjects
	end

RadioTower1F_ReceptionistScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower1F_EventScript_Welcome
	goto_if_set FLAG_JOHTO_STORY_ROCKET_TAKEOVER, RadioTower1F_EventScript_NoTours
RadioTower1F_EventScript_Welcome::
	msgbox RadioTower1F_Text_RadioTower1FReceptionistWelcomeText, MSGBOX_DEFAULT
	release
	end

RadioTower1F_EventScript_NoTours::
	msgbox RadioTower1F_Text_RadioTower1FReceptionistNoToursText, MSGBOX_DEFAULT
	release
	end

@ Crystal's Lucky Number Show: a number a week (special DittoLuckyNumber), checked against the OT ID
@ numbers in the party and the boxes; a prize once a week. There is no radio, so the number is only text.
RadioTower1F_LuckyNumberManScript::
	lock
	faceplayer
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManAskToPlayText, MSGBOX_DEFAULT
	special DittoLuckyNumber
	goto_if_eq VAR_JOHTO_A7_LUCKY_WEEK, VAR_0x8004, RadioTower1F_EventScript_LuckyComeAgain
	msgbox RadioTower1F_Text_LuckyNumber, MSGBOX_DEFAULT
	closemessage
	@ Crystal: he steps over to the PC to look the numbers up (not if the player stands there).
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	call_if_ne VAR_TEMP_1, 9, RadioTower1F_EventScript_LuckyToPC
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManCheckIfMatchText, MSGBOX_DEFAULT
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManDotDotDotText, MSGBOX_DEFAULT
	closemessage
	call_if_ne VAR_TEMP_1, 9, RadioTower1F_EventScript_LuckyFromPC
	goto_if_eq VAR_RESULT, 1, RadioTower1F_EventScript_LuckyFirst
	goto_if_eq VAR_RESULT, 2, RadioTower1F_EventScript_LuckySecond
	goto_if_eq VAR_RESULT, 3, RadioTower1F_EventScript_LuckyThird
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManNoneOfYourIDNumbersMatchText, MSGBOX_DEFAULT
	release
	end

RadioTower1F_EventScript_LuckyToPC::
	applymovement 5, RadioTower1F_Movement_LuckyToPC
	waitmovement 0
	return

RadioTower1F_EventScript_LuckyFromPC::
	applymovement 5, RadioTower1F_Movement_LuckyFromPC
	waitmovement 0
	return

RadioTower1F_Movement_LuckyToPC:
	walk_right
	face_up
	step_end

RadioTower1F_Movement_LuckyFromPC:
	walk_left
	face_up
	step_end

RadioTower1F_EventScript_LuckyFirst::
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManPerfectMatchText, MSGBOX_DEFAULT
	giveitem ITEM_MASTER_BALL
	goto_if_eq VAR_RESULT, FALSE, RadioTower1F_EventScript_LuckyNoRoom
	goto RadioTower1F_EventScript_LuckyDone

RadioTower1F_EventScript_LuckySecond::
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManOkayMatchText, MSGBOX_DEFAULT
	giveitem ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, RadioTower1F_EventScript_LuckyNoRoom
	goto RadioTower1F_EventScript_LuckyDone

RadioTower1F_EventScript_LuckyThird::
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManWeakMatchText, MSGBOX_DEFAULT
	giveitem ITEM_PP_UP
	goto_if_eq VAR_RESULT, FALSE, RadioTower1F_EventScript_LuckyNoRoom
RadioTower1F_EventScript_LuckyDone::
	copyvar VAR_JOHTO_A7_LUCKY_WEEK, VAR_0x8004
RadioTower1F_EventScript_LuckyComeAgain::
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManComeAgainText, MSGBOX_DEFAULT
	release
	end

RadioTower1F_EventScript_LuckyNoRoom::
	msgbox RadioTower1F_Text_RadioTower1FLuckyNumberManNoRoomForYourPrizeText, MSGBOX_DEFAULT
	release
	end

@ Crystal: a five-question quiz for the RADIO CARD. The POKeGEAR and radio are dropped (design.md), so the
@ woman only talks.
RadioTower1F_RadioCardWomanScript::
	msgbox RadioTower1F_Text_RadioCardWoman, MSGBOX_NPC
	end

RadioTower1F_Text_LuckyNumber:
	.string "This week's ID number is {STR_VAR_1}.$"

@ Project Ditto: NEW LINE for Sasha's review
RadioTower1F_Text_RadioCardWoman:
	.string "Sorry, our radio quiz is over.\p"
	.string "DJ MARY broadcasts from the fourth\n"
	.string "floor. She's the voice of JOHTO!$"

RadioTower1F_Text_RadioTower1FReceptionistWelcomeText:
	.string "Welcome!$"

RadioTower1F_Text_RadioTower1FReceptionistNoToursText:
	.string "Hello. I'm sorry, but we're not offering\n"
	.string "any tours today.$"

RadioTower1F_Text_RadioTower1FLuckyNumberManAskToPlayText:
	.string "Hi, are you here for the LUCKY NUMBER\n"
	.string "SHOW?\p"
	.string "Want me to check the ID numbers of your\n"
	.string "POKéMON?\p"
	.string "If you get lucky, you win a prize.$"

RadioTower1F_Text_RadioTower1FLuckyNumberManCheckIfMatchText:
	.string "Let's see if you have a match.$"

RadioTower1F_Text_RadioTower1FLuckyNumberManDotDotDotText:
	.string "…… ……$"

RadioTower1F_Text_RadioTower1FLuckyNumberManNoneOfYourIDNumbersMatchText:
	.string "Nope, none of your ID numbers match.$"

RadioTower1F_Text_RadioTower1FLuckyNumberManPerfectMatchText:
	.string "Wow! You have a perfect match of all\n"
	.string "five numbers!\p"
	.string "We have a grand prize winner!\p"
	.string "You have won a MASTER BALL!$"

RadioTower1F_Text_RadioTower1FLuckyNumberManOkayMatchText:
	.string "Hey! You've matched the last three\n"
	.string "numbers!\p"
	.string "You've won second prize, an EXP. SHARE!$"

RadioTower1F_Text_RadioTower1FLuckyNumberManWeakMatchText:
	.string "Ooh, you've matched the last two\n"
	.string "numbers.\p"
	.string "You've won third prize, a PP UP.$"

RadioTower1F_Text_RadioTower1FLuckyNumberManComeAgainText:
	.string "Please come back next week for the\n"
	.string "next LUCKY NUMBER.$"

RadioTower1F_Text_RadioTower1FLuckyNumberManNoRoomForYourPrizeText:
	.string "You've got no room for your prize.\p"
	.string "Make room and come back right away.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower1F, translated by tools/ditto/import_crystal_events.py.

RadioTower1F_LassScript::
	msgbox RadioTower1F_LassText, MSGBOX_NPC
	end

RadioTower1F_YoungsterScript::
	msgbox RadioTower1F_YoungsterText, MSGBOX_NPC
	end

RadioTower1F_TrainerGruntM3::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_3, RadioTower1F_GruntM3SeenText, RadioTower1F_GruntM3BeatenText
	msgbox RadioTower1F_GruntM3AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower1F_Directory::
	msgbox RadioTower1F_DirectoryText, MSGBOX_SIGN
	end

RadioTower1F_LuckyChannelSign::
	msgbox RadioTower1F_LuckyChannelSignText, MSGBOX_SIGN
	end

RadioTower1F_LassText:
	.string "BEN is a fabulous DJ.\p"
	.string "His sweet voice makes me melt!$"

RadioTower1F_YoungsterText:
	.string "I love MARY, from POKéMON TALK.\p"
	.string "I only know what she sounds like,\n"
	.string "though.$"

RadioTower1F_GruntM3SeenText:
	.string "We've finally taken over the RADIO\n"
	.string "TOWER!\p"
	.string "Now everyone will get to experience the\n"
	.string "true terror of TEAM ROCKET!\p"
	.string "We'll show you how scary we are!$"

RadioTower1F_GruntM3BeatenText:
	.string "Too strong! We must watch you…$"

RadioTower1F_GruntM3AfterBattleText:
	.string "You're too strong.\p"
	.string "Our plan could be ruined. I must warn\n"
	.string "the others…$"

RadioTower1F_DirectoryText:
	.string "1F RECEPTION 2F SALES\n"
	.string "3F PERSONNEL 4F PRODUCTION\p"
	.string "5F DIRECTOR'S OFFICE$"

RadioTower1F_LuckyChannelSignText:
	.string "LUCKY CHANNEL!\n"
	.string "Win with POKéMON ID numbers!\p"
	.string "Trade your POKéMON to collect\n"
	.string "different ID numbers!$"
@ END ditto:import_crystal_events
