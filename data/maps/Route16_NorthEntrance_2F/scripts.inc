@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route16_NorthEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route16_NorthEntrance_2F_MapScripts::
	.byte 0

Route16_NorthEntrance_2F_EventScript_LittleBoy::
	msgbox Route16_NorthEntrance_2F_Text_OnBikeRideWithGirlfriend, MSGBOX_NPC
	end

Route16_NorthEntrance_2F_EventScript_LittleGirl::
	msgbox Route16_NorthEntrance_2F_Text_RidingTogetherOnNewBikes, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Pokedex count: specialvar GetPokedexCount; FireRed Route16_NorthEntrance_2F_EventScript_Aide)
Route16_NorthEntrance_2F_EventScript_Aide::
	msgbox Route16_NorthEntrance_2F_Text_GiveAmuletCoinIfCaught40_Placeholder, MSGBOX_NPC
	end

Route16_NorthEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route16_NorthEntrance_2F_Text_ItsCeladonDeptStore, MSGBOX_SIGN
	end

Route16_NorthEntrance_2F_EventScript_RightBinoculars::
	msgbox Route16_NorthEntrance_2F_Text_LongPathOverWater, MSGBOX_SIGN
	end

Route16_NorthEntrance_2F_Text_OnBikeRideWithGirlfriend:
	.string "I'm on a relaxing ride on my new\n"
	.string "bike with my girlfriend.$"

Route16_NorthEntrance_2F_Text_RidingTogetherOnNewBikes:
	.string "We're going riding together on our\n"
	.string "new bikes.$"

Route16_NorthEntrance_2F_Text_GiveAmuletCoinIfCaught40_Placeholder:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.$"

Route16_NorthEntrance_2F_Text_ItsCeladonDeptStore:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "It's the CELADON DEPT. STORE!$"

Route16_NorthEntrance_2F_Text_LongPathOverWater:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "There's a long path over water far\n"
	.string "away.$"
@ END ditto:import_frlg_events
