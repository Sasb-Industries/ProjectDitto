VioletGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: FALKNER hands over the ZEPHYRBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
VioletGym_EventScript_Falkner::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_1_GET, VioletGym_EventScript_Falkner_HaveBadge
	msgbox VioletGym_Text_Falkner_Placeholder, MSGBOX_DEFAULT
	message VioletGym_Text_Falkner_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_1_GET
	waitbuttonpress
	release
	end

VioletGym_EventScript_Falkner_HaveBadge::
	msgbox VioletGym_Text_Falkner_HaveBadge, MSGBOX_DEFAULT
	release
	end

VioletGym_Text_Falkner_Placeholder:
	.string "FALKNER: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the ZEPHYRBADGE.$"

VioletGym_Text_Falkner_ReceivedBadge:
	.string "{PLAYER} received the ZEPHYRBADGE\n"
	.string "from FALKNER.$"

VioletGym_Text_Falkner_HaveBadge:
	.string "FALKNER: You already have the\n"
	.string "ZEPHYRBADGE.$"
