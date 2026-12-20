
@ Project Ditto placeholder: gives HM WATERFALL once.
@ STAND-IN. Waterfall belongs at the end of the Sevii Islands 1-3 quest; move this
@ there once the Sevii Islands are imported. Placed where the lab entrance's scientist stands in FireRed.
@ No flag: HMs cannot be sold or tossed, so the giver checks the bag and the PC.
CinnabarIsland_PokemonLab_Entrance_EventScript_WaterfallScientist::
	lock
	faceplayer
	checkitem ITEM_HM_WATERFALL
	goto_if_eq VAR_RESULT, TRUE, CinnabarIsland_PokemonLab_Entrance_EventScript_WaterfallScientist_HaveHM
	checkpcitem ITEM_HM_WATERFALL
	goto_if_eq VAR_RESULT, TRUE, CinnabarIsland_PokemonLab_Entrance_EventScript_WaterfallScientist_HaveHM
	msgbox CinnabarIsland_PokemonLab_Entrance_Text_WaterfallScientist_Intro, MSGBOX_DEFAULT
	giveitem ITEM_HM_WATERFALL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox CinnabarIsland_PokemonLab_Entrance_Text_WaterfallScientist_Explain, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_Entrance_EventScript_WaterfallScientist_HaveHM::
	msgbox CinnabarIsland_PokemonLab_Entrance_Text_WaterfallScientist_Explain, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_Entrance_Text_WaterfallScientist_Intro:
	.string "This should go to you once you've\n"
	.string "helped out in the SEVII ISLANDS.\p"
	.string "The ISLANDS aren't here yet,\n"
	.string "so take it now.$"

CinnabarIsland_PokemonLab_Entrance_Text_WaterfallScientist_Explain:
	.string "HM07 is WATERFALL. It lets you\n"
	.string "climb up waterfalls.$"

@ Walking back into the lab finishes a revival the fossil scientist started (FireRed's OnTransition).
CinnabarIsland_PokemonLab_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CinnabarIsland_PokemonLab_Entrance_OnTransition
	.byte 0

CinnabarIsland_PokemonLab_Entrance_OnTransition::
	call_if_eq VAR_KANTO_STORY_FOSSIL_STATE, 1, CinnabarIsland_PokemonLab_Entrance_EventScript_ReadyFossil
	end

CinnabarIsland_PokemonLab_Entrance_EventScript_ReadyFossil::
	setvar VAR_KANTO_STORY_FOSSIL_STATE, 2
	return

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonLab_Entrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION CinnabarIsland_PokemonLab_Entrance_OnTransition

CinnabarIsland_PokemonLab_Entrance_EventScript_DrFujiPhoto::
	msgbox CinnabarIsland_PokemonLab_Entrance_Text_PhotoOfLabFounderDrFuji, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_Entrance_EventScript_MeetingRoomSign::
	msgbox CinnabarIsland_PokemonLab_Entrance_Text_MeetingRoomSign, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_Entrance_EventScript_RAndDRoomSign::
	msgbox CinnabarIsland_PokemonLab_Entrance_Text_RAndDRoomSign, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_Entrance_EventScript_TestingRoomSign::
	msgbox CinnabarIsland_PokemonLab_Entrance_Text_TestingRoomSign, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_Entrance_Text_PhotoOfLabFounderDrFuji:
	.string "A photo of the LAB's founder…\n"
	.string "DR. FUJI?!$"

CinnabarIsland_PokemonLab_Entrance_Text_MeetingRoomSign:
	.string "POKéMON LAB\n"
	.string "Meeting Room$"

CinnabarIsland_PokemonLab_Entrance_Text_RAndDRoomSign:
	.string "POKéMON LAB\n"
	.string "R & D Room$"

CinnabarIsland_PokemonLab_Entrance_Text_TestingRoomSign:
	.string "POKéMON LAB\n"
	.string "Testing Room$"
@ END ditto:import_frlg_events
