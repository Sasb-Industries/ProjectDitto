CianwoodGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: CHUCK hands over the STORMBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
CianwoodGym_EventScript_Chuck::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_5_GET, CianwoodGym_EventScript_Chuck_HaveBadge
	msgbox CianwoodGym_Text_Chuck_Placeholder, MSGBOX_DEFAULT
	message CianwoodGym_Text_Chuck_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_5_GET
	waitbuttonpress
	release
	end

CianwoodGym_EventScript_Chuck_HaveBadge::
	msgbox CianwoodGym_Text_Chuck_HaveBadge, MSGBOX_DEFAULT
	release
	end

CianwoodGym_Text_Chuck_Placeholder:
	.string "CHUCK: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the STORMBADGE.$"

CianwoodGym_Text_Chuck_ReceivedBadge:
	.string "{PLAYER} received the STORMBADGE\n"
	.string "from CHUCK.$"

CianwoodGym_Text_Chuck_HaveBadge:
	.string "CHUCK: You already have the\n"
	.string "STORMBADGE.$"
