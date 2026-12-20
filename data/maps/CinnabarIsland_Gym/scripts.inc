CinnabarIsland_Gym_MapScripts::
	.byte 0

@ Project Ditto placeholder: BLAINE hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
@ Stands in the first quiz room at (24, 10): the quiz doors are closed in the imported layout
@ and the quiz machines are not scripted, so FireRed's spot (5, 4) is unreachable.
CinnabarIsland_Gym_EventScript_Blaine::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_7_GET, CinnabarIsland_Gym_EventScript_Blaine_HaveBadge
	msgbox CinnabarIsland_Gym_Text_Blaine_Placeholder, MSGBOX_DEFAULT
	message CinnabarIsland_Gym_Text_Blaine_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_7_GET
	waitbuttonpress
	release
	end

CinnabarIsland_Gym_EventScript_Blaine_HaveBadge::
	msgbox CinnabarIsland_Gym_Text_Blaine_HaveBadge, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_Gym_Text_Blaine_Placeholder:
	.string "BLAINE: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the VOLCANOBADGE.$"

CinnabarIsland_Gym_Text_Blaine_ReceivedBadge:
	.string "{PLAYER} received the VOLCANOBADGE\n"
	.string "from BLAINE.$"

CinnabarIsland_Gym_Text_Blaine_HaveBadge:
	.string "BLAINE: You already have the\n"
	.string "VOLCANOBADGE.$"
