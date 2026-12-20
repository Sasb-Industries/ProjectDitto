BlackthornGym1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: CLAIR hands over the RISINGBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
@ NOT at Clair's Crystal spot (5,3): that room is reached only after Strength boulders
@ dropped from 2F fill the floor (Crystal's BlackthornGym1FBouldersCallback), which is
@ not ported. (6,6) is the nearest reachable tile, via the 2F ladder at (7,9).
BlackthornGym1F_EventScript_Clair::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_8_GET, BlackthornGym1F_EventScript_Clair_HaveBadge
	msgbox BlackthornGym1F_Text_Clair_Placeholder, MSGBOX_DEFAULT
	message BlackthornGym1F_Text_Clair_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_8_GET
	waitbuttonpress
	release
	end

BlackthornGym1F_EventScript_Clair_HaveBadge::
	msgbox BlackthornGym1F_Text_Clair_HaveBadge, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_Text_Clair_Placeholder:
	.string "CLAIR: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the RISINGBADGE.$"

BlackthornGym1F_Text_Clair_ReceivedBadge:
	.string "{PLAYER} received the RISINGBADGE\n"
	.string "from CLAIR.$"

BlackthornGym1F_Text_Clair_HaveBadge:
	.string "CLAIR: You already have the\n"
	.string "RISINGBADGE.$"
