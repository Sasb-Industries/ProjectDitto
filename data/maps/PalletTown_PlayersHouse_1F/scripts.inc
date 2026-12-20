@ The player's Kanto home (design.md, "The player's home in Pallet"). FireRed's house, with the
@ player's AUNT in Mom's place (she lives in Pallet and looks after the house). Blacking out in Kanto before using any Kanto POKéMON CENTER
@ wakes the player here: HEAL_LOCATION_PALLET_TOWN_PLAYERS_HOUSE (src/data/heal_locations.json)
@ is set as the respawn on arrival in Kanto (Route21_TidalIsle_OnTransition), puts the player
@ at (8, 5) just south of her, and the on-frame script below has her wake the player with a rest.
@ Lines are new (not FireRed's); Sasha reviews them (design.md).

PalletTown_PlayersHouse_1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalletTown_PlayersHouse_1F_OnFrame
	.byte 0

@ Runs once on each entry (VAR_TEMP_0 is cleared on every map load). Only the whiteout
@ respawn tile, (8, 5), starts the scene; the doors and the stairs land elsewhere.
PalletTown_PlayersHouse_1F_OnFrame:
	map_script_2 VAR_TEMP_0, 0, PalletTown_PlayersHouse_1F_EventScript_CheckWhiteout
	.2byte 0

PalletTown_PlayersHouse_1F_EventScript_CheckWhiteout::
	lockall
	setvar VAR_TEMP_0, 1
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 8, PalletTown_PlayersHouse_1F_EventScript_NotWhiteout
	goto_if_ne VAR_0x8005, 5, PalletTown_PlayersHouse_1F_EventScript_NotWhiteout
	turnobject LOCALID_PLAYER, DIR_NORTH
	turnobject LOCALID_MOM, DIR_SOUTH
	goto PalletTown_PlayersHouse_1F_EventScript_AuntWhiteout
	end

PalletTown_PlayersHouse_1F_EventScript_NotWhiteout::
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_Mom::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_BEAT_RIVAL_IN_OAKS_LAB, PalletTown_PlayersHouse_1F_EventScript_MomHeal
	msgbox PalletTown_PlayersHouse_1F_Text_WelcomeOakLookingForYou
	closemessage
	applymovement LOCALID_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PalletTown_PlayersHouse_1F_EventScript_MomHeal::
	msgbox PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare
	closemessage
	applymovement LOCALID_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

@ The blackout wake-up: the player is put to bed and healed.
PalletTown_PlayersHouse_1F_EventScript_AuntWhiteout::
	msgbox PalletTown_PlayersHouse_1F_Text_WornOutComeRest
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare
	closemessage
	applymovement LOCALID_MOM, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

@ Displays special text if interacted with from side or back (which are normally inaccessible)
PalletTown_PlayersHouse_1F_EventScript_TV::
	lockall
	goto_if_eq VAR_FACING, DIR_NORTH, PalletTown_PlayersHouse_1F_EventScript_TVScreen
	msgbox PalletTown_PlayersHouse_1F_Text_OopsWrongSide
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreen::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenMale
	call_if_eq VAR_RESULT, FEMALE, PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale
	releaseall
	end

PalletTown_PlayersHouse_1F_EventScript_TVScreenMale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad
	return

PalletTown_PlayersHouse_1F_EventScript_TVScreenFemale::
	msgbox PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad
	return

PalletTown_PlayersHouse_1F_Text_WelcomeOakLookingForYou:
	.string "AUNT: {PLAYER}! You came all the\n"
	.string "way from HOENN by sea!\p"
	.string "Welcome to PALLET TOWN. I keep\n"
	.string "this house ready for you.\p"
	.string "Oh, PROF. OAK, next door, was\n"
	.string "looking for you.$"

PalletTown_PlayersHouse_1F_Text_YouShouldTakeQuickRest:
	.string "AUNT: {PLAYER}, you look tired.\n"
	.string "Come, have a little rest.$"

PalletTown_PlayersHouse_1F_Text_WornOutComeRest:
	.string "AUNT: Oh, {PLAYER}! You look\n"
	.string "worn out.\p"
	.string "Come in and have a good rest.$"

PalletTown_PlayersHouse_1F_Text_LookingGreatTakeCare:
	.string "AUNT: There. You and your\n"
	.string "POKéMON look much better.\l"
	.string "Take care out there!$"

PalletTown_PlayersHouse_1F_Text_MovieOnTVFourBoysOnRailroad:
	.string "There's a movie on TV.\n"
	.string "Four boys are walking on railroad\l"
	.string "tracks.\p"
	.string "…I better go, too.$"

PalletTown_PlayersHouse_1F_Text_MovieOnTVGirlOnBrickRoad:
	.string "There's a movie on TV.\n"
	.string "A girl with her hair in pigtails is\l"
	.string "walking up a brick road.\p"
	.string "…I better go, too.$"

PalletTown_PlayersHouse_1F_Text_OopsWrongSide:
	.string "Oops, wrong side…$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PalletTown_PlayersHouse_1F, translated by tools/ditto/import_frlg_events.py.
@ END ditto:import_frlg_events
