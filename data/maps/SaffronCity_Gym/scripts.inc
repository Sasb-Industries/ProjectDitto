SaffronCity_Gym_MapScripts::
	.byte 0

@ Project Ditto placeholder: SABRINA hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
SaffronCity_Gym_EventScript_Sabrina::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_6_GET, SaffronCity_Gym_EventScript_Sabrina_HaveBadge
	msgbox SaffronCity_Gym_Text_Sabrina_Placeholder, MSGBOX_DEFAULT
	message SaffronCity_Gym_Text_Sabrina_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_6_GET
	waitbuttonpress
	release
	end

SaffronCity_Gym_EventScript_Sabrina_HaveBadge::
	msgbox SaffronCity_Gym_Text_Sabrina_HaveBadge, MSGBOX_DEFAULT
	release
	end

SaffronCity_Gym_Text_Sabrina_Placeholder:
	.string "SABRINA: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the MARSHBADGE.$"

SaffronCity_Gym_Text_Sabrina_ReceivedBadge:
	.string "{PLAYER} received the MARSHBADGE\n"
	.string "from SABRINA.$"

SaffronCity_Gym_Text_Sabrina_HaveBadge:
	.string "SABRINA: You already have the\n"
	.string "MARSHBADGE.$"
