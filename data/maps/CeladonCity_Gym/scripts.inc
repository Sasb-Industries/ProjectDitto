
@ Project Ditto placeholder: ERIKA hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
CeladonCity_Gym_EventScript_Erika::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_4_GET, CeladonCity_Gym_EventScript_Erika_HaveBadge
	msgbox CeladonCity_Gym_Text_Erika_Placeholder, MSGBOX_DEFAULT
	message CeladonCity_Gym_Text_Erika_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_4_GET
	waitbuttonpress
	release
	end

CeladonCity_Gym_EventScript_Erika_HaveBadge::
	msgbox CeladonCity_Gym_Text_Erika_HaveBadge, MSGBOX_DEFAULT
	release
	end

CeladonCity_Gym_Text_Erika_Placeholder:
	.string "ERIKA: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the RAINBOWBADGE.$"

CeladonCity_Gym_Text_Erika_ReceivedBadge:
	.string "{PLAYER} received the RAINBOWBADGE\n"
	.string "from ERIKA.$"

CeladonCity_Gym_Text_Erika_HaveBadge:
	.string "ERIKA: You already have the\n"
	.string "RAINBOWBADGE.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Gym, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Gym_MapScripts::
	.byte 0

CeladonCity_Gym_EventScript_Kay::
	trainerbattle_single TRAINER_KANTO_LASS_KAY, CeladonCity_Gym_Text_KayIntro, CeladonCity_Gym_Text_KayDefeat
	msgbox CeladonCity_Gym_Text_KayPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Bridget::
	trainerbattle_single TRAINER_KANTO_BEAUTY_BRIDGET, CeladonCity_Gym_Text_BridgetIntro, CeladonCity_Gym_Text_BridgetDefeat
	msgbox CeladonCity_Gym_Text_BridgetPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Tina::
	trainerbattle_single TRAINER_KANTO_PICNICKER_TINA, CeladonCity_Gym_Text_TinaIntro, CeladonCity_Gym_Text_TinaDefeat
	msgbox CeladonCity_Gym_Text_TinaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Tamia::
	trainerbattle_single TRAINER_KANTO_BEAUTY_TAMIA, CeladonCity_Gym_Text_TamiaIntro, CeladonCity_Gym_Text_TamiaDefeat
	msgbox CeladonCity_Gym_Text_TamiaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Lori::
	trainerbattle_single TRAINER_KANTO_BEAUTY_LORI, CeladonCity_Gym_Text_LoriIntro, CeladonCity_Gym_Text_LoriDefeat
	msgbox CeladonCity_Gym_Text_LoriPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Lisa::
	trainerbattle_single TRAINER_KANTO_LASS_LISA, CeladonCity_Gym_Text_LisaIntro, CeladonCity_Gym_Text_LisaDefeat
	msgbox CeladonCity_Gym_Text_LisaPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_Mary::
	trainerbattle_single TRAINER_KANTO_COOLTRAINER_MARY, CeladonCity_Gym_Text_MaryIntro, CeladonCity_Gym_Text_MaryDefeat
	msgbox CeladonCity_Gym_Text_MaryPostBattle, MSGBOX_AUTOCLOSE
	end

CeladonCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE_KANTO_4_GET, CeladonCity_Gym_EventScript_GymStatuePostVictory
	msgbox CeladonCity_Gym_Text_GymStatue
	releaseall
	end

CeladonCity_Gym_EventScript_GymStatuePostVictory::
	msgbox CeladonCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

CeladonCity_Gym_Text_KayIntro:
	.string "I should tell you about this GYM.\p"
	.string "Only real ladies are allowed in\n"
	.string "here!$"

CeladonCity_Gym_Text_KayDefeat:
	.string "You're too rough!$"

CeladonCity_Gym_Text_KayPostBattle:
	.string "Bleaah!\n"
	.string "I hope ERIKA wipes you out!$"

CeladonCity_Gym_Text_BridgetIntro:
	.string "Oh, welcome.\n"
	.string "I was getting bored.$"

CeladonCity_Gym_Text_BridgetDefeat:
	.string "My makeup!$"

CeladonCity_Gym_Text_BridgetPostBattle:
	.string "GRASS-type POKéMON are tough\n"
	.string "against the WATER type.\p"
	.string "They also have an edge on ROCK-\n"
	.string "and GROUND-type POKéMON.$"

CeladonCity_Gym_Text_TinaIntro:
	.string "…Weren't you peeking in here\n"
	.string "earlier?$"

CeladonCity_Gym_Text_TinaDefeat:
	.string "You're an eye-opener!$"

CeladonCity_Gym_Text_TinaPostBattle:
	.string "Oh, you were looking at ERIKA…\n"
	.string "You weren't looking at me…$"

CeladonCity_Gym_Text_TamiaIntro:
	.string "Look, look!\n"
	.string "See my POKéMON!\p"
	.string "I like the GRASS type.\n"
	.string "I like how they're easy to raise.$"

CeladonCity_Gym_Text_TamiaDefeat:
	.string "No!$"

CeladonCity_Gym_Text_TamiaPostBattle:
	.string "We only use GRASS-type POKéMON at\n"
	.string "our GYM.\p"
	.string "Why? We also use them for making\n"
	.string "flower arrangements!$"

CeladonCity_Gym_Text_LoriIntro:
	.string "Pleased to meet you.\n"
	.string "My hobby is POKéMON training.$"

CeladonCity_Gym_Text_LoriDefeat:
	.string "Oh!\n"
	.string "Splendid!$"

CeladonCity_Gym_Text_LoriPostBattle:
	.string "I have a blind date coming up.\n"
	.string "I have to learn to be polite,\l"
	.string "especially if I have to battle.$"

CeladonCity_Gym_Text_LisaIntro:
	.string "Oh, hey!\p"
	.string "We don't like BUG- or FIRE-type\n"
	.string "POKéMON in here!$"

CeladonCity_Gym_Text_LisaDefeat:
	.string "Oh!\n"
	.string "You!$"

CeladonCity_Gym_Text_LisaPostBattle:
	.string "Our LEADER ERIKA might be quiet,\n"
	.string "but she's famous around here.$"

CeladonCity_Gym_Text_MaryIntro:
	.string "Welcome to CELADON GYM!\p"
	.string "You'd better not underestimate\n"
	.string "the nice ladies here.$"

CeladonCity_Gym_Text_MaryDefeat:
	.string "Oh!\n"
	.string "Beaten!$"

CeladonCity_Gym_Text_MaryPostBattle:
	.string "I didn't bring my best POKéMON.\n"
	.string "Wait until next time!$"

CeladonCity_Gym_Text_GymStatue:
	.string "CELADON POKéMON GYM\n"
	.string "LEADER: ERIKA\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}$"

CeladonCity_Gym_Text_GymStatuePlayerWon:
	.string "CELADON POKéMON GYM\n"
	.string "LEADER: ERIKA\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}, {PLAYER}$"
@ END ditto:import_frlg_events
