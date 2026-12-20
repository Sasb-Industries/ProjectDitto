ViridianCity_Gym_MapScripts::
	.byte 0

@ Project Ditto placeholder: GIOVANNI hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
ViridianCity_Gym_EventScript_Giovanni::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_8_GET, ViridianCity_Gym_EventScript_Giovanni_HaveBadge
	msgbox ViridianCity_Gym_Text_Giovanni_Placeholder, MSGBOX_DEFAULT
	message ViridianCity_Gym_Text_Giovanni_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_8_GET
	waitbuttonpress
	release
	end

ViridianCity_Gym_EventScript_Giovanni_HaveBadge::
	msgbox ViridianCity_Gym_Text_Giovanni_HaveBadge, MSGBOX_DEFAULT
	release
	end

ViridianCity_Gym_Text_Giovanni_Placeholder:
	.string "GIOVANNI: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the EARTHBADGE.$"

ViridianCity_Gym_Text_Giovanni_ReceivedBadge:
	.string "{PLAYER} received the EARTHBADGE\n"
	.string "from GIOVANNI.$"

ViridianCity_Gym_Text_Giovanni_HaveBadge:
	.string "GIOVANNI: You already have the\n"
	.string "EARTHBADGE.$"
