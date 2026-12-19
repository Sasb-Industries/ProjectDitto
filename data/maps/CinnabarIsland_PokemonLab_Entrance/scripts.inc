CinnabarIsland_PokemonLab_Entrance_MapScripts::
	.byte 0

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
