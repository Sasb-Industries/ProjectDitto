PewterCity_Gym_MapScripts::
	.byte 0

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
