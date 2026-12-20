@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonMansion_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD PokemonMansion_1F_OnLoad; MAP_SCRIPT_ON_TRANSITION PokemonMansion_1F_OnTransition

PokemonMansion_1F_MapScripts::
	.byte 0

PokemonMansion_1F_EventScript_Ted::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_TED, PokemonMansion_1F_Text_TedIntro, PokemonMansion_1F_Text_TedDefeat
	msgbox PokemonMansion_1F_Text_TedPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_1F_EventScript_ItemCarbos::
	finditem ITEM_CARBOS
	end

PokemonMansion_1F_EventScript_ItemEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	end

PokemonMansion_1F_EventScript_ItemProtein::
	finditem ITEM_PROTEIN
	end

PokemonMansion_1F_EventScript_Johnson::
	trainerbattle_single TRAINER_KANTO_YOUNGSTER_JOHNSON, PokemonMansion_1F_Text_JohnsonIntro, PokemonMansion_1F_Text_JohnsonDefeat
	msgbox PokemonMansion_1F_Text_JohnsonPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed PokemonMansion_1F_EventScript_Statue)
PokemonMansion_1F_EventScript_Statue::
	msgbox PokemonMansion_1F_PokemonMansion_Text_PressSecretSwitch_Placeholder, MSGBOX_SIGN
	end

PokemonMansion_1F_Text_TedIntro:
	.string "Who are you?\n"
	.string "There shouldn't be anyone here.$"

PokemonMansion_1F_Text_TedDefeat:
	.string "Ouch!$"

PokemonMansion_1F_Text_TedPostBattle:
	.string "A key? I don't know what you're\n"
	.string "talking about.$"

PokemonMansion_1F_Text_JohnsonIntro:
	.string "W-w-waah! You startled me!\n"
	.string "I thought you were a ghost.$"

PokemonMansion_1F_Text_JohnsonDefeat:
	.string "Tch!\n"
	.string "I can't get any wins.$"

PokemonMansion_1F_Text_JohnsonPostBattle:
	.string "I was exploring here by myself,\n"
	.string "but I feel spooked.\p"
	.string "I ought to go soon.$"

PokemonMansion_1F_PokemonMansion_Text_PressSecretSwitch_Placeholder:
	.string "A secret switch!$"

PokemonMansion_1F_Text_ArnieIntro:
	.string "I can't get out!\n"
	.string "This old place is one big puzzle.$"

PokemonMansion_1F_Text_ArnieDefeat:
	.string "Oh, no!\n"
	.string "My bag of loot!$"

PokemonMansion_1F_Text_ArniePostBattle:
	.string "The switches here open and close\n"
	.string "alternating sets of doors.$"

PokemonMansion_1F_Text_ChristenedDiscoveredMonMew:
	.string "Diary: July 10\n"
	.string "We christened the newly discovered\l"
	.string "POKéMON, MEW.$"

PokemonMansion_1F_Text_NewMonDiscoveredInGuyanaJungle:
	.string "Diary: July 5\n"
	.string "Guyana, South America\p"
	.string "A new POKéMON was discovered deep\n"
	.string "in the jungle.$"

PokemonMansion_1F_Text_SimonIntro:
	.string "This place is, like, huge!$"

PokemonMansion_1F_Text_SimonDefeat:
	.string "Ayah!$"

PokemonMansion_1F_Text_SimonPostBattle:
	.string "I wonder where my partner went.$"

PokemonMansion_1F_Text_BraydonIntro:
	.string "My mentor once lived here.$"

PokemonMansion_1F_Text_BraydonDefeat:
	.string "Whew!\n"
	.string "Overwhelming!$"

PokemonMansion_1F_Text_BraydonPostBattle:
	.string "So, you're stuck?\n"
	.string "Try jumping off over there!$"

PokemonMansion_1F_Text_MewGaveBirthToMewtwo:
	.string "Diary: Feb. 6\n"
	.string "MEW gave birth.\p"
	.string "We named the newborn MEWTWO.$"
@ END ditto:import_frlg_events
