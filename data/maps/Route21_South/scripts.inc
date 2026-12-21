@ Project Ditto: the Team Rocket sea blockade (new to this game; route.md, "Gates inside Kanto";
@ kanto_scripting.md, area 1). Row y = 45 of Route 21 South is the narrowest line of the channel
@ south of Pallet and the Tidal Isle: boats on the water at x = 5, 8, 9, 10, 11, 14, 15 and two
@ grunts on the sandbar at x = 12, 13 close it completely. All nine are hidden by
@ FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE, which area 6 sets with FLAG_KANTO_STORY_SILPH_CLEARED.
Route21_South_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route21_South_OnTransition
	.byte 0

Route21_South_OnTransition::
	call_if_set FLAG_KANTO_STORY_SILPH_CLEARED, Route21_South_EventScript_LiftBlockade
	end

Route21_South_EventScript_LiftBlockade::
	setflag FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE
	return

Route21_South_EventScript_RocketBoat::
	msgbox Route21_South_Text_RocketBoat, MSGBOX_SIGN
	end

Route21_South_EventScript_RocketGrunt::
	msgbox Route21_South_Text_RocketGrunt, MSGBOX_NPC
	end

Route21_South_Text_RocketBoat:
	.string "A TEAM ROCKET patrol boat blocks\n"
	.string "the way.\p"
	.string "ROCKET: Turn back, kid! Nobody\n"
	.string "sails south while we're on watch!$"

Route21_South_Text_RocketGrunt:
	.string "This sea belongs to TEAM ROCKET!\p"
	.string "The boss's orders: nobody gets\n"
	.string "through to CINNABAR.\p"
	.string "Now scram!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route21_South, translated by tools/ditto/import_frlg_events.py.

Route21_South_EventScript_Claude::
	trainerbattle_single TRAINER_KANTO_FISHERMAN_CLAUDE, Route21_South_Text_ClaudeIntro, Route21_South_Text_ClaudeDefeat
	msgbox Route21_South_Text_ClaudePostBattle, MSGBOX_AUTOCLOSE
	end

Route21_South_EventScript_Nolan::
	trainerbattle_single TRAINER_KANTO_FISHERMAN_NOLAN, Route21_South_Text_NolanIntro, Route21_South_Text_NolanDefeat
	msgbox Route21_South_Text_NolanPostBattle, MSGBOX_AUTOCLOSE
	end

Route21_South_EventScript_Jack::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_JACK, Route21_South_Text_JackIntro, Route21_South_Text_JackDefeat
	msgbox Route21_South_Text_JackPostBattle, MSGBOX_AUTOCLOSE
	end

Route21_South_EventScript_Jerome::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_JEROME, Route21_South_Text_JeromeIntro, Route21_South_Text_JeromeDefeat
	msgbox Route21_South_Text_JeromePostBattle, MSGBOX_AUTOCLOSE
	end

Route21_South_EventScript_Roland::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_ROLAND, Route21_South_Text_RolandIntro, Route21_South_Text_RolandDefeat
	msgbox Route21_South_Text_RolandPostBattle, MSGBOX_AUTOCLOSE
	end

Route21_South_Text_ClaudeIntro:
	.string "Hey, don't scare away the fish!$"

Route21_South_Text_ClaudeDefeat:
	.string "Sorry! I'm just so frustrated from\n"
	.string "not catching anything.$"

Route21_South_Text_ClaudePostBattle:
	.string "Sheesh, I haven't caught a thing.\n"
	.string "Could this place actually be a\l"
	.string "giant pool or something?$"

Route21_South_Text_NolanIntro:
	.string "Keep me company till I get a hit.$"

Route21_South_Text_NolanDefeat:
	.string "That burned some time.$"

Route21_South_Text_NolanPostBattle:
	.string "Oh wait!\n"
	.string "I got a bite! Yeah!$"

Route21_South_Text_JackIntro:
	.string "I caught my POKéMON at sea.$"

Route21_South_Text_JackDefeat:
	.string "Diver!!\n"
	.string "Down!!$"

Route21_South_Text_JackPostBattle:
	.string "Where'd you catch your POKéMON?$"

Route21_South_Text_JeromeIntro:
	.string "Right now, I'm in a triathlon meet.$"

Route21_South_Text_JeromeDefeat:
	.string "Pant…\n"
	.string "Pant… Pant…$"

Route21_South_Text_JeromePostBattle:
	.string "I'm beat! But, I still have the\n"
	.string "bike race and marathon left!$"

Route21_South_Text_RolandIntro:
	.string "Ahh!\n"
	.string "Feel the sun and the wind!$"

Route21_South_Text_RolandDefeat:
	.string "Yow!\n"
	.string "I lost!$"

Route21_South_Text_RolandPostBattle:
	.string "I'm sunburnt to a crisp!$"
@ END ditto:import_frlg_events
