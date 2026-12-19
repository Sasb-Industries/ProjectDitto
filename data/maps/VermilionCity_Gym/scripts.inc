VermilionCity_Gym_MapScripts::
	.byte 0

@ Project Ditto placeholder: LT. SURGE hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
@ Stands south of the electric barrier at (5, 8): the barrier tiles are closed in the imported
@ layout and the trash-can switch puzzle is not scripted, so FireRed's spot (5, 2) is unreachable.
VermilionCity_Gym_EventScript_LtSurge::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_3_GET, VermilionCity_Gym_EventScript_LtSurge_HaveBadge
	msgbox VermilionCity_Gym_Text_LtSurge_Placeholder, MSGBOX_DEFAULT
	message VermilionCity_Gym_Text_LtSurge_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_3_GET
	waitbuttonpress
	release
	end

VermilionCity_Gym_EventScript_LtSurge_HaveBadge::
	msgbox VermilionCity_Gym_Text_LtSurge_HaveBadge, MSGBOX_DEFAULT
	release
	end

VermilionCity_Gym_Text_LtSurge_Placeholder:
	.string "LT. SURGE: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the THUNDERBADGE.$"

VermilionCity_Gym_Text_LtSurge_ReceivedBadge:
	.string "{PLAYER} received the THUNDERBADGE\n"
	.string "from LT. SURGE.$"

VermilionCity_Gym_Text_LtSurge_HaveBadge:
	.string "LT. SURGE: You already have the\n"
	.string "THUNDERBADGE.$"
