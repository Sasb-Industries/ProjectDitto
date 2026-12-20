@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PewterCity_Museum_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (12, 5) VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F == 0 -> PewterCity_Museum_1F_EventScript_EntranceTriggerLeft
@ FireRed trigger not placed: (13, 5) VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F == 0 -> PewterCity_Museum_1F_EventScript_EntranceTriggerMid
@ FireRed trigger not placed: (14, 5) VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F == 0 -> PewterCity_Museum_1F_EventScript_EntranceTriggerRight

PewterCity_Museum_1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed PewterCity_Museum_1F_EventScript_Scientist1)
PewterCity_Museum_1F_EventScript_Scientist1::
	msgbox PewterCity_Museum_1F_Text_PleaseEnjoyYourself_Placeholder, MSGBOX_NPC
	end

PewterCity_Museum_1F_EventScript_OldMan::
	msgbox PewterCity_Museum_1F_Text_ShouldBeGratefulForLongLife, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed PewterCity_Museum_1F_EventScript_OldAmberScientist)
PewterCity_Museum_1F_EventScript_OldAmberScientist::
	msgbox PewterCity_Museum_1F_Text_WantYouToGetAmberExamined_Placeholder, MSGBOX_NPC
	end

PewterCity_Museum_1F_EventScript_OldAmber::
	msgbox PewterCity_Museum_1F_Text_BeautifulPieceOfAmber, MSGBOX_NPC
	end

PewterCity_Museum_1F_EventScript_Scientist2::
	msgbox PewterCity_Museum_1F_Text_WeHaveTwoFossilsOnExhibit, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed PewterCity_Museum_1F_EventScript_SeismicTossTutor)
PewterCity_Museum_1F_EventScript_SeismicTossTutor::
	msgbox PewterCity_Museum_1F_Text_SeismicTossTeach_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (museum fossil: special OpenMuseumFossilPic; FireRed PewterCity_Museum_1F_EventScript_AerodactylFossil)
PewterCity_Museum_1F_EventScript_AerodactylFossil::
	msgbox PewterCity_Museum_1F_Text_AerodactylFossil_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (museum fossil: special OpenMuseumFossilPic; FireRed PewterCity_Museum_1F_EventScript_KabutopsFossil)
PewterCity_Museum_1F_EventScript_KabutopsFossil::
	msgbox PewterCity_Museum_1F_Text_KabutopsFossil_Placeholder, MSGBOX_SIGN
	end

PewterCity_Museum_1F_EventScript_PokemonJournalBrock::
	lockall
	msgbox PewterCity_Museum_1F_PokemonJournal_Text_SpecialFeatureBrock
	releaseall
	end

PewterCity_Museum_1F_Text_PleaseEnjoyYourself_Placeholder:
	.string "Please enjoy yourself.$"

PewterCity_Museum_1F_Text_ShouldBeGratefulForLongLife:
	.string "I should be grateful for my long\n"
	.string "life.\p"
	.string "Never did I think I would get to\n"
	.string "see the bones of a dragon!$"

PewterCity_Museum_1F_Text_WantYouToGetAmberExamined_Placeholder:
	.string "Ssh! Listen, I need to share a\n"
	.string "secret with someone.$"

PewterCity_Museum_1F_Text_BeautifulPieceOfAmber:
	.string "There is a beautiful piece of\n"
	.string "AMBER in a clear gold color.$"

PewterCity_Museum_1F_Text_WeHaveTwoFossilsOnExhibit:
	.string "We have two fossils of rare,\n"
	.string "prehistoric POKéMON on exhibit.$"

PewterCity_Museum_1F_Text_SeismicTossTeach_Placeholder:
	.string "The secrets of space…\n"
	.string "The mysteries of earth…$"

PewterCity_Museum_1F_Text_AerodactylFossil_Placeholder:
	.string "AERODACTYL Fossil\n"
	.string "A primitive and rare POKéMON.$"

PewterCity_Museum_1F_Text_KabutopsFossil_Placeholder:
	.string "KABUTOPS Fossil\n"
	.string "A primitive and rare POKéMON.$"

PewterCity_Museum_1F_PokemonJournal_Text_SpecialFeatureBrock:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: PEWTER GYM\n"
	.string "LEADER BROCK!\p"
	.string "BROCK rarely laughs, but is said to\n"
	.string "be unable to stop if he starts.$"

PewterCity_Museum_1F_Text_RunningSpaceExhibitThisMonth:
	.string "This month, we're running a space\n"
	.string "exhibit.$"

PewterCity_Museum_1F_Text_WhatsSpecialAboutMoonStone:
	.string "MOON STONE, huh?\p"
	.string "What's so special about it?\n"
	.string "Looks like an ordinary rock to me.$"

PewterCity_Museum_1F_Text_BoughtColorTVForMoonLanding:
	.string "July 20, 1969!\p"
	.string "Humankind first set foot on the\n"
	.string "moon that day.\p"
	.string "I bought a color TV just so I\n"
	.string "could watch that news.$"

PewterCity_Museum_1F_Text_AskedDaddyToCatchPikachu:
	.string "I want a PIKACHU!\n"
	.string "It's so cute!\p"
	.string "I asked my daddy to catch me one!$"

PewterCity_Museum_1F_Text_PikachuSoonIPromise:
	.string "Yeah, a PIKACHU soon, I promise!$"

PewterCity_Museum_1F_Text_MeteoriteThatFellOnMtMoon:
	.string "A meteorite that fell on MT. MOON.\n"
	.string "It is thought to be a MOON STONE.$"

PewterCity_Museum_1F_Text_SpaceShuttle:
	.string "Space Shuttle$"
@ END ditto:import_frlg_events
