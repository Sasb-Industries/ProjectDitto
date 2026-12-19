FuchsiaCity_Gym_MapScripts::
	.byte 0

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
