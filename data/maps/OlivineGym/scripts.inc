OlivineGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: JASMINE hands over the MINERALBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
OlivineGym_EventScript_Jasmine::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_6_GET, OlivineGym_EventScript_Jasmine_HaveBadge
	msgbox OlivineGym_Text_Jasmine_Placeholder, MSGBOX_DEFAULT
	message OlivineGym_Text_Jasmine_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_6_GET
	waitbuttonpress
	release
	end

OlivineGym_EventScript_Jasmine_HaveBadge::
	msgbox OlivineGym_Text_Jasmine_HaveBadge, MSGBOX_DEFAULT
	release
	end

OlivineGym_Text_Jasmine_Placeholder:
	.string "JASMINE: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the MINERALBADGE.$"

OlivineGym_Text_Jasmine_ReceivedBadge:
	.string "{PLAYER} received the MINERALBADGE\n"
	.string "from JASMINE.$"

OlivineGym_Text_Jasmine_HaveBadge:
	.string "JASMINE: You already have the\n"
	.string "MINERALBADGE.$"
