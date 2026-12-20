
@ Project Ditto placeholder: BROCK hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
PewterCity_Gym_EventScript_Brock::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_1_GET, PewterCity_Gym_EventScript_Brock_HaveBadge
	msgbox PewterCity_Gym_Text_Brock_Placeholder, MSGBOX_DEFAULT
	message PewterCity_Gym_Text_Brock_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_1_GET
	waitbuttonpress
	release
	end

PewterCity_Gym_EventScript_Brock_HaveBadge::
	msgbox PewterCity_Gym_Text_Brock_HaveBadge, MSGBOX_DEFAULT
	release
	end

PewterCity_Gym_Text_Brock_Placeholder:
	.string "BROCK: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the BOULDERBADGE.$"

PewterCity_Gym_Text_Brock_ReceivedBadge:
	.string "{PLAYER} received the BOULDERBADGE\n"
	.string "from BROCK.$"

PewterCity_Gym_Text_Brock_HaveBadge:
	.string "BROCK: You already have the\n"
	.string "BOULDERBADGE.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PewterCity_Gym, translated by tools/ditto/import_frlg_events.py.

PewterCity_Gym_MapScripts::
	.byte 0

PewterCity_Gym_EventScript_Liam::
	trainerbattle_single TRAINER_KANTO_CAMPER_LIAM, PewterCity_Gym_Text_LiamIntro, PewterCity_Gym_Text_LiamDefeat
	msgbox PewterCity_Gym_Text_LiamPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on a story flag: goto_if_set; FireRed PewterCity_Gym_EventScript_GymGuy)
PewterCity_Gym_EventScript_GymGuy::
	msgbox PewterCity_Gym_Text_LetMeTakeYouToTheTop_Placeholder, MSGBOX_NPC
	end

PewterCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE_KANTO_1_GET, PewterCity_Gym_EventScript_GymStatuePostVictory
	msgbox PewterCity_Gym_Text_GymStatue
	releaseall
	end

PewterCity_Gym_EventScript_GymStatuePostVictory::
	msgbox PewterCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

PewterCity_Gym_Text_LiamIntro:
	.string "Stop right there, kid!\p"
	.string "You're ten thousand light-years \n"
	.string "from facing BROCK!$"

PewterCity_Gym_Text_LiamDefeat:
	.string "Darn!\p"
	.string "Light-years isn't time…\n"
	.string "It measures distance!$"

PewterCity_Gym_Text_LiamPostBattle:
	.string "You're pretty hot.\n"
	.string "…But not as hot as BROCK!$"

PewterCity_Gym_Text_LetMeTakeYouToTheTop_Placeholder:
	.string "Hiya!\n"
	.string "Do you want to dream big?$"

PewterCity_Gym_Text_GymStatue:
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}$"

PewterCity_Gym_Text_GymStatuePlayerWon:
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}, {PLAYER}$"
@ END ditto:import_frlg_events
