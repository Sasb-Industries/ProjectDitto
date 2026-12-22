@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4). The map script
@ also tells the hideout elevator which floor the player came from (VAR_DEPT_STORE_FLOOR).
@ The barrier opens when both door grunts are beaten; one grunt drops the LIFT KEY;
@ beating GIOVANNI leaves the SILPH SCOPE, clears Celadon's Rockets and sets
@ FLAG_KANTO_STORY_HIDEOUT_CLEARED. Metatile ids are FireRed's.
.equ ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, VAR_TEMP_1

RocketHideout_B4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RocketHideout_B4F_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, RocketHideout_B4F_OnLoad
	.byte 0

RocketHideout_B4F_OnTransition::
	setvar VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_B4F
	end

RocketHideout_B4F_OnLoad::
	setvar ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 0
	call_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_16, RocketHideout_B4F_EventScript_CountGruntDefeated
	call_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_17, RocketHideout_B4F_EventScript_CountGruntDefeated
	call_if_ne ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 2, RocketHideout_B4F_EventScript_SetBarrier
	end

RocketHideout_B4F_EventScript_CountGruntDefeated::
	addvar ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 1
	return

RocketHideout_B4F_EventScript_Giovanni::
	lock
	faceplayer
	message RocketHideout_B4F_Text_GiovanniIntro
	waitmessage
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	waitbuttonpress
	trainerbattle_no_intro TRAINER_KANTO_BOSS_GIOVANNI, RocketHideout_B4F_Text_GiovanniDefeat
	msgbox RocketHideout_B4F_Text_GiovanniPostBattle, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	closemessage
	removeobject LOCALID_HIDEOUT_GIOVANNI
	clearflag FLAG_KANTO_HIDE_SILPH_SCOPE
	addobject LOCALID_SILPH_SCOPE
	setflag FLAG_KANTO_HIDE_CELADON_ROCKETS
	setflag FLAG_KANTO_STORY_HIDEOUT_CLEARED
	fadescreen FADE_FROM_BLACK
	release
	end

RocketHideout_B4F_EventScript_SilphScope::
	lock
	faceplayer
	removeobject LOCALID_SILPH_SCOPE
	giveitem ITEM_SILPH_SCOPE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	release
	end

RocketHideout_B4F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_18, RocketHideout_B4F_Text_Grunt1Intro, RocketHideout_B4F_Text_Grunt1Defeat, RocketHideout_B4F_EventScript_DefeatedGrunt1
	msgbox RocketHideout_B4F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

RocketHideout_B4F_EventScript_DefeatedGrunt1::
	msgbox RocketHideout_B4F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	clearflag FLAG_KANTO_HIDE_LIFT_KEY
	addobject LOCALID_LIFT_KEY
	release
	end

RocketHideout_B4F_EventScript_LiftKey::
	lock
	faceplayer
	setflag FLAG_KANTO_CAN_USE_ROCKET_HIDEOUT_LIFT
	removeobject LOCALID_LIFT_KEY
	giveitem ITEM_LIFT_KEY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	release
	end

RocketHideout_B4F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_16, RocketHideout_B4F_Text_Grunt2Intro, RocketHideout_B4F_Text_Grunt2Defeat, RocketHideout_B4F_EventScript_DefeatedGrunt2
	msgbox RocketHideout_B4F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B4F_EventScript_DefeatedGrunt2::
	setvar ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 0
	call_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_16, RocketHideout_B4F_EventScript_CountGruntDefeated
	call_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_17, RocketHideout_B4F_EventScript_CountGruntDefeated
	call_if_eq ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 2, RocketHideout_B4F_EventScript_RemoveBarrier
	call_if_eq ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 2, RocketHideout_B4F_EventScript_DrawMapForBarrierRemoval
	release
	end

RocketHideout_B4F_EventScript_Grunt3::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_17, RocketHideout_B4F_Text_Grunt3Intro, RocketHideout_B4F_Text_Grunt3Defeat, RocketHideout_B4F_EventScript_DefeatedGrunt3
	msgbox RocketHideout_B4F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B4F_EventScript_DefeatedGrunt3::
	setvar ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 0
	call_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_16, RocketHideout_B4F_EventScript_CountGruntDefeated
	call_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_17, RocketHideout_B4F_EventScript_CountGruntDefeated
	call_if_eq ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 2, RocketHideout_B4F_EventScript_RemoveBarrier
	call_if_eq ROCKET_HIDEOUT_B4F_DOOR_GRUNTS_DEFEATED, 2, RocketHideout_B4F_EventScript_DrawMapForBarrierRemoval
	release
	end

RocketHideout_B4F_EventScript_DrawMapForBarrierRemoval::
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	return

RocketHideout_B4F_EventScript_SetBarrier::
	setmetatile 17, 12, 0x2CE, 1  @ FireRed METATILE_SilphCo_HideoutBarrier_TopLeft_Floor
	setmetatile 18, 12, 0x2CF, 1  @ FireRed METATILE_SilphCo_HideoutBarrier_TopRight_Floor
	setmetatile 17, 13, 0x2D6, 1  @ FireRed METATILE_SilphCo_HideoutBarrier_BottomLeft
	setmetatile 18, 13, 0x2D7, 1  @ FireRed METATILE_SilphCo_HideoutBarrier_BottomRight
	setmetatile 17, 14, 0x282, 0  @ FireRed METATILE_SilphCo_HideoutFloor_ShadeFull
	setmetatile 18, 14, 0x282, 0  @ FireRed METATILE_SilphCo_HideoutFloor_ShadeFull
	return

RocketHideout_B4F_EventScript_RemoveBarrier::
	setmetatile 17, 12, 0x282, 0  @ FireRed METATILE_SilphCo_HideoutFloor_ShadeFull
	setmetatile 18, 12, 0x281, 0  @ FireRed METATILE_SilphCo_HideoutFloor
	setmetatile 17, 13, 0x282, 0  @ FireRed METATILE_SilphCo_HideoutFloor_ShadeFull
	setmetatile 18, 13, 0x281, 0  @ FireRed METATILE_SilphCo_HideoutFloor
	setmetatile 17, 14, 0x282, 0  @ FireRed METATILE_SilphCo_HideoutFloor_ShadeFull
	setmetatile 18, 14, 0x281, 0  @ FireRed METATILE_SilphCo_HideoutFloor
	return

RocketHideout_B4F_Text_GiovanniDefeat:
	.string "WHAT!\n"
	.string "This can't be!$"

RocketHideout_B4F_Text_GiovanniIntro:
	.string "So! I must say, I am impressed you\n"
	.string "got here.\p"
	.string "TEAM ROCKET captures POKéMON from\n"
	.string "around the world.\p"
	.string "They're important tools for keeping\n"
	.string "our criminal enterprise going.\p"
	.string "I am the leader, GIOVANNI!\p"
	.string "For your insolence, you will feel a\n"
	.string "world of pain!$"

RocketHideout_B4F_Text_GiovanniPostBattle:
	.string "I see that you raise POKéMON with\n"
	.string "utmost care.\p"
	.string "A child like you would never\n"
	.string "understand what I hope to achieve.\p"
	.string "I shall step aside this time!\p"
	.string "I hope we meet again…$"

RocketHideout_B4F_Text_Grunt1Defeat:
	.string "No!$"

RocketHideout_B4F_Text_Grunt1Intro:
	.string "The elevator doesn't work?\n"
	.string "Who has the LIFT KEY?$"

RocketHideout_B4F_Text_Grunt1PostBattle:
	.string "Oh, no!\n"
	.string "I dropped the LIFT KEY!$"

RocketHideout_B4F_Text_Grunt2Defeat:
	.string "Burned again!$"

RocketHideout_B4F_Text_Grunt2Intro:
	.string "I know you!\n"
	.string "You ruined our plans at MT. MOON!$"

RocketHideout_B4F_Text_Grunt2PostBattle:
	.string "Do you have something against TEAM\n"
	.string "ROCKET?$"

RocketHideout_B4F_Text_Grunt3Defeat:
	.string "Ayaya!$"

RocketHideout_B4F_Text_Grunt3Intro:
	.string "How can you not see the beauty of\n"
	.string "our evil?$"

RocketHideout_B4F_Text_Grunt3PostBattle:
	.string "BOSS!\n"
	.string "I'm sorry I failed you!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for RocketHideout_B4F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD RocketHideout_B4F_OnLoad

RocketHideout_B4F_EventScript_ItemTM49::
	finditem ITEM_TM49
	end

RocketHideout_B4F_EventScript_ItemMaxEther::
	finditem ITEM_MAX_ETHER
	end

RocketHideout_B4F_EventScript_ItemCalcium::
	finditem ITEM_CALCIUM
	end
@ END ditto:import_frlg_events
