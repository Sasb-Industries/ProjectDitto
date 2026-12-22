
@ Project Ditto: Hypno at the Berry Forest's level (FireRed: 30).
ThreeIsland_BerryForest_EventScript_Lostelle::
	lock
	faceplayer
	msgbox ThreeIsland_BerryForest_Text_HelpScaryPokemon
	goto_if_lt VAR_KANTO_SEVII, 5, ThreeIsland_BerryForest_EventScript_NotAsked
	playse SE_PIN
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, ThreeIsland_BerryForest_Movement_LookAround
	waitmovement 0
	msgbox ThreeIsland_BerryForest_Text_HereItComesAgain
	waitse
	playmoncry SPECIES_HYPNO, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_HYPNO, 50
	dowildbattle
	applymovement LOCALID_BERRY_FOREST_LOSTELLE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox ThreeIsland_BerryForest_Text_ThankYouHaveThis
	giveitem ITEM_IAPAPA_BERRY
	call_if_eq VAR_RESULT, FALSE, ThreeIsland_BerryForest_EventScript_NoRoomForBerry
	checkplayergender
	call_if_eq VAR_RESULT, MALE, TwoIsland_JoyfulGameCorner_EventScript_BigGuy
	call_if_eq VAR_RESULT, FEMALE, TwoIsland_JoyfulGameCorner_EventScript_BigGirl
	msgbox ThreeIsland_BerryForest_Text_LetsGoHome
	closemessage
	setflag FLAG_KANTO_HIDE_LOSTELLE_IN_BERRY_FOREST
	setvar VAR_KANTO_SEVII, 6
	clearflag FLAG_KANTO_HIDE_TWO_ISLAND_GAME_CORNER_LOSTELLE
	warp MAP_TWO_ISLAND_JOYFUL_GAME_CORNER, 6, 6
	waitstate
	release
	end

ThreeIsland_BerryForest_EventScript_NotAsked::
	release
	end

ThreeIsland_BerryForest_EventScript_NoRoomForBerry::
	msgbox ThreeIsland_BerryForest_Text_BerryPouchIsFull
	return

ThreeIsland_BerryForest_Movement_LookAround:
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_right
	delay_8
	walk_in_place_faster_left
	step_end

ThreeIsland_BerryForest_Text_HelpScaryPokemon:
	.string "LOSTELLE: Whimper… Sniff…\n"
	.string "Oh! Please, help!\p"
	.string "A scary POKéMON appeared there\n"
	.string "a little while ago.\p"
	.string "It kept scaring.\n"
	.string "It made LOSTELLE scared.\p"
	.string "I'm too scared to move!\n"
	.string "But I want to go home…$"

ThreeIsland_BerryForest_Text_HereItComesAgain:
	.string "Oh! Here it comes again!\n"
	.string "No! Go away! It's scaring me!\p"
	.string "Waaaaaaah!\n"
	.string "I want my daddy!$"

ThreeIsland_BerryForest_Text_ThankYouHaveThis:
	.string "Ohh! That was so scary!\n"
	.string "Thank you!\p"
	.string "LOSTELLE came to pick some\n"
	.string "BERRIES.\p"
	.string "You can have this!$"

ThreeIsland_BerryForest_Text_LetsGoHome:
	.string "What's your name?\p"
	.string "LOSTELLE's scared, so can I go\n"
	.string "with you to my daddy's house?\p"
	.string "Okay!\n"
	.string "Let's go home!$"

ThreeIsland_BerryForest_Text_BerryPouchIsFull:
	.string "Your BERRY POUCH is full.\n"
	.string "I guess you don't want this.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_BerryForest, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_BerryForest_OnTransition

ThreeIsland_BerryForest_MapScripts::
	.byte 0

ThreeIsland_BerryForest_EventScript_ItemMaxEther::
	finditem ITEM_MAX_ETHER
	end

ThreeIsland_BerryForest_EventScript_ItemFullHeal::
	finditem ITEM_FULL_HEAL
	end

ThreeIsland_BerryForest_EventScript_ItemMaxElixir::
	finditem ITEM_MAX_ELIXIR
	end

ThreeIsland_BerryForest_EventScript_BewareSign::
	msgbox ThreeIsland_BerryForest_Text_BewareWildBerryLovingMons, MSGBOX_SIGN
	end

ThreeIsland_BerryForest_EventScript_WelcomeSign::
	msgbox ThreeIsland_BerryForest_Text_WelcomeToBerryForest, MSGBOX_SIGN
	end

ThreeIsland_BerryForest_Text_BewareWildBerryLovingMons:
	.string "Beware of wild, BERRY-loving\n"
	.string "POKéMON!$"

ThreeIsland_BerryForest_Text_WelcomeToBerryForest:
	.string "Welcome to the BERRY FOREST\p"
	.string "Be friendly and share BERRIES with\n"
	.string "others and POKéMON.$"
@ END ditto:import_frlg_events
