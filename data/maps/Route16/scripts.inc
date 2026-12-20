@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route16, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME Route16_OnResume; MAP_SCRIPT_ON_TRANSITION Route16_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE Route16_OnWarp

Route16_MapScripts::
	.byte 0

Route16_EventScript_Lao::
	trainerbattle_single TRAINER_KANTO_BIKER_LAO, Route16_Text_LaoIntro, Route16_Text_LaoDefeat
	msgbox Route16_Text_LaoPostBattle, MSGBOX_AUTOCLOSE
	end

Route16_EventScript_Koji::
	trainerbattle_single TRAINER_KANTO_CUE_BALL_KOJI, Route16_Text_KojiIntro, Route16_Text_KojiDefeat
	msgbox Route16_Text_KojiPostBattle, MSGBOX_AUTOCLOSE
	end

Route16_EventScript_Luke::
	trainerbattle_single TRAINER_KANTO_CUE_BALL_LUKE, Route16_Text_LukeIntro, Route16_Text_LukeDefeat
	msgbox Route16_Text_LukePostBattle, MSGBOX_AUTOCLOSE
	end

Route16_EventScript_Ruben::
	trainerbattle_single TRAINER_KANTO_BIKER_RUBEN, Route16_Text_RubenIntro, Route16_Text_RubenDefeat
	msgbox Route16_Text_RubenPostBattle, MSGBOX_AUTOCLOSE
	end

Route16_EventScript_Hideo::
	trainerbattle_single TRAINER_KANTO_BIKER_HIDEO, Route16_Text_HideoIntro, Route16_Text_HideoDefeat
	msgbox Route16_Text_HideoPostBattle, MSGBOX_AUTOCLOSE
	end

Route16_EventScript_Camron::
	trainerbattle_single TRAINER_KANTO_CUE_BALL_CAMRON, Route16_Text_CamronIntro, Route16_Text_CamronDefeat
	msgbox Route16_Text_CamronPostBattle, MSGBOX_AUTOCLOSE
	end

Route16_EventScript_Lea::
	trainerbattle_double TRAINER_KANTO_YOUNG_COUPLE_LEA_JED, Route16_Text_LeaIntro, Route16_Text_LeaDefeat, Route16_Text_LeaNotEnoughMons
	msgbox Route16_Text_LeaPostBattle, MSGBOX_AUTOCLOSE
	end

Route16_EventScript_Jed::
	trainerbattle_double TRAINER_KANTO_YOUNG_COUPLE_LEA_JED, Route16_Text_JedIntro, Route16_Text_JedDefeat, Route16_Text_JedNotEnoughMons
	msgbox Route16_Text_JedPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed Route16_EventScript_Snorlax)
Route16_EventScript_Snorlax::
	msgbox Route16_Text_WantToUsePokeFlute_Placeholder, MSGBOX_NPC
	end

Route16_EventScript_RouteSign::
	msgbox Route16_Text_RouteSign, MSGBOX_SIGN
	end

Route16_EventScript_CyclingRoadSign::
	msgbox Route16_Text_CyclingRoadSign, MSGBOX_SIGN
	end

Route16_Text_LaoIntro:
	.string "What do you want?$"

Route16_Text_LaoDefeat:
	.string "Don't you dare laugh!$"

Route16_Text_LaoPostBattle:
	.string "We like just hanging here.\n"
	.string "What's it to you?$"

Route16_Text_KojiIntro:
	.string "Nice BIKE!\n"
	.string "Hand it over!$"

Route16_Text_KojiDefeat:
	.string "Knockout!$"

Route16_Text_KojiPostBattle:
	.string "Forget it, who needs your BIKE!$"

Route16_Text_LukeIntro:
	.string "Come out and play, little mouse!$"

Route16_Text_LukeDefeat:
	.string "You little rat!$"

Route16_Text_LukePostBattle:
	.string "I hate losing!\n"
	.string "Get out of my face!$"

Route16_Text_RubenIntro:
	.string "Hey, there!\n"
	.string "Let's have ourselves a good time!$"

Route16_Text_RubenDefeat:
	.string "Don't make me mad!$"

Route16_Text_RubenPostBattle:
	.string "I get my kicks by harassing people\n"
	.string "with my stinking POKéMON.\p"
	.string "They're great for startling people.\n"
	.string "And, they bite, too.$"

Route16_Text_HideoIntro:
	.string "Hey, you just bumped me!$"

Route16_Text_HideoDefeat:
	.string "Kaboom!$"

Route16_Text_HideoPostBattle:
	.string "We'll always be hanging around here\n"
	.string "even if you don't like it.\p"
	.string "You can detour to VERMILION from\n"
	.string "FUCHSIA going along the coast.$"

Route16_Text_CamronIntro:
	.string "I'm feeling hungry and mean!\n"
	.string "I need a punching bag!$"

Route16_Text_CamronDefeat:
	.string "Bad, bad, bad!$"

Route16_Text_CamronPostBattle:
	.string "If I'm going to have POKéMON, they\n"
	.string "may as well be ferocious.\p"
	.string "I'd use them to leave my enemies\n"
	.string "in tatters.$"

Route16_Text_LeaIntro:
	.string "LEA: Sometimes, the intensity of\n"
	.string "our love scares me.$"

Route16_Text_LeaDefeat:
	.string "LEA: Ohh! But JED looks cool\n"
	.string "even in a loss!$"

Route16_Text_LeaNotEnoughMons:
	.string "LEA: Oh, you don't have two\n"
	.string "POKéMON with you?\p"
	.string "Doesn't it feel lonely for you or\n"
	.string "your POKéMON?$"

Route16_Text_LeaPostBattle:
	.string "LEA: Ehehe, I'm sorry.\n"
	.string "JED is so cool.$"

Route16_Text_JedIntro:
	.string "JED: Our love knows no bounds.\n"
	.string "We're in love and we show it!$"

Route16_Text_JedDefeat:
	.string "JED: Oh, no!\n"
	.string "My love has seen me as a loser!$"

Route16_Text_JedNotEnoughMons:
	.string "JED: You have just one POKéMON?\n"
	.string "Is there no love in your heart?$"

Route16_Text_JedPostBattle:
	.string "JED: Listen, LEA.\n"
	.string "You need to focus less on me.$"

Route16_Text_WantToUsePokeFlute_Placeholder:
	.string "Want to use the POKé FLUTE?$"

Route16_Text_RouteSign:
	.string "ROUTE 16\n"
	.string "CELADON CITY - FUCHSIA CITY$"

Route16_Text_CyclingRoadSign:
	.string "Enjoy the slope!\n"
	.string "CYCLING ROAD$"
@ END ditto:import_frlg_events
