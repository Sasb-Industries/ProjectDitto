@ Hand-written (Project Ditto, Johto area 7): the fake director (0,3), the Rocket boss (16,5), GIOVANNI and
@ the Director's CLEAR BELL. Crystal's boss is the executive (EXECUTIVEM_1); here GIOVANNI answers the call
@ and is the last fight (design.md, "Giovanni at the Radio Tower"), then escapes.
@ VAR_JOHTO_A7_TOWER_SCENE: 0 the impostor waits, 1 the Rocket boss waits, 2 done.
RadioTower5F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RadioTower5F_OnTransition
	.byte 0

RadioTower5F_OnTransition::
	call RadioTower_EventScript_SetObjects
	setflag FLAG_TEMP_11 @ GIOVANNI appears only in his scene
	end

RadioTower5F_EventScript_FakeDirector::
	lockall
	applymovement LOCALID_RADIO_TOWER_5F_DIRECTOR, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_RADIO_TOWER_5F_DIRECTOR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox RadioTower5F_Text_FakeDirectorTextBefore1, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RADIO_TOWER_5F_DIRECTOR, RadioTower5F_Movement_FakeDirector
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	msgbox RadioTower5F_Text_FakeDirectorTextBefore2, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_EXECUTIVEM_3, RadioTower5F_Text_FakeDirectorWinText
	msgbox RadioTower5F_Text_FakeDirectorTextAfter, MSGBOX_DEFAULT
	giveitem ITEM_BASEMENT_KEY
	setflag FLAG_JOHTO_A7_BEAT_FAKE_DIRECTOR
	setvar VAR_JOHTO_A7_TOWER_SCENE, 1
	fadedefaultbgm
	releaseall
	end

RadioTower5F_EventScript_RocketBoss::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, RadioTower5F_Movement_PlayerTwoStepsLeft
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement LOCALID_RADIO_TOWER_5F_ARCHER, Common_Movement_FaceRight
	waitmovement 0
	@ A player who lost to GIOVANNI has already beaten the executive.
	goto_if_defeated TRAINER_JOHTO_EXECUTIVEM_1, RadioTower5F_EventScript_Giovanni
	msgbox RadioTower5F_Text_RadioTower5FRocketBossBeforeText, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_EXECUTIVEM_1, RadioTower5F_Text_RadioTower5FRocketBossWinText
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
RadioTower5F_EventScript_Giovanni::
	msgbox RadioTower5F_Text_ArcherCalls, MSGBOX_DEFAULT
	closemessage
	setobjectxyperm LOCALID_RADIO_TOWER_5F_GIOVANNI, 12, 0
	clearflag FLAG_TEMP_11
	addobject LOCALID_RADIO_TOWER_5F_GIOVANNI
	applymovement LOCALID_RADIO_TOWER_5F_GIOVANNI, RadioTower5F_Movement_WalksIn
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox RadioTower5F_Text_GiovanniBefore, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_DITTO_GIOVANNI_TOWER, RadioTower5F_Text_GiovanniBeaten
	msgbox RadioTower5F_Text_GiovanniAfter, MSGBOX_DEFAULT
	closemessage
	@ He escapes: the Rockets are gone when the screen comes back.
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_RADIO_TOWER_5F_GIOVANNI
	removeobject LOCALID_RADIO_TOWER_5F_ARCHER
	removeobject LOCALID_RADIO_TOWER_5F_ARIANA
	delay 15
	fadescreen FADE_FROM_BLACK
	setflag FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED
	clearflag FLAG_JOHTO_STORY_ROCKET_TAKEOVER
	setflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_ROCKET_SCOUT
	setflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_ROCKET_TAKEOVER
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER
	clearflag FLAG_JOHTO_HIDE_MAHOGANY_MART_OWNERS
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS
	clearflag FLAG_JOHTO_HIDE_RADIO_TOWER_CIVILIANS_AFTER
	setflag FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_EAST
	setvar VAR_JOHTO_A6_TOWN_SCENE, 1
	setflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SUPER_NERD_BLOCKS_GYM
	clearflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SUPER_NERD_DOES_NOT_BLOCK_GYM
	setvar VAR_JOHTO_A7_TOWER_SCENE, 2
	fadedefaultbgm
	removeobject LOCALID_RADIO_TOWER_5F_DIRECTOR
	setobjectxyperm LOCALID_RADIO_TOWER_5F_DIRECTOR, 12, 0
	addobject LOCALID_RADIO_TOWER_5F_DIRECTOR
	applymovement LOCALID_RADIO_TOWER_5F_DIRECTOR, RadioTower5F_Movement_WalksIn
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox RadioTower5F_Text_RadioTower5FDirectorThankYouText, MSGBOX_DEFAULT
	call RadioTower5F_EventScript_GiveClearBell
	msgbox RadioTower5F_Text_RadioTower5FDirectorDescribeClearBellText, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RADIO_TOWER_5F_DIRECTOR, RadioTower5F_Movement_DirectorWalksOut
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_RADIO_TOWER_5F_DIRECTOR
	@ he has no hide flag, so he comes back when the screen next moves: at his desk, not on the stairs,
	@ which are the only way out of this half of the floor
	setobjectxyperm LOCALID_RADIO_TOWER_5F_DIRECTOR, 3, 6
	releaseall
	end

RadioTower5F_EventScript_GiveClearBell::
	giveitem ITEM_CLEAR_BELL
	goto_if_eq VAR_RESULT, FALSE, RadioTower5F_EventScript_NoBellRoom
	setflag FLAG_JOHTO_STORY_GOT_CLEAR_BELL
RadioTower5F_EventScript_NoBellRoom::
	return

RadioTower5F_Director::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower5F_EventScript_TrueDirector
	msgbox RadioTower5F_Text_FakeDirectorTextAfter, MSGBOX_DEFAULT
	release
	end

RadioTower5F_EventScript_TrueDirector::
	goto_if_set FLAG_JOHTO_STORY_GOT_CLEAR_BELL, RadioTower5F_EventScript_DirectorChat
	msgbox RadioTower5F_Text_RadioTower5FDirectorThankYouText, MSGBOX_DEFAULT
	call RadioTower5F_EventScript_GiveClearBell
	release
	end

RadioTower5F_EventScript_DirectorChat::
	msgbox RadioTower5F_Text_RadioTower5FDirectorText, MSGBOX_DEFAULT
	release
	end

@ The Rocket boss and GIOVANNI only take part in the scene above.
RadioTower5F_ObjectEvent::
	end

RadioTower5F_Giovanni::
	end

RadioTower5F_Movement_FakeDirector:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

RadioTower5F_Movement_PlayerTwoStepsLeft:
	walk_left
	walk_left
	step_end

RadioTower5F_Movement_WalksIn:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

RadioTower5F_Movement_DirectorWalksOut:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

@ Project Ditto: NEW LINE for Sasha's review
RadioTower5F_Text_ArcherCalls:
	.string "How could this be?\p"
	.string "GIOVANNI! Are you listening?\n"
	.string "Come back to us!$"

@ Project Ditto: NEW LINE for Sasha's review
@ Project Ditto: story thread
RadioTower5F_Text_GiovanniBefore:
	.string "GIOVANNI: I heard the call on the\n"
	.string "radio.\p"
	.string "You again. You broke my plans at\n"
	.string "SILPH CO., and now here.\p"
	.string "HOENN's storms? A test, nothing more.\n"
	.string "AQUA and MAGMA paid well for their toys.\p"
	.string "Very well. I will settle this myself.$"

@ Project Ditto: NEW LINE for Sasha's review
RadioTower5F_Text_GiovanniBeaten:
	.string "…Beaten again.$"

@ Project Ditto: NEW LINE for Sasha's review
RadioTower5F_Text_GiovanniAfter:
	.string "GIOVANNI: TEAM ROCKET is not ready.\n"
	.string "Neither am I.\p"
	.string "We will meet again.$"

RadioTower5F_Text_FakeDirectorTextBefore1:
	.string "Y-you! You came to rescue me?$"

RadioTower5F_Text_FakeDirectorTextBefore2:
	.string "Is that what you were expecting?\p"
	.string "Wrong! I'm an imposter!\p"
	.string "I pretended to be the real thing to\n"
	.string "prepare for our takeover.\p"
	.string "Do you want to know where we hid the\n"
	.string "real DIRECTOR?\p"
	.string "Sure, I'll tell you. But only if you can\n"
	.string "beat me!$"

RadioTower5F_Text_FakeDirectorWinText:
	.string "OK, OK. I'll tell you where he is.$"

RadioTower5F_Text_FakeDirectorTextAfter:
	.string "We stashed the real DIRECTOR in the\n"
	.string "UNDERGROUND WAREHOUSE.\p"
	.string "It's at the far end of the\n"
	.string "UNDERGROUND.\p"
	.string "But I doubt you'll get that far.$"

@ Project Ditto: NEW LINE for Sasha's review ("back to lead us")
RadioTower5F_Text_RadioTower5FRocketBossBeforeText:
	.string "Oh? You managed to get this far?\p"
	.string "You must be quite the trainer.\p"
	.string "We intend to take over this RADIO\n"
	.string "STATION and announce our comeback.\p"
	.string "That should bring our boss GIOVANNI\n"
	.string "back to lead us.\p"
	.string "We are going to regain our former glory.\p"
	.string "I won't allow you to interfere with our\n"
	.string "plans.$"

RadioTower5F_Text_RadioTower5FRocketBossWinText:
	.string "No! Forgive me, GIOVANNI!$"

@ Project Ditto: NEW LINE for Sasha's review (second page)
RadioTower5F_Text_RadioTower5FDirectorThankYouText:
	.string "DIRECTOR: {PLAYER}, thank you!\p"
	.string "SILPH CO. in KANTO, and now my tower.\n"
	.string "You make a habit of this!\p"
	.string "Your courageous actions have saved\n"
	.string "POKéMON nationwide.\p"
	.string "I know it's not much, but please take\n"
	.string "this.$"

RadioTower5F_Text_RadioTower5FDirectorDescribeClearBellText:
	.string "There used to be a tower right here in\n"
	.string "GOLDENROD CITY.\p"
	.string "But it was old and creaky.\p"
	.string "So we replaced it with our RADIO TOWER.\p"
	.string "We dug up that bell during\n"
	.string "construction.\p"
	.string "I heard that all sorts of POKéMON lived\n"
	.string "in GOLDENROD in the past.\p"
	.string "Perhaps…\p"
	.string "That bell has some connection to the\n"
	.string "TIN TOWER in ECRUTEAK CITY…\p"
	.string "Ah!\p"
	.string "That reminds me…\p"
	.string "I overheard TEAM ROCKET whispering.\p"
	.string "Apparently, something is going on at\n"
	.string "the TIN TOWER.\p"
	.string "I have no idea what is happening, but\n"
	.string "you might look into it.\p"
	.string "OK, I better go to my OFFICE.$"

RadioTower5F_Text_RadioTower5FDirectorText:
	.string "DIRECTOR: Hello, {PLAYER}!\p"
	.string "You know, I love POKéMON.\p"
	.string "I built this RADIO TOWER so I could\n"
	.string "express my love of POKéMON.\p"
	.string "It would be nice if people enjoyed our\n"
	.string "programs.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower5F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RadioTower5FNoop1Scene, SCENE_RADIOTOWER5F_FAKE_DIRECTOR
@ Crystal scene script not ported (story state): RadioTower5FNoop2Scene, SCENE_RADIOTOWER5F_ROCKET_BOSS
@ Crystal scene script not ported (story state): RadioTower5FNoop3Scene, SCENE_RADIOTOWER5F_NOOP
@ Crystal trigger not placed: (0, 3) SCENE_RADIOTOWER5F_FAKE_DIRECTOR -> FakeDirectorScript
@ Crystal trigger not placed: (16, 5) SCENE_RADIOTOWER5F_ROCKET_BOSS -> RadioTower5FRocketBossScript

RadioTower5F_TrainerExecutivef1::
	trainerbattle_single TRAINER_JOHTO_EXECUTIVEF_1, RadioTower5F_Executivef1SeenText, RadioTower5F_Executivef1BeatenText
	msgbox RadioTower5F_Executivef1AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower5F_Ben::
	msgbox RadioTower5F_BenText, MSGBOX_NPC
	end

RadioTower5F_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

RadioTower5F_DirectorsOfficeSign::
	msgbox RadioTower5F_DirectorsOfficeSignText, MSGBOX_SIGN
	end

RadioTower5F_Studio1Sign::
	msgbox RadioTower5F_Studio1SignText, MSGBOX_SIGN
	end

RadioTower5F_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

RadioTower5F_Executivef1SeenText:
	.string "Remember me from the HIDEOUT in\n"
	.string "MAHOGANY TOWN?\p"
	.string "I lost then, but I won't this time.$"

RadioTower5F_Executivef1BeatenText:
	.string "This can't be happening!\p"
	.string "I fought hard, but I still lost…$"

RadioTower5F_Executivef1AfterBattleText:
	.string "{PLAYER}, isn't it?\p"
	.string "A brat like you won't appreciate the\n"
	.string "magnificence of TEAM ROCKET.\p"
	.string "That's too bad. I really admire your\n"
	.string "power.$"

RadioTower5F_BenText:
	.string "BEN: Do you listen to our music?$"

RadioTower5F_DirectorsOfficeSignText:
	.string "5F DIRECTOR'S OFFICE$"

RadioTower5F_Studio1SignText:
	.string "5F STUDIO 1$"
@ END ditto:import_crystal_events
