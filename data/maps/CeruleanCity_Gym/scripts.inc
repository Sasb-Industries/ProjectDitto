CeruleanCity_Gym_MapScripts::
	.byte 0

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
