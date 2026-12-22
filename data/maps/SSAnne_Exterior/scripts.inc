@ Project Ditto: after the CAPTAIN's gift (VAR_KANTO_STORY_VERMILION_SCENE 1) the S.S. ANNE sails as
@ soon as the player steps back onto the pier (FireRed's SSAnne_Exterior_OnFrame). The ship slides
@ off with DoSSAnneDepartureCutscene (src/ditto_ss_anne.c), then the player is put back in
@ Vermilion City at the foot of the pier.
SSAnne_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SSAnne_Exterior_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SSAnne_Exterior_OnFrame
	.byte 0

@ Project Ditto: the gangplank's doors lead nowhere once the ship has sailed.
SSAnne_Exterior_OnLoad:
	call_if_ge VAR_KANTO_STORY_VERMILION_SCENE, 2, SSAnne_Exterior_EventScript_ShutGangplank
	end

SSAnne_Exterior_EventScript_ShutGangplank::
	setmetatile 32, 14, 737, TRUE
	setmetatile 33, 15, 800, TRUE
	return

SSAnne_Exterior_OnFrame:
	map_script_2 VAR_KANTO_STORY_VERMILION_SCENE, 1, SSAnne_Exterior_ExitSSAnne
	.2byte 0

SSAnne_Exterior_ExitSSAnne::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_le VAR_0x8005, 6, SSAnne_Exterior_WalkDown
	call_if_ge VAR_0x8005, 7, SSAnne_Exterior_WalkInPlaceDown
	fadenewbgm MUS_RG_SURF
	delay 50
	setvar VAR_0x8004, LOCALID_SS_ANNE
	callnative DoSSAnneDepartureCutscene
	waitstate
	removeobject LOCALID_SS_ANNE
	applymovement OBJ_EVENT_ID_PLAYER, SSAnne_Exterior_Movement_Exit
	waitmovement 0
	setvar VAR_KANTO_STORY_VERMILION_SCENE, 2
	setvar VAR_KANTO_STORY_VERMILION_TICKET, 0
	warp MAP_VERMILION_CITY, 23, 34
	waitstate
	releaseall
	end

SSAnne_Exterior_WalkDown::
	applymovement OBJ_EVENT_ID_PLAYER, SSAnne_Exterior_Movement_WalkDown
	waitmovement 0
	return

SSAnne_Exterior_WalkInPlaceDown::
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

SSAnne_Exterior_Movement_Exit:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SSAnne_Exterior_Movement_WalkDown:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

SSAnne_Exterior_EventScript_MewObject::
	end


@ Project Ditto: Mew, glimpsed once, then gone.
SSAnne_Exterior_EventScript_MewGlimpse::
	lockall
	goto_if_set FLAG_DITTO_MEW_SEEN_KANTO, DittoMew_EventScript_NoGlimpse
	@ By the truck, or on the far side of the player if they are already there.
	getplayerxy VAR_0x8004, VAR_0x8005
	setvar VAR_0x8005, 2
	goto_if_ge VAR_0x8004, 53, SSAnne_Exterior_EventScript_MewWest
	setvar VAR_0x8004, 54
SSAnne_Exterior_EventScript_MewShow::
	setvar VAR_0x8006, LOCALID_DITTO_MEW_KANTO
	call DittoMew_EventScript_Glimpse
	setflag FLAG_DITTO_MEW_SEEN_KANTO
	goto DittoMew_EventScript_NoGlimpse
	end

SSAnne_Exterior_EventScript_MewWest::
	setvar VAR_0x8004, 49
	goto SSAnne_Exterior_EventScript_MewShow
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_Exterior, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SSAnne_Exterior_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE SSAnne_Exterior_OnFrame
@ END ditto:import_frlg_events
