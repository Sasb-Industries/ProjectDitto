@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for OneIsland_KindleRoad_EmberSpa, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (13, 13) VAR_TEMP_1 == 0 -> OneIsland_KindleRoad_EmberSpa_EventScript_SpaHeal

OneIsland_KindleRoad_EmberSpa_MapScripts::
	.byte 0

OneIsland_KindleRoad_EmberSpa_EventScript_OldMan::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_WaterWarmsMeToCore, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan1::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_EnjoyBowlOfChowder, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_EventScript_BlackBelt::
	lock
	faceplayer
	msgbox OneIsland_KindleRoad_EmberSpa_Text_BrunoVisitsSpaOnOccasion
	release
	end

OneIsland_KindleRoad_EmberSpa_EventScript_OldWoman::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_SeeHowSmoothMySkinIs, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; FireRed OneIsland_KindleRoad_EmberSpa_EventScript_RockSmashMan)
OneIsland_KindleRoad_EmberSpa_EventScript_RockSmashMan::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_UsedThisToMakeEmberSpa_Placeholder, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_EventScript_BaldingMan2::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_HotSpringIsTherapeutic, MSGBOX_NPC
	end

OneIsland_KindleRoad_EmberSpa_Text_WaterWarmsMeToCore:
	.string "Hm!\n"
	.string "Haaaaaaaaaaah!\p"
	.string "Aaaah! This is heavenly!\n"
	.string "The water warms me to my core!\p"
	.string "You should jump in, too.\p"
	.string "Go to the middle, relax, and get\n"
	.string "good and warm!$"

OneIsland_KindleRoad_EmberSpa_Text_EnjoyBowlOfChowder:
	.string "My favorite part of bathing comes\n"
	.string "up right after this.\p"
	.string "I enjoy a bowl of chowder to\n"
	.string "warm me from the inside, too!$"

OneIsland_KindleRoad_EmberSpa_Text_BrunoVisitsSpaOnOccasion:
	.string "After an honest day of training,\n"
	.string "nothing beats a relaxing soak in\l"
	.string "the hot spring pool.\p"
	.string "BRUNO, who's a senior ahead of me,\n"
	.string "visits the SPA on occasion.\p"
	.string "He comes to rehab injuries, both\n"
	.string "his own and his POKéMON's.$"

OneIsland_KindleRoad_EmberSpa_Text_SeeHowSmoothMySkinIs:
	.string "Have a look at my face.\n"
	.string "See how smooth my skin is?\p"
	.string "The hot spring's water keeps my\n"
	.string "skin younger than my age.$"

OneIsland_KindleRoad_EmberSpa_Text_UsedThisToMakeEmberSpa_Placeholder:
	.string "Hot springs go hand-in-hand with\n"
	.string "volcanoes.$"

OneIsland_KindleRoad_EmberSpa_Text_HotSpringIsTherapeutic:
	.string "Soaking in a hot spring pool is\n"
	.string "therapeutic, people say.$"
@ END ditto:import_frlg_events
