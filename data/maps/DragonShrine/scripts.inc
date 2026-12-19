DragonShrine_MapScripts::
	.byte 0

@ Project Ditto placeholder: the Dragon's Den elder hands over HM10 Rock Climb
@ once the player has Blackthorn's badge. The real scene comes with Johto's content.
DragonShrine_EventScript_Elder::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, DragonShrine_EventScript_ElderNoBadge
	checkitem ITEM_HM10
	goto_if_eq VAR_RESULT, TRUE, DragonShrine_EventScript_ElderAlreadyGave
	msgbox DragonShrine_Text_TakeRockClimb, MSGBOX_DEFAULT
	giveitem ITEM_HM10
	setflag FLAG_DITTO_RECEIVED_HM10
	msgbox DragonShrine_Text_ExplainRockClimb, MSGBOX_DEFAULT
	release
	end

DragonShrine_EventScript_ElderNoBadge::
	msgbox DragonShrine_Text_EarnBadgeFirst, MSGBOX_DEFAULT
	release
	end

DragonShrine_EventScript_ElderAlreadyGave::
	msgbox DragonShrine_Text_ExplainRockClimb, MSGBOX_DEFAULT
	release
	end

DragonShrine_Text_EarnBadgeFirst:
	.string "ELDER: This shrine is for those who\n"
	.string "have earned BLACKTHORN's BADGE.\p"
	.string "Return when CLAIR has\n"
	.string "acknowledged you.$"

DragonShrine_Text_TakeRockClimb:
	.string "ELDER: So CLAIR has acknowledged\n"
	.string "you. Then this is yours.$"

DragonShrine_Text_ExplainRockClimb:
	.string "ELDER: That HM teaches ROCK CLIMB.\p"
	.string "With it, a POKéMON can scale rocky\n"
	.string "walls that block your way.\p"
	.string "The road to the INDIGO PLATEAU has\n"
	.string "such a wall, I am told.$"
