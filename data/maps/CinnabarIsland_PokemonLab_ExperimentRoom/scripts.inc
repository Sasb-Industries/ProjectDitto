@ Project Ditto: the fossil scientist, hand-scripted from FireRed (kanto_scripting.md, area 7).
@ Hand him a Helix Fossil, Dome Fossil or Old Amber; he revives it once the player has walked back in through
@ the lab entrance, as in FireRed. The gift is at the top of this area's wild band (tools/ditto/kanto_levels.py,
@ stage "blaine": 47-50) instead of FireRed's level 5.
@ Differences from FireRed: the fossil list menu (FireRed's multichoice) is a run of YES/NO boxes, one per
@ fossil in the bag, because this engine has no dynamic multichoice.
@ Project Ditto placeholder: only one of the Dome and Helix Fossils can be found in Mt. Moon, and nothing
@ else gives the other (design question: where does the second one come from?).
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilScientist::
	lock
	faceplayer
	goto_if_unset FLAG_KANTO_STORY_REVIVED_AMBER, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilScientistWork
	goto_if_set FLAG_KANTO_STORY_REVIVED_HELIX, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_RevivedAllFossils
	goto_if_set FLAG_KANTO_STORY_REVIVED_DOME, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_RevivedAllFossils
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilScientistWork
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilScientistWork::
	goto_if_eq VAR_KANTO_STORY_FOSSIL_STATE, 2, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveRevivedMon
	goto_if_eq VAR_KANTO_STORY_FOSSIL_STATE, 1, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilStillReviving
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_HaveYouAFossilForMe
	checkitem ITEM_HELIX_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_OfferHelix
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_AfterHelix::
	checkitem ITEM_DOME_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_OfferDome
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_AfterDome::
	checkitem ITEM_OLD_AMBER
	goto_if_eq VAR_RESULT, TRUE, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_OfferAmber
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_DontShowFossil
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_OfferHelix::
	setvar VAR_0x8004, 1
	bufferspeciesname STR_VAR_1, SPECIES_OMANYTE
	bufferitemname STR_VAR_2, ITEM_HELIX_FOSSIL
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_ThatFossilIsOfMonMakeItLiveAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_HandOverHelix
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_AfterHelix
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_OfferDome::
	bufferspeciesname STR_VAR_1, SPECIES_KABUTO
	bufferitemname STR_VAR_2, ITEM_DOME_FOSSIL
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_ThatFossilIsOfMonMakeItLiveAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_HandOverDome
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_AfterDome
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_OfferAmber::
	bufferspeciesname STR_VAR_1, SPECIES_AERODACTYL
	bufferitemname STR_VAR_2, ITEM_OLD_AMBER
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_ThatFossilIsOfMonMakeItLiveAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_HandOverAmber
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_DeclineReviveFossil
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_HandOverHelix::
	removeitem ITEM_HELIX_FOSSIL
	setvar VAR_KANTO_STORY_FOSSIL_WHICH, 1
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_StartRevive
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_HandOverDome::
	removeitem ITEM_DOME_FOSSIL
	setvar VAR_KANTO_STORY_FOSSIL_WHICH, 2
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_StartRevive
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_HandOverAmber::
	removeitem ITEM_OLD_AMBER
	setvar VAR_KANTO_STORY_FOSSIL_WHICH, 3
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_StartRevive
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_StartRevive::
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_HandedFossilToWeirdDoctor
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_TakesTimeGoForWalk
	setvar VAR_KANTO_STORY_FOSSIL_STATE, 1
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_DontShowFossil::
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_NoIsTooBad
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_DeclineReviveFossil::
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_YouComeAgain
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilStillReviving::
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_TakesTimeGoForWalk
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_RevivedAllFossils::
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_YouComeAgain
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveRevivedMon::
	goto_if_eq VAR_KANTO_STORY_FOSSIL_WHICH, 1, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveOmanyte
	goto_if_eq VAR_KANTO_STORY_FOSSIL_WHICH, 2, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveKabuto
	goto_if_eq VAR_KANTO_STORY_FOSSIL_WHICH, 3, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveAerodactyl
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveOmanyte::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_OMANYTE
	bufferspeciesname STR_VAR_1, SPECIES_OMANYTE
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_FossilMonBackToLife
	givemon SPECIES_OMANYTE, 50
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetOmanyteParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetOmanytePC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveKabuto::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_KABUTO
	bufferspeciesname STR_VAR_1, SPECIES_KABUTO
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_FossilMonBackToLife
	givemon SPECIES_KABUTO, 50
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetKabutoParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetKabutoPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GiveAerodactyl::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_AERODACTYL
	bufferspeciesname STR_VAR_1, SPECIES_AERODACTYL
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_FossilMonBackToLife
	givemon SPECIES_AERODACTYL, 50
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetAerodactylParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetAerodactylPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetOmanyteParty::
	setflag FLAG_KANTO_STORY_REVIVED_HELIX
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedParty
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetKabutoParty::
	setflag FLAG_KANTO_STORY_REVIVED_DOME
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedParty
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetAerodactylParty::
	setflag FLAG_KANTO_STORY_REVIVED_AMBER
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedParty
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetOmanytePC::
	setflag FLAG_KANTO_STORY_REVIVED_HELIX
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedPC
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetKabutoPC::
	setflag FLAG_KANTO_STORY_REVIVED_DOME
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedPC
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_GetAerodactylPC::
	setflag FLAG_KANTO_STORY_REVIVED_AMBER
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedPC

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedParty::
	playfanfare MUS_LEVEL_UP
	message CinnabarIsland_PokemonLab_ExperimentRoom_Text_ReceivedMonFromDoctor
	waitmessage
	waitfanfare
	setvar VAR_KANTO_STORY_FOSSIL_STATE, 0
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_EndGiveMon
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_EndGiveMon
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_ReceivedPC::
	playfanfare MUS_LEVEL_UP
	message CinnabarIsland_PokemonLab_ExperimentRoom_Text_ReceivedMonFromDoctor
	waitmessage
	waitfanfare
	setvar VAR_KANTO_STORY_FOSSIL_STATE, 0
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_MonSentToPC
	call Common_EventScript_NameReceivedBoxMon
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_MonSentToPC
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_MonSentToPC::
	call Common_EventScript_TransferredToPC
	goto CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_EndGiveMon
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_EndGiveMon::
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_Text_HaveYouAFossilForMe:
	.string "Hiya!\p"
	.string "I am important doctor.\n"
	.string "Yes, very much so, indeed.\p"
	.string "Here, I study rare POKéMON fossils.\n"
	.string "All the time, I study.\p"
	.string "You!\n"
	.string "Have you a fossil for me?$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_NoIsTooBad:
	.string "No!\n"
	.string "Is too bad!$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_FossilMonBackToLife:
	.string "You late.\n"
	.string "Where were you?\p"
	.string "Your fossil is back to life!\n"
	.string "It was {STR_VAR_1} like I think!$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_ReceivedMonFromDoctor:
	.string "{PLAYER} received the {STR_VAR_1}\n"
	.string "from the doctor.$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_ThatFossilIsOfMonMakeItLiveAgain:
	.string "Oh!\n"
	.string "That is {STR_VAR_2}, it is!\p"
	.string "It is fossil of {STR_VAR_1},\n"
	.string "a POKéMON that is already extinct!\p"
	.string "My Resurrection Machine will make\n"
	.string "that POKéMON live again!$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_HandedFossilToWeirdDoctor:
	.string "So!\n"
	.string "You hurry and give me that!\p"
	.string "{PLAYER} handed over the\n"
	.string "{STR_VAR_2} to the weird doctor.$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_TakesTimeGoForWalk:
	.string "I take a little time!\n"
	.string "You go for walk a little while!$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_YouComeAgain:
	.string "Aiyah!\n"
	.string "You come again!$"


@ In-game trade (FireRed CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett), INGAME_TRADE_SEEL; subroutines in data/scripts/ditto_kanto_trades.inc.
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_SEEL
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_SEELOR, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett_Done
	msgbox DittoKanto_Trade_Text_LookingFor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett_Wrong
	msgbox DittoKanto_Trade_Text_HeyThanks, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_SEELOR
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett_Declined::
	msgbox DittoKanto_Trade_Text_AwwOhWell, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_WhatThatsNoMon, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett_Done::
	msgbox DittoKanto_Trade_Text_IsntMyOldMonGreat, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonLab_ExperimentRoom, translated by tools/ditto/import_frlg_events.py.

CinnabarIsland_PokemonLab_ExperimentRoom_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
