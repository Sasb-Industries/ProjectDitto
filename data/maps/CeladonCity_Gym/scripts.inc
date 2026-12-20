CeladonCity_Gym_MapScripts::
	.byte 0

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
