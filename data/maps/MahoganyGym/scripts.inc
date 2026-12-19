MahoganyGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: PRYCE hands over the GLACIERBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
MahoganyGym_EventScript_Pryce::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_7_GET, MahoganyGym_EventScript_Pryce_HaveBadge
	msgbox MahoganyGym_Text_Pryce_Placeholder, MSGBOX_DEFAULT
	message MahoganyGym_Text_Pryce_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_7_GET
	waitbuttonpress
	release
	end

MahoganyGym_EventScript_Pryce_HaveBadge::
	msgbox MahoganyGym_Text_Pryce_HaveBadge, MSGBOX_DEFAULT
	release
	end

MahoganyGym_Text_Pryce_Placeholder:
	.string "PRYCE: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the GLACIERBADGE.$"

MahoganyGym_Text_Pryce_ReceivedBadge:
	.string "{PLAYER} received the GLACIERBADGE\n"
	.string "from PRYCE.$"

MahoganyGym_Text_Pryce_HaveBadge:
	.string "PRYCE: You already have the\n"
	.string "GLACIERBADGE.$"
