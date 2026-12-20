
@ Project Ditto placeholder: KOGA hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
FuchsiaCity_Gym_EventScript_Koga::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_5_GET, FuchsiaCity_Gym_EventScript_Koga_HaveBadge
	msgbox FuchsiaCity_Gym_Text_Koga_Placeholder, MSGBOX_DEFAULT
	message FuchsiaCity_Gym_Text_Koga_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_5_GET
	waitbuttonpress
	release
	end

FuchsiaCity_Gym_EventScript_Koga_HaveBadge::
	msgbox FuchsiaCity_Gym_Text_Koga_HaveBadge, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_Gym_Text_Koga_Placeholder:
	.string "KOGA: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the SOULBADGE.$"

FuchsiaCity_Gym_Text_Koga_ReceivedBadge:
	.string "{PLAYER} received the SOULBADGE\n"
	.string "from KOGA.$"

FuchsiaCity_Gym_Text_Koga_HaveBadge:
	.string "KOGA: You already have the\n"
	.string "SOULBADGE.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity_Gym, translated by tools/ditto/import_frlg_events.py.

FuchsiaCity_Gym_MapScripts::
	.byte 0

FuchsiaCity_Gym_EventScript_Kayden::
	trainerbattle_single TRAINER_KANTO_JUGGLER_KAYDEN, FuchsiaCity_Gym_Text_KaydenIntro, FuchsiaCity_Gym_Text_KaydenDefeat
	msgbox FuchsiaCity_Gym_Text_KaydenPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Shawn::
	trainerbattle_single TRAINER_KANTO_JUGGLER_SHAWN, FuchsiaCity_Gym_Text_ShawnIntro, FuchsiaCity_Gym_Text_ShawnDefeat
	msgbox FuchsiaCity_Gym_Text_ShawnPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Kirk::
	trainerbattle_single TRAINER_KANTO_JUGGLER_KIRK, FuchsiaCity_Gym_Text_KirkIntro, FuchsiaCity_Gym_Text_KirkDefeat
	msgbox FuchsiaCity_Gym_Text_KirkPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Edgar::
	trainerbattle_single TRAINER_KANTO_TAMER_EDGAR, FuchsiaCity_Gym_Text_EdgarIntro, FuchsiaCity_Gym_Text_EdgarDefeat
	msgbox FuchsiaCity_Gym_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Phil::
	trainerbattle_single TRAINER_KANTO_TAMER_PHIL, FuchsiaCity_Gym_Text_PhilIntro, FuchsiaCity_Gym_Text_PhilDefeat
	msgbox FuchsiaCity_Gym_Text_PhilPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Nate::
	trainerbattle_single TRAINER_KANTO_JUGGLER_NATE, FuchsiaCity_Gym_Text_NateIntro, FuchsiaCity_Gym_Text_NateDefeat
	msgbox FuchsiaCity_Gym_Text_NatePostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_5_GET, FuchsiaCity_Gym_EventScript_GymGuyPostVictory
	msgbox FuchsiaCity_Gym_Text_GymGuyAdvice
	release
	end

FuchsiaCity_Gym_EventScript_GymGuyPostVictory::
	msgbox FuchsiaCity_Gym_Text_GymGuyPostVictory
	release
	end

FuchsiaCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE_KANTO_5_GET, FuchsiaCity_Gym_EventScript_GymStatuePostVictory
	msgbox FuchsiaCity_Gym_Text_GymStatue
	releaseall
	end

FuchsiaCity_Gym_EventScript_GymStatuePostVictory::
	msgbox FuchsiaCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

FuchsiaCity_Gym_Text_KaydenIntro:
	.string "Strength isn't the key for POKéMON.\n"
	.string "Do you understand this?\p"
	.string "POKéMON is about strategy!\p"
	.string "I'll show you how strategy can\n"
	.string "beat brute strength.$"

FuchsiaCity_Gym_Text_KaydenDefeat:
	.string "What?\n"
	.string "Extraordinary!$"

FuchsiaCity_Gym_Text_KaydenPostBattle:
	.string "So, you mix brawn with brains?\n"
	.string "Good strategy!\p"
	.string "That's remarkable for a child\n"
	.string "TRAINER.$"

FuchsiaCity_Gym_Text_ShawnIntro:
	.string "Master KOGA comes from a long line\n"
	.string "of ninjas.\p"
	.string "What did you descend from?$"

FuchsiaCity_Gym_Text_ShawnDefeat:
	.string "You're more skilled than I'd\n"
	.string "thought!$"

FuchsiaCity_Gym_Text_ShawnPostBattle:
	.string "Where there is light, there is\n"
	.string "shadow!\p"
	.string "Light and shadow!\n"
	.string "Which do you choose?$"

FuchsiaCity_Gym_Text_KirkIntro:
	.string "I was a magician once upon a time.\p"
	.string "But I dreamt of becoming a ninja,\n"
	.string "so I joined this GYM.$"

FuchsiaCity_Gym_Text_KirkDefeat:
	.string "I'm done for!$"

FuchsiaCity_Gym_Text_KirkPostBattle:
	.string "Even though I've lost, I will keep\n"
	.string "training according to the teachings\l"
	.string "of KOGA, my ninja master.$"

FuchsiaCity_Gym_Text_EdgarIntro:
	.string "I also study the way of the ninja\n"
	.string "with Master KOGA!\p"
	.string "Ninja have a long history of using\n"
	.string "animals!$"

FuchsiaCity_Gym_Text_EdgarDefeat:
	.string "Awoo!$"

FuchsiaCity_Gym_Text_EdgarPostBattle:
	.string "I still have much to learn.$"

FuchsiaCity_Gym_Text_PhilIntro:
	.string "Stop right there!\p"
	.string "The famed invisible walls of\n"
	.string "FUCHSIA GYM have you frustrated?$"

FuchsiaCity_Gym_Text_PhilDefeat:
	.string "Whoa!\n"
	.string "You've got it!$"

FuchsiaCity_Gym_Text_PhilPostBattle:
	.string "You impressed me!\n"
	.string "Here's a hint!\p"
	.string "Look very closely for gaps in the\n"
	.string "invisible walls!$"

FuchsiaCity_Gym_Text_NateIntro:
	.string "Let's see you beat my special\n"
	.string "techniques!$"

FuchsiaCity_Gym_Text_NateDefeat:
	.string "You had me fooled!$"

FuchsiaCity_Gym_Text_NatePostBattle:
	.string "I like poison and sleep techniques,\n"
	.string "as they linger after battle!$"

FuchsiaCity_Gym_Text_GymGuyAdvice:
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "FUCHSIA GYM is a tricked-up place.\n"
	.string "It's riddled with invisible walls!\p"
	.string "KOGA might appear close, but he's\n"
	.string "blocked off.\p"
	.string "You have to find gaps in the walls\n"
	.string "to reach him.$"

FuchsiaCity_Gym_Text_GymGuyPostVictory:
	.string "It's amazing how ninja can terrify,\n"
	.string "even now!$"

FuchsiaCity_Gym_Text_GymStatue:
	.string "FUCHSIA POKéMON GYM\n"
	.string "LEADER: KOGA\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}$"

FuchsiaCity_Gym_Text_GymStatuePlayerWon:
	.string "FUCHSIA POKéMON GYM\n"
	.string "LEADER: KOGA\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}, {PLAYER}$"
@ END ditto:import_frlg_events
