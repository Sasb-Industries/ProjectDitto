@ Project Ditto: Route 22's early rival battle, hand-scripted from FireRed (kanto_scripting.md, area 1).
@ It plays once, after the Pokédex upgrade (VAR_KANTO_OAKS_LAB_SCENE 6 -> 7). FireRed's late
@ rival battle (eight badges) is not part of area 1 and is left out.

Route22_EventScript_EarlyRivalTriggerTop::
	lockall
	setvar VAR_TEMP_1, 0
	goto Route22_EventScript_EarlyRival
	end

Route22_EventScript_EarlyRivalTriggerMid::
	lockall
	setvar VAR_TEMP_1, 1
	setobjectxyperm LOCALID_ROUTE22_RIVAL, 25, 5
	goto Route22_EventScript_EarlyRival
	end

Route22_EventScript_EarlyRivalTriggerBottom::
	lockall
	setvar VAR_TEMP_1, 2
	setobjectxyperm LOCALID_ROUTE22_RIVAL, 25, 5
	goto Route22_EventScript_EarlyRival
	end

Route22_EventScript_EarlyRival::
	playbgm MUS_RG_ENCOUNTER_RIVAL, 0
	clearflag FLAG_KANTO_HIDE_ROUTE_22_RIVAL
	addobject LOCALID_ROUTE22_RIVAL
	call_if_eq VAR_TEMP_1, 0, Route22_EventScript_EarlyRivalApproach
	call_if_eq VAR_TEMP_1, 1, Route22_EventScript_EarlyRivalApproach
	call_if_eq VAR_TEMP_1, 2, Route22_EventScript_EarlyRivalApproachBottom
	delay 6
	msgbox Route22_Text_EarlyRivalIntro
	@ The rival holds the starter strong against the player's (VAR_KANTO_STARTER).
	call_if_eq VAR_KANTO_STARTER, KANTO_STARTER_BULBASAUR, Route22_EventScript_EarlyRivalCharmander
	call_if_eq VAR_KANTO_STARTER, KANTO_STARTER_SQUIRTLE, Route22_EventScript_EarlyRivalBulbasaur
	call_if_eq VAR_KANTO_STARTER, KANTO_STARTER_CHARMANDER, Route22_EventScript_EarlyRivalSquirtle
	msgbox Route22_Text_EarlyRivalPostBattle
	closemessage
	delay 10
	playbgm MUS_RG_RIVAL_EXIT, 0
	call_if_eq VAR_TEMP_1, 0, Route22_EventScript_EarlyRivalExit
	call_if_eq VAR_TEMP_1, 1, Route22_EventScript_EarlyRivalExit
	call_if_eq VAR_TEMP_1, 2, Route22_EventScript_EarlyRivalExitBottom
	fadedefaultbgm
	removeobject LOCALID_ROUTE22_RIVAL
	setvar VAR_KANTO_OAKS_LAB_SCENE, 7
	releaseall
	end

Route22_EventScript_EarlyRivalApproach::
	applymovement LOCALID_ROUTE22_RIVAL, Route22_Movement_RivalApproach
	waitmovement 0
	return

Route22_EventScript_EarlyRivalApproachBottom::
	applymovement LOCALID_ROUTE22_RIVAL, Route22_Movement_RivalApproachBottom
	applymovement LOCALID_PLAYER, Route22_Movement_PlayerFaceRival
	waitmovement 0
	return

@ As in FireRed (trainerbattle_earlyrival, flags 0): the rival says his win line, then a loss whites out.
Route22_EventScript_EarlyRivalSquirtle::
	trainerbattle_earlyrival TRAINER_KANTO_RIVAL_ROUTE22_EARLY_SQUIRTLE, 0, Route22_Text_EarlyRivalDefeat, PalletTown_ProfessorOaksLab_Text_RivalVictory
	return

Route22_EventScript_EarlyRivalBulbasaur::
	trainerbattle_earlyrival TRAINER_KANTO_RIVAL_ROUTE22_EARLY_BULBASAUR, 0, Route22_Text_EarlyRivalDefeat, PalletTown_ProfessorOaksLab_Text_RivalVictory
	return

Route22_EventScript_EarlyRivalCharmander::
	trainerbattle_earlyrival TRAINER_KANTO_RIVAL_ROUTE22_EARLY_CHARMANDER, 0, Route22_Text_EarlyRivalDefeat, PalletTown_ProfessorOaksLab_Text_RivalVictory
	return

Route22_EventScript_EarlyRivalExit::
	applymovement LOCALID_ROUTE22_RIVAL, Route22_Movement_EarlyRivalExit
	waitmovement 0
	return

Route22_EventScript_EarlyRivalExitBottom::
	applymovement LOCALID_ROUTE22_RIVAL, Route22_Movement_EarlyRivalExitBottom
	waitmovement 0
	return

Route22_Movement_EarlyRivalExit:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Route22_Movement_EarlyRivalExitBottom:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Route22_Movement_RivalApproach:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

Route22_Movement_RivalApproachBottom:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

Route22_Movement_PlayerFaceRival:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_up
	step_end

Route22_Text_EarlyRivalIntro:
	.string "{KANTO_RIVAL}: Hey! {PLAYER}!\p"
	.string "You're off to the POKéMON LEAGUE?\n"
	.string "Forget about it!\p"
	.string "You don't have any KANTO BADGES,\n"
	.string "do you?\p"
	.string "The guard won't let you through\n"
	.string "without them.\p"
	.string "By the way, did your POKéMON get\n"
	.string "any stronger?$"

Route22_Text_EarlyRivalDefeat:
	.string "Awww!\n"
	.string "You just lucked out!$"

Route22_Text_EarlyRivalPostBattle:
	.string "I heard the POKéMON LEAGUE is\n"
	.string "crawling with tough TRAINERS.\p"
	.string "I have to figure out how to get\n"
	.string "past them.\p"
	.string "You should quit dawdling and get a\n"
	.string "move on!$"

@ Project Ditto: the late Route 22 rival battle (the Kanto return), from FireRed. VAR_KANTO_ROUTE22_LATE
@ is 1 once GIOVANNI is beaten in VIRIDIAN, 2 after this battle. The triggers are the early battle's tiles.
Route22_EventScript_LateRivalTriggerTop::
	lockall
	setvar VAR_TEMP_1, 0
	goto Route22_EventScript_LateRival

Route22_EventScript_LateRivalTriggerMid::
	lockall
	setvar VAR_TEMP_1, 1
	setobjectxyperm LOCALID_ROUTE22_RIVAL, 25, 5
	goto Route22_EventScript_LateRival

Route22_EventScript_LateRivalTriggerBottom::
	lockall
	setvar VAR_TEMP_1, 2
	setobjectxyperm LOCALID_ROUTE22_RIVAL, 25, 5
	goto Route22_EventScript_LateRival

Route22_EventScript_LateRival::
	playbgm MUS_RG_ENCOUNTER_RIVAL, 0
	clearflag FLAG_KANTO_HIDE_ROUTE_22_RIVAL
	addobject LOCALID_ROUTE22_RIVAL
	call_if_eq VAR_TEMP_1, 0, Route22_EventScript_EarlyRivalApproach
	call_if_eq VAR_TEMP_1, 1, Route22_EventScript_EarlyRivalApproach
	call_if_eq VAR_TEMP_1, 2, Route22_EventScript_EarlyRivalApproachBottom
	delay 6
	msgbox Route22_Text_LateRivalIntro
	call_if_eq VAR_KANTO_STARTER, KANTO_STARTER_BULBASAUR, Route22_EventScript_LateRivalCharmander
	call_if_eq VAR_KANTO_STARTER, KANTO_STARTER_SQUIRTLE, Route22_EventScript_LateRivalBulbasaur
	call_if_eq VAR_KANTO_STARTER, KANTO_STARTER_CHARMANDER, Route22_EventScript_LateRivalSquirtle
	msgbox Route22_Text_LateRivalPostBattle
	closemessage
	delay 10
	playbgm MUS_RG_RIVAL_EXIT, 0
	applymovement LOCALID_ROUTE22_RIVAL, Route22_Movement_LateRivalExit
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_ROUTE22_RIVAL
	setflag FLAG_KANTO_HIDE_ROUTE_22_RIVAL
	setvar VAR_KANTO_ROUTE22_LATE, 2
	releaseall
	end

Route22_EventScript_LateRivalSquirtle::
	trainerbattle_no_intro TRAINER_KANTO_RIVAL_ROUTE22_LATE_SQUIRTLE, Route22_Text_LateRivalDefeat
	return

Route22_EventScript_LateRivalBulbasaur::
	trainerbattle_no_intro TRAINER_KANTO_RIVAL_ROUTE22_LATE_BULBASAUR, Route22_Text_LateRivalDefeat
	return

Route22_EventScript_LateRivalCharmander::
	trainerbattle_no_intro TRAINER_KANTO_RIVAL_ROUTE22_LATE_CHARMANDER, Route22_Text_LateRivalDefeat
	return

Route22_Movement_LateRivalExit:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

Route22_Text_LateRivalIntro:
	.string "{KANTO_RIVAL}: What? {PLAYER}!\n"
	.string "What a surprise to see you here!\p"
	.string "So you're going to the POKéMON\n"
	.string "LEAGUE?\p"
	.string "You collected all the BADGES, too?\n"
	.string "That's cool!\p"
	.string "Then I'll whip you, {PLAYER}, as a\n"
	.string "warm-up for the POKéMON LEAGUE!\p"
	.string "Come on!$"

Route22_Text_LateRivalDefeat:
	.string "What!?\p"
	.string "I was just careless, you!$"

Route22_Text_LateRivalPostBattle:
	.string "That loosened me up.\n"
	.string "I'm ready for the POKéMON LEAGUE!\p"
	.string "{PLAYER}, you need more practice.\p"
	.string "But hey, you know that!\n"
	.string "I'm out of here. Smell ya!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route22, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (33, 4) VAR_MAP_SCENE_ROUTE22 == 1 -> Route22_EventScript_EarlyRivalTriggerTop
@ FireRed trigger not placed: (33, 5) VAR_MAP_SCENE_ROUTE22 == 1 -> Route22_EventScript_EarlyRivalTriggerMid
@ FireRed trigger not placed: (33, 6) VAR_MAP_SCENE_ROUTE22 == 1 -> Route22_EventScript_EarlyRivalTriggerBottom
@ FireRed trigger not placed: (33, 4) VAR_MAP_SCENE_ROUTE22 == 3 -> Route22_EventScript_LateRivalTriggerTop
@ FireRed trigger not placed: (33, 5) VAR_MAP_SCENE_ROUTE22 == 3 -> Route22_EventScript_LateRivalTriggerMid
@ FireRed trigger not placed: (33, 6) VAR_MAP_SCENE_ROUTE22 == 3 -> Route22_EventScript_LateRivalTriggerBottom

Route22_MapScripts::
	.byte 0

Route22_EventScript_LeagueGateSign::
	msgbox Route22_Text_LeagueGateSign, MSGBOX_SIGN
	end

Route22_Text_LeagueGateSign:
	.string "POKéMON LEAGUE\n"
	.string "Front Gate$"
@ END ditto:import_frlg_events
