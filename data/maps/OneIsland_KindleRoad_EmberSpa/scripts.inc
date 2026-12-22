
@ Project Ditto: FireRed gives HM06 Rock Smash, which this player already has: a Hard Stone instead.
OneIsland_KindleRoad_EmberSpa_EventScript_RockSmashMan::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_GOT_EMBER_SPA_GIFT, OneIsland_KindleRoad_EmberSpa_EventScript_GiftExplain
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox OneIsland_KindleRoad_EmberSpa_Text_DittoHardStone
	giveitem ITEM_HARD_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KANTO_STORY_GOT_EMBER_SPA_GIFT
OneIsland_KindleRoad_EmberSpa_EventScript_GiftExplain::
	msgbox OneIsland_KindleRoad_EmberSpa_Text_DittoHardStoneAfter
	release
	end

OneIsland_KindleRoad_EmberSpa_EventScript_SpaHeal::
	lockall
	fadescreen FADE_TO_WHITE
	special HealPlayerParty
	fadescreen FADE_FROM_WHITE
	msgbox OneIsland_KindleRoad_EmberSpa_Text_WaterExquisiteFullyRefreshed
	setvar VAR_TEMP_1, 1
	releaseall
	end

OneIsland_KindleRoad_EmberSpa_Text_DittoHardStone:
	.string "I smashed rocks to build this very\n"
	.string "EMBER SPA with my POKéMON.\p"
	.string "You look like a fellow rock-\n"
	.string "smasher. Have this one I saved.$"

OneIsland_KindleRoad_EmberSpa_Text_DittoHardStoneAfter:
	.string "A HARD STONE makes ROCK-type\n"
	.string "moves hit harder.$"

OneIsland_KindleRoad_EmberSpa_Text_WaterExquisiteFullyRefreshed:
	.string "The water is perfectly warm.\n"
	.string "It feels exquisite…\p"
	.string "{PLAYER} and the POKéMON were\n"
	.string "fully refreshed!$"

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

OneIsland_KindleRoad_EmberSpa_Text_HotSpringIsTherapeutic:
	.string "Soaking in a hot spring pool is\n"
	.string "therapeutic, people say.$"
@ END ditto:import_frlg_events
