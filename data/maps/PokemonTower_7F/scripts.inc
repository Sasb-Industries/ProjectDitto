@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonTower_7F, translated by tools/ditto/import_frlg_events.py.

PokemonTower_7F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (sets story state: setflag; FireRed PokemonTower_7F_EventScript_MrFuji)
PokemonTower_7F_EventScript_MrFuji::
	msgbox PokemonTower_7F_Text_MrFujiThankYouFollowMe_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed PokemonTower_7F_EventScript_Grunt1)
PokemonTower_7F_EventScript_Grunt1::
	msgbox PokemonTower_7F_Text_Grunt1Intro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed PokemonTower_7F_EventScript_Grunt2)
PokemonTower_7F_EventScript_Grunt2::
	msgbox PokemonTower_7F_Text_Grunt2Intro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed PokemonTower_7F_EventScript_Grunt3)
PokemonTower_7F_EventScript_Grunt3::
	msgbox PokemonTower_7F_Text_Grunt3Intro_Placeholder, MSGBOX_NPC
	end

PokemonTower_7F_Text_MrFujiThankYouFollowMe_Placeholder:
	.string "MR. FUJI: Heh?\n"
	.string "You came to save me?$"

PokemonTower_7F_Text_Grunt1Intro_Placeholder:
	.string "What do you want?\n"
	.string "Why are you here?$"

PokemonTower_7F_Text_Grunt2Intro_Placeholder:
	.string "This old guy marched right up to\n"
	.string "our HIDEOUT.$"

PokemonTower_7F_Text_Grunt3Intro_Placeholder:
	.string "You're not saving anyone, kid!$"
@ END ditto:import_frlg_events
