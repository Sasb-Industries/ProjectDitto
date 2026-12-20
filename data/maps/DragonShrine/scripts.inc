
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

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DragonShrine, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): DragonShrineTakeTestScene, SCENE_DRAGONSHRINE_TAKE_TEST
@ Crystal scene script not ported (story state): DragonShrineNoopScene, SCENE_DRAGONSHRINE_NOOP

DragonShrine_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal DragonShrineElder1Script)
DragonShrine_Elder1Script::
	msgbox DragonShrine_ClairsGrandfatherText_Placeholder, MSGBOX_NPC
	end

DragonShrine_Elder2Script::
	lock
	faceplayer
	msgbox DragonShrine_Elder2Text, MSGBOX_DEFAULT
	release
	end

DragonShrine_Elder3Script::
	lock
	faceplayer
	msgbox DragonShrine_Elder3Text, MSGBOX_DEFAULT
	release
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
DragonShrine_ObjectEvent::
	end

DragonShrine_ClairsGrandfatherText_Placeholder:
	.string "CLAIR appears to have learned an\n"
	.string "invaluable lesson from you.$"

DragonShrine_Elder2Text:
	.string "It's been quite some time since a\n"
	.string "trainer has gained our MASTER's rare\l"
	.string "approval.\p"
	.string "In fact, not since Master LANCE.$"

DragonShrine_Elder3Text:
	.string "You know young Master LANCE?\p"
	.string "He looks so much like our MASTER did in\n"
	.string "his youth.\p"
	.string "It's in their blood.$"
@ END ditto:import_crystal_events
