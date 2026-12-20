@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION CeruleanCity_OnTransition
@ FireRed trigger not placed: (22, 6) VAR_MAP_SCENE_CERULEAN_CITY_RIVAL == 0 -> CeruleanCity_EventScript_RivalTriggerLeft
@ FireRed trigger not placed: (23, 6) VAR_MAP_SCENE_CERULEAN_CITY_RIVAL == 0 -> CeruleanCity_EventScript_RivalTriggerMid
@ FireRed trigger not placed: (24, 6) VAR_MAP_SCENE_CERULEAN_CITY_RIVAL == 0 -> CeruleanCity_EventScript_RivalTriggerRight
@ FireRed trigger not placed: (33, 5) VAR_MAP_SCENE_CERULEAN_CITY_ROCKET == 0 -> CeruleanCity_EventScript_GruntTriggerTop
@ FireRed trigger not placed: (33, 7) VAR_MAP_SCENE_CERULEAN_CITY_ROCKET == 0 -> CeruleanCity_EventScript_GruntTriggerBottom

CeruleanCity_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed CeruleanCity_EventScript_Policeman)
CeruleanCity_EventScript_Policeman::
	msgbox CeruleanCity_Text_PeopleHereWereRobbed_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CeruleanCity_EventScript_Grunt)
CeruleanCity_EventScript_Grunt::
	msgbox CeruleanCity_Text_GruntIntro_Placeholder, MSGBOX_NPC
	end

CeruleanCity_EventScript_LittleBoy::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_SS_TICKET, CeruleanCity_EventScript_LittleBoySlowbroMoved
	msgbox CeruleanCity_Text_IfSlowbroWasntThereCouldCutTree
	release
	end

CeruleanCity_EventScript_LittleBoySlowbroMoved::
	msgbox CeruleanCity_Text_YouCanCutDownSmallTrees
	release
	end

CeruleanCity_EventScript_BaldingMan::
	msgbox CeruleanCity_Text_PokemonEncyclopediaAmusing, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: copyvar; FireRed CeruleanCity_EventScript_Slowbro)
CeruleanCity_EventScript_Slowbro::
	msgbox CeruleanCity_Text_SlowbroTookSnooze_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed CeruleanCity_EventScript_Lass)
CeruleanCity_EventScript_Lass::
	msgbox CeruleanCity_Text_SlowbroUseSonicboom_Placeholder, MSGBOX_NPC
	end

CeruleanCity_EventScript_Youngster::
	msgbox CeruleanCity_Text_TrainerLifeIsToughIsntIt, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed CeruleanCity_EventScript_Woman)
CeruleanCity_EventScript_Woman::
	msgbox CeruleanCity_Text_WantBrightRedBicycle_Placeholder, MSGBOX_NPC
	end

CeruleanCity_EventScript_CeruleanCaveGuard::
	msgbox CeruleanCity_Text_ThisIsCeruleanCave, MSGBOX_NPC
	end

CeruleanCity_EventScript_CitySign::
	msgbox CeruleanCity_Text_CitySign, MSGBOX_SIGN
	end

CeruleanCity_EventScript_GymSign::
	lockall
	msgbox CeruleanCity_Text_GymSign
	releaseall
	end

CeruleanCity_EventScript_BikeShopSign::
	msgbox CeruleanCity_Text_BikeShopSign, MSGBOX_SIGN
	end

CeruleanCity_EventScript_TrainerTips::
	msgbox CeruleanCity_Text_TrainerTipsHeldItems, MSGBOX_SIGN
	end

CeruleanCity_Text_PeopleHereWereRobbed_Placeholder:
	.string "The people here were robbed.$"

CeruleanCity_Text_GruntIntro_Placeholder:
	.string "Hey! Stay out!\n"
	.string "It's not your yard!$"

CeruleanCity_Text_IfSlowbroWasntThereCouldCutTree:
	.string "If that SLOWBRO wasn't there, you\n"
	.string "could CUT down the small tree.\p"
	.string "That way, you could get to the\n"
	.string "other side.\p"
	.string "I think there's a way around it,\n"
	.string "though.$"

CeruleanCity_Text_YouCanCutDownSmallTrees:
	.string "Did you know that you can CUT down\n"
	.string "small trees?\p"
	.string "Even that small tree in front of\n"
	.string "the shop can be CUT down.\p"
	.string "I think there's a way around it,\n"
	.string "though.$"

CeruleanCity_Text_PokemonEncyclopediaAmusing:
	.string "You're making an encyclopedia on\n"
	.string "POKéMON? That sounds amusing.$"

CeruleanCity_Text_SlowbroTookSnooze_Placeholder:
	.string "SLOWBRO took a snooze…$"

CeruleanCity_Text_SlowbroUseSonicboom_Placeholder:
	.string "Okay! SLOWBRO!\n"
	.string "Use SONICBOOM!$"

CeruleanCity_Text_TrainerLifeIsToughIsntIt:
	.string "You're a TRAINER, too?\p"
	.string "Collecting, battling…\n"
	.string "It's a tough life, isn't it?$"

CeruleanCity_Text_WantBrightRedBicycle_Placeholder:
	.string "I want a bright red bicycle.$"

CeruleanCity_Text_ThisIsCeruleanCave:
	.string "This is CERULEAN CAVE.\p"
	.string "Horribly strong POKéMON live inside\n"
	.string "there.\p"
	.string "It takes a very special TRAINER to\n"
	.string "be allowed inside there.\p"
	.string "You'd have to be strong enough to\n"
	.string "become the POKéMON LEAGUE\l"
	.string "CHAMPION for starters.\p"
	.string "And, you would have to have\n"
	.string "made a great achievement.$"

CeruleanCity_Text_CitySign:
	.string "CERULEAN CITY\n"
	.string "A Mysterious, Blue Aura Surrounds\l"
	.string "It$"

CeruleanCity_Text_GymSign:
	.string "CERULEAN CITY POKéMON GYM\n"
	.string "LEADER: MISTY\l"
	.string "The Tomboyish Mermaid!$"

CeruleanCity_Text_BikeShopSign:
	.string "Grass and caves handled easily!\n"
	.string "BIKE SHOP$"

CeruleanCity_Text_TrainerTipsHeldItems:
	.string "TRAINER TIPS\p"
	.string "A POKéMON can be made to hold\n"
	.string "an item.\p"
	.string "Some items can even be used by\n"
	.string "the holding POKéMON in battle.$"
@ END ditto:import_frlg_events
