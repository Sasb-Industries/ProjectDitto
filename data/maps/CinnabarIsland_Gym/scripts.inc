
@ Project Ditto placeholder: BLAINE hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
@ Stands in the first quiz room at (24, 10): the quiz doors are closed in the imported layout
@ and the quiz machines are not scripted, so FireRed's spot (5, 4) is unreachable.
CinnabarIsland_Gym_EventScript_Blaine::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_7_GET, CinnabarIsland_Gym_EventScript_Blaine_HaveBadge
	msgbox CinnabarIsland_Gym_Text_Blaine_Placeholder, MSGBOX_DEFAULT
	message CinnabarIsland_Gym_Text_Blaine_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_7_GET
	waitbuttonpress
	release
	end

CinnabarIsland_Gym_EventScript_Blaine_HaveBadge::
	msgbox CinnabarIsland_Gym_Text_Blaine_HaveBadge, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_Gym_Text_Blaine_Placeholder:
	.string "BLAINE: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the VOLCANOBADGE.$"

CinnabarIsland_Gym_Text_Blaine_ReceivedBadge:
	.string "{PLAYER} received the VOLCANOBADGE\n"
	.string "from BLAINE.$"

CinnabarIsland_Gym_Text_Blaine_HaveBadge:
	.string "BLAINE: You already have the\n"
	.string "VOLCANOBADGE.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_Gym, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD CinnabarIsland_Gym_OnLoad

CinnabarIsland_Gym_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed CinnabarIsland_Gym_EventScript_Quinn)
CinnabarIsland_Gym_EventScript_Quinn::
	msgbox CinnabarIsland_Gym_Text_QuinnIntro_Placeholder, MSGBOX_NPC
	end

CinnabarIsland_Gym_EventScript_Erik::
	trainerbattle_single TRAINER_KANTO_SUPER_NERD_ERIK, CinnabarIsland_Gym_Text_ErikIntro, CinnabarIsland_Gym_Text_ErikDefeat
	msgbox CinnabarIsland_Gym_Text_ErikPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed CinnabarIsland_Gym_EventScript_Avery)
CinnabarIsland_Gym_EventScript_Avery::
	msgbox CinnabarIsland_Gym_Text_AveryIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed CinnabarIsland_Gym_EventScript_Ramon)
CinnabarIsland_Gym_EventScript_Ramon::
	msgbox CinnabarIsland_Gym_Text_RamonIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed CinnabarIsland_Gym_EventScript_Derek)
CinnabarIsland_Gym_EventScript_Derek::
	msgbox CinnabarIsland_Gym_Text_DerekIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed CinnabarIsland_Gym_EventScript_Dusty)
CinnabarIsland_Gym_EventScript_Dusty::
	msgbox CinnabarIsland_Gym_Text_DustyIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed CinnabarIsland_Gym_EventScript_Zac)
CinnabarIsland_Gym_EventScript_Zac::
	msgbox CinnabarIsland_Gym_Text_ZacIntro_Placeholder, MSGBOX_NPC
	end

CinnabarIsland_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_7_GET, CinnabarIsland_Gym_EventScript_GymGuyPostVictory
	msgbox CinnabarIsland_Gym_Text_GymGuyAdvice
	release
	end

CinnabarIsland_Gym_EventScript_GymGuyPostVictory::
	msgbox CinnabarIsland_Gym_Text_GymGuyPostVictory
	release
	end

CinnabarIsland_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE_KANTO_7_GET, CinnabarIsland_Gym_EventScript_GymStatuePostVictory
	msgbox CinnabarIsland_Gym_Text_GymStatue
	releaseall
	end

CinnabarIsland_Gym_EventScript_GymStatuePostVictory::
	msgbox CinnabarIsland_Gym_Text_GymStatuePlayerWon
	releaseall
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz1Left)
CinnabarIsland_Gym_EventScript_Quiz1Left::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz1Right)
CinnabarIsland_Gym_EventScript_Quiz1Right::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz2Left)
CinnabarIsland_Gym_EventScript_Quiz2Left::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz2Right)
CinnabarIsland_Gym_EventScript_Quiz2Right::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz3Left)
CinnabarIsland_Gym_EventScript_Quiz3Left::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz3Right)
CinnabarIsland_Gym_EventScript_Quiz3Right::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz4Left)
CinnabarIsland_Gym_EventScript_Quiz4Left::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz4Right)
CinnabarIsland_Gym_EventScript_Quiz4Right::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz5Left)
CinnabarIsland_Gym_EventScript_Quiz5Left::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz5Right)
CinnabarIsland_Gym_EventScript_Quiz5Right::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz6Left)
CinnabarIsland_Gym_EventScript_Quiz6Left::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed CinnabarIsland_Gym_EventScript_Quiz6Right)
CinnabarIsland_Gym_EventScript_Quiz6Right::
	msgbox CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder, MSGBOX_SIGN
	end

CinnabarIsland_Gym_EventScript_BlaineFujiPhoto::
	lockall
	msgbox CinnabarIsland_Gym_Text_PhotoOfBlaineAndFuji
	releaseall
	end

CinnabarIsland_Gym_Text_QuinnIntro_Placeholder:
	.string "I was a thief, but I went straight\n"
	.string "as a TRAINER.$"

CinnabarIsland_Gym_Text_ErikIntro:
	.string "Do you know how hot POKéMON fire\n"
	.string "breath can get?$"

CinnabarIsland_Gym_Text_ErikDefeat:
	.string "Yow!\n"
	.string "Hot, hot, hot!$"

CinnabarIsland_Gym_Text_ErikPostBattle:
	.string "Fire, or to be more precise,\n"
	.string "combustion…\p"
	.string "…Oxygen in the air…\n"
	.string "Blah, blah, blah, blah…$"

CinnabarIsland_Gym_Text_AveryIntro_Placeholder:
	.string "I've studied POKéMON thoroughly.\n"
	.string "You can't win!$"

CinnabarIsland_Gym_Text_RamonIntro_Placeholder:
	.string "I like using FIRE-type POKéMON.\n"
	.string "I just do.$"

CinnabarIsland_Gym_Text_DerekIntro_Placeholder:
	.string "I know why BLAINE became a\n"
	.string "TRAINER.$"

CinnabarIsland_Gym_Text_DustyIntro_Placeholder:
	.string "I've been to many GYMS, but this\n"
	.string "one best suits my style.$"

CinnabarIsland_Gym_Text_ZacIntro_Placeholder:
	.string "Fire is weak against H2O.$"

CinnabarIsland_Gym_Text_GymGuyAdvice:
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "The hotheaded BLAINE is a FIRE\n"
	.string "POKéMON pro.\p"
	.string "Douse his spirits with water!\p"
	.string "You'd better take some\n"
	.string "BURN HEALS, too.$"

CinnabarIsland_Gym_Text_GymGuyPostVictory:
	.string "{PLAYER}!\n"
	.string "You beat that firebrand!$"

CinnabarIsland_Gym_Text_GymStatue:
	.string "CINNABAR POKéMON GYM\n"
	.string "LEADER: BLAINE\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}$"

CinnabarIsland_Gym_Text_GymStatuePlayerWon:
	.string "CINNABAR POKéMON GYM\n"
	.string "LEADER: BLAINE\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}, {PLAYER}$"

CinnabarIsland_Gym_Text_PokemonQuizRules_Placeholder:
	.string "POKéMON Quiz!$"

CinnabarIsland_Gym_Text_PhotoOfBlaineAndFuji:
	.string "It's a photo of BLAINE and\n"
	.string "MR. FUJI.\p"
	.string "They're standing shoulder to\n"
	.string "shoulder with big grins.$"
@ END ditto:import_frlg_events
