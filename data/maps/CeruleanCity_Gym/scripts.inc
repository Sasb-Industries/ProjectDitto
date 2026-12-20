
@ Project Ditto placeholder: MISTY hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
CeruleanCity_Gym_EventScript_Misty::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_2_GET, CeruleanCity_Gym_EventScript_Misty_HaveBadge
	msgbox CeruleanCity_Gym_Text_Misty_Placeholder, MSGBOX_DEFAULT
	message CeruleanCity_Gym_Text_Misty_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_2_GET
	waitbuttonpress
	release
	end

CeruleanCity_Gym_EventScript_Misty_HaveBadge::
	msgbox CeruleanCity_Gym_Text_Misty_HaveBadge, MSGBOX_DEFAULT
	release
	end

CeruleanCity_Gym_Text_Misty_Placeholder:
	.string "MISTY: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the CASCADEBADGE.$"

CeruleanCity_Gym_Text_Misty_ReceivedBadge:
	.string "{PLAYER} received the CASCADEBADGE\n"
	.string "from MISTY.$"

CeruleanCity_Gym_Text_Misty_HaveBadge:
	.string "MISTY: You already have the\n"
	.string "CASCADEBADGE.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity_Gym, translated by tools/ditto/import_frlg_events.py.

CeruleanCity_Gym_MapScripts::
	.byte 0

CeruleanCity_Gym_EventScript_Luis::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_LUIS, CeruleanCity_Gym_Text_LuisIntro, CeruleanCity_Gym_Text_LuisDefeat
	msgbox CeruleanCity_Gym_Text_LuisPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_Diana::
	trainerbattle_single TRAINER_KANTO_PICNICKER_DIANA, CeruleanCity_Gym_Text_DianaIntro, CeruleanCity_Gym_Text_DianaDefeat
	msgbox CeruleanCity_Gym_Text_DianaPostBattle, MSGBOX_AUTOCLOSE
	end

CeruleanCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_2_GET, CeruleanCity_Gym_EventScript_GymGuyPostVictory
	msgbox CeruleanCity_Gym_Text_GymGuyAdvice
	release
	end

CeruleanCity_Gym_EventScript_GymGuyPostVictory::
	msgbox CeruleanCity_Gym_Text_WeMakePrettyGoodTeam
	release
	end

CeruleanCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE_KANTO_2_GET, CeruleanCity_Gym_EventScript_GymStatuePostVictory
	msgbox CeruleanCity_Gym_Text_GymStatue
	releaseall
	end

CeruleanCity_Gym_EventScript_GymStatuePostVictory::
	msgbox CeruleanCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

CeruleanCity_Gym_Text_LuisIntro:
	.string "Splash!\p"
	.string "I'm first up!\n"
	.string "Let's do it!$"

CeruleanCity_Gym_Text_LuisDefeat:
	.string "That can't be!$"

CeruleanCity_Gym_Text_LuisPostBattle:
	.string "MISTY is a TRAINER who's going to\n"
	.string "keep improving.\p"
	.string "She won't lose to someone like you!$"

CeruleanCity_Gym_Text_DianaIntro:
	.string "What? You?\n"
	.string "I'm more than good enough for you!\p"
	.string "MISTY won't have to be bothered.$"

CeruleanCity_Gym_Text_DianaDefeat:
	.string "You overwhelmed me!$"

CeruleanCity_Gym_Text_DianaPostBattle:
	.string "You have to face other TRAINERS\n"
	.string "to see how good you really are.$"

CeruleanCity_Gym_Text_GymGuyAdvice:
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "Let me give you some advice!\p"
	.string "The LEADER, MISTY, is a pro who\n"
	.string "uses WATER-type POKéMON.\p"
	.string "You can drain all their water with\n"
	.string "GRASS-type POKéMON.\p"
	.string "Or, you might use ELECTRIC-type\n"
	.string "POKéMON and zap them!$"

CeruleanCity_Gym_Text_WeMakePrettyGoodTeam:
	.string "You beat MISTY!\n"
	.string "See, what'd I tell ya?\p"
	.string "You and me, kid, we make a pretty\n"
	.string "darn-good team!$"

CeruleanCity_Gym_Text_GymStatue:
	.string "CERULEAN POKéMON GYM\n"
	.string "LEADER: MISTY\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}$"

CeruleanCity_Gym_Text_GymStatuePlayerWon:
	.string "CERULEAN POKéMON GYM\n"
	.string "LEADER: MISTY\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}, {PLAYER}$"
@ END ditto:import_frlg_events
