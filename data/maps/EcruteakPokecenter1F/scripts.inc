@ Project Ditto: area 4. BILL's TIME CAPSULE scene plays on the first visit (VAR_TEMP_1 keeps the frame script
@ from running again); it sends him home to Goldenrod. The mobile-adapter talker is an ordinary man.
EcruteakPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakPokecenter1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EcruteakPokecenter1F_OnFrame
	.byte 0

EcruteakPokecenter1F_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_ECRUTEAK_CITY
	call_if_set FLAG_JOHTO_STORY_BILL_SCENE_DONE, EcruteakPokecenter1F_SkipBill
	end

EcruteakPokecenter1F_SkipBill:
	setvar VAR_TEMP_1, 1
	return

EcruteakPokecenter1F_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EcruteakPokecenter1F_BillScene
	.2byte 0

EcruteakPokecenter1F_BillScene:
	lockall
	setvar VAR_TEMP_1, 1
	delay 30
	playse SE_EXIT
	clearflag FLAG_JOHTO_HIDE_ECRUTEAK_POKE_CENTER_BILL
	addobject LOCALID_ECRUTEAK_POKECENTER_1F_BILL
	applymovement LOCALID_ECRUTEAK_POKECENTER_1F_BILL, EcruteakPokecenter1F_Movement_BillIn
	waitmovement 0
	applymovement LOCALID_PLAYER, EcruteakPokecenter1F_Movement_PlayerIn
	waitmovement 0
	call EcruteakPokecenter1F_NurseLooks
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 4, EcruteakPokecenter1F_BillStepsRight
	msgbox EcruteakPokecenter1F_Text_Bill1, MSGBOX_DEFAULT
	msgbox EcruteakPokecenter1F_Text_Bill2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	call_if_eq VAR_0x8004, 4, EcruteakPokecenter1F_BillLeavesFromRight
	call_if_ne VAR_0x8004, 4, EcruteakPokecenter1F_BillLeaves
	playse SE_EXIT
	removeobject LOCALID_ECRUTEAK_POKECENTER_1F_BILL
	setflag FLAG_JOHTO_HIDE_ECRUTEAK_POKE_CENTER_BILL
	clearflag FLAG_JOHTO_HIDE_MET_BILL
	setflag FLAG_JOHTO_STORY_BILL_SCENE_DONE
	releaseall
	end

@ the nurse looks round twice at the stranger, as in Crystal
EcruteakPokecenter1F_NurseLooks:
	turnobject LOCALID_ECRUTEAK_POKECENTER_1F_NURSE, DIR_NORTH
	delay 10
	turnobject LOCALID_ECRUTEAK_POKECENTER_1F_NURSE, DIR_SOUTH
	delay 30
	turnobject LOCALID_ECRUTEAK_POKECENTER_1F_NURSE, DIR_NORTH
	delay 10
	turnobject LOCALID_ECRUTEAK_POKECENTER_1F_NURSE, DIR_SOUTH
	delay 20
	return

EcruteakPokecenter1F_BillStepsRight:
	applymovement LOCALID_ECRUTEAK_POKECENTER_1F_BILL, EcruteakPokecenter1F_Movement_BillRight
	waitmovement 0
	return

EcruteakPokecenter1F_BillLeaves:
	applymovement LOCALID_ECRUTEAK_POKECENTER_1F_BILL, EcruteakPokecenter1F_Movement_BillOut
	waitmovement 0
	return

@ From x=4 he leaves by the tile to the player's right, so as not to walk through them.
EcruteakPokecenter1F_BillLeavesFromRight:
	applymovement LOCALID_ECRUTEAK_POKECENTER_1F_BILL, EcruteakPokecenter1F_Movement_BillOutRight
	waitmovement 0
	return

EcruteakPokecenter1F_Movement_BillIn:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

EcruteakPokecenter1F_Movement_PlayerIn:
	walk_up
	walk_up
	walk_up
	step_end

EcruteakPokecenter1F_Movement_BillRight:
	walk_right
	walk_in_place_faster_down
	step_end

EcruteakPokecenter1F_Movement_BillOut:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

EcruteakPokecenter1F_Movement_BillOutRight:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	step_end

EcruteakPokecenter1F_PokefanMScript::
	msgbox EcruteakPokecenter1F_Text_Pokefan, MSGBOX_NPC
	end

EcruteakPokecenter1F_ObjectEvent::
	end

EcruteakPokecenter1F_Text_Pokefan:
	.string "The way the KIMONO GIRLS dance is\n"
	.string "marvelous. Just like the way they use\l"
	.string "their POKéMON.$"

@ Project Ditto: NEW LINE for Sasha's review
EcruteakPokecenter1F_Text_Bill1:
	.string "BILL: {PLAYER}! Of all the people to\n"
	.string "run into way out here!\p"
	.string "You've come a long way since KANTO.$"

@ Project Ditto: NEW LINE for Sasha's review
EcruteakPokecenter1F_Text_Bill2:
	.string "I came out to check over the link\n"
	.string "counter in this POKéMON CENTER.\p"
	.string "It's all shipshape now, so trading\n"
	.string "with friends should go off fine.\p"
	.string "I've got to hurry back to GOLDENROD\n"
	.string "and see my folks.\p"
	.string "Drop by our house there. I might need\n"
	.string "your help with something.\p"
	.string "Buh-bye!$"

@ Project Ditto: stale once the Mahogany base is cleared
EcruteakPokecenter1F_GymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, EcruteakPokecenter1F_GymGuideScript_Cleared
	msgbox EcruteakPokecenter1F_GymGuideText, MSGBOX_DEFAULT
	release
	end

EcruteakPokecenter1F_GymGuideScript_Cleared::
	msgbox EcruteakPokecenter1F_GymGuideText_Cleared, MSGBOX_DEFAULT
	release
	end

EcruteakPokecenter1F_GymGuideText:
	.string "LAKE OF RAGE…\n"
	.string "The appearance of a GYARADOS swarm…\p"
	.string "I smell a conspiracy. I know it!$"

@ Project Ditto: NEW LINE for Sasha's review
EcruteakPokecenter1F_GymGuideText_Cleared:
	.string "The GYARADOS swarm at the LAKE OF RAGE\n"
	.string "is over.\p"
	.string "A conspiracy, just like I said.\n"
	.string "I knew it!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakPokecenter1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): EcruteakPokecenter1FMeetBillScene, SCENE_ECRUTEAKPOKECENTER1F_MEET_BILL
@ Crystal scene script not ported (story state): EcruteakPokecenter1FNoopScene, SCENE_ECRUTEAKPOKECENTER1F_NOOP

EcruteakPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_ECRUTEAK_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

EcruteakPokecenter1F_CooltrainerFScript::
	msgbox EcruteakPokecenter1F_CooltrainerFText, MSGBOX_NPC
	end

EcruteakPokecenter1F_CooltrainerFText:
	.string "MORTY, the GYM LEADER, is soooo cool.\p"
	.string "His POKéMON are really tough too.$"
@ END ditto:import_crystal_events
