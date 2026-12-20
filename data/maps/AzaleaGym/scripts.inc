AzaleaGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: BUGSY hands over the HIVEBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
AzaleaGym_EventScript_Bugsy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_2_GET, AzaleaGym_EventScript_Bugsy_HaveBadge
	msgbox AzaleaGym_Text_Bugsy_Placeholder, MSGBOX_DEFAULT
	message AzaleaGym_Text_Bugsy_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_2_GET
	waitbuttonpress
	release
	end

AzaleaGym_EventScript_Bugsy_HaveBadge::
	msgbox AzaleaGym_Text_Bugsy_HaveBadge, MSGBOX_DEFAULT
	release
	end

AzaleaGym_Text_Bugsy_Placeholder:
	.string "BUGSY: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the HIVEBADGE.$"

AzaleaGym_Text_Bugsy_ReceivedBadge:
	.string "{PLAYER} received the HIVEBADGE\n"
	.string "from BUGSY.$"

AzaleaGym_Text_Bugsy_HaveBadge:
	.string "BUGSY: You already have the\n"
	.string "HIVEBADGE.$"
