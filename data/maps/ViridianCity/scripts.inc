ViridianCity_MapScripts::
	.byte 0

@ Project Ditto placeholder: blocks the gym door until the eighth Johto badge.
@ The object's hide flag is FLAG_BADGE_JOHTO_8_GET, so it disappears once that badge is set.
@ He stands on (36, 11), the only tile from which the door at (36, 10) can be entered.
ViridianCity_EventScript_GymDoorGuard::
	msgbox ViridianCity_Text_GymClosed, MSGBOX_NPC
	end

ViridianCity_Text_GymClosed:
	.string "The VIRIDIAN GYM is closed.\p"
	.string "Its LEADER has been away for a\n"
	.string "long time. Nobody knows where he\l"
	.string "went or when he'll be back.$"
