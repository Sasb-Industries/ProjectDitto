GoldenrodGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: WHITNEY hands over the PLAINBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
GoldenrodGym_EventScript_Whitney::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_3_GET, GoldenrodGym_EventScript_Whitney_HaveBadge
	msgbox GoldenrodGym_Text_Whitney_Placeholder, MSGBOX_DEFAULT
	message GoldenrodGym_Text_Whitney_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_3_GET
	waitbuttonpress
	release
	end

GoldenrodGym_EventScript_Whitney_HaveBadge::
	msgbox GoldenrodGym_Text_Whitney_HaveBadge, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_Text_Whitney_Placeholder:
	.string "WHITNEY: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the PLAINBADGE.$"

GoldenrodGym_Text_Whitney_ReceivedBadge:
	.string "{PLAYER} received the PLAINBADGE\n"
	.string "from WHITNEY.$"

GoldenrodGym_Text_Whitney_HaveBadge:
	.string "WHITNEY: You already have the\n"
	.string "PLAINBADGE.$"
