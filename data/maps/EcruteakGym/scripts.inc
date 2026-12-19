EcruteakGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: MORTY hands over the FOGBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
EcruteakGym_EventScript_Morty::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_4_GET, EcruteakGym_EventScript_Morty_HaveBadge
	msgbox EcruteakGym_Text_Morty_Placeholder, MSGBOX_DEFAULT
	message EcruteakGym_Text_Morty_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_4_GET
	waitbuttonpress
	release
	end

EcruteakGym_EventScript_Morty_HaveBadge::
	msgbox EcruteakGym_Text_Morty_HaveBadge, MSGBOX_DEFAULT
	release
	end

EcruteakGym_Text_Morty_Placeholder:
	.string "MORTY: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the FOGBADGE.$"

EcruteakGym_Text_Morty_ReceivedBadge:
	.string "{PLAYER} received the FOGBADGE\n"
	.string "from MORTY.$"

EcruteakGym_Text_Morty_HaveBadge:
	.string "MORTY: You already have the\n"
	.string "FOGBADGE.$"
