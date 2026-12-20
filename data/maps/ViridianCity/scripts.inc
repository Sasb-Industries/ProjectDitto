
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

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ViridianCity, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ViridianCity_OnTransition
@ FireRed trigger not placed: (22, 11) VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN == 0 -> ViridianCity_EventScript_RoadBlocked
@ FireRed trigger not placed: (36, 11) VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR == 0 -> ViridianCity_EventScript_GymDoorLocked
@ FireRed trigger not placed: (20, 8) VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN == 1 -> ViridianCity_EventScript_TutorialTriggerLeft
@ FireRed trigger not placed: (22, 8) VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN == 1 -> ViridianCity_EventScript_TutorialTriggerRight

ViridianCity_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed ViridianCity_EventScript_DreamEaterTutor)
ViridianCity_EventScript_DreamEaterTutor::
	msgbox ViridianCity_Text_DreamEaterTeach_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed ViridianCity_EventScript_OldMan)
ViridianCity_EventScript_OldMan::
	msgbox ViridianCity_Text_GymClosedWonderWhoLeaderIs_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (FireRed special: special StartOldManTutorialBattle; FireRed ViridianCity_EventScript_TutorialOldMan)
ViridianCity_EventScript_TutorialOldMan::
	msgbox ViridianCity_Text_HowsTeachyTVHelping_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed ViridianCity_EventScript_Woman)
ViridianCity_EventScript_Woman::
	msgbox ViridianCity_Text_GoShoppingInPewterOccasionally_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_eq; FireRed ViridianCity_EventScript_Youngster)
ViridianCity_EventScript_Youngster::
	msgbox ViridianCity_Text_WantToKnowAboutCaterpillarMons_Placeholder, MSGBOX_NPC
	end

ViridianCity_EventScript_Boy::
	msgbox ViridianCity_Text_CanCarryMonsAnywhere, MSGBOX_NPC
	end

ViridianCity_EventScript_ItemPotion::
	finditem ITEM_POTION
	end

ViridianCity_EventScript_TrainerTips1::
	msgbox ViridianCity_Text_CatchMonsForEasierBattles, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymSign::
	msgbox ViridianCity_Text_GymSign, MSGBOX_SIGN
	end

ViridianCity_EventScript_TrainerTips2::
	msgbox ViridianCity_Text_MovesLimitedByPP, MSGBOX_SIGN
	end

ViridianCity_EventScript_CitySign::
	msgbox ViridianCity_Text_CitySign, MSGBOX_SIGN
	end

ViridianCity_EventScript_GymDoor::
	msgbox ViridianCity_Text_GymDoorsAreLocked, MSGBOX_SIGN
	end

ViridianCity_Text_DreamEaterTeach_Placeholder:
	.string "Yawn!\n"
	.string "I must have dozed off in the sun.$"

ViridianCity_Text_GymClosedWonderWhoLeaderIs_Placeholder:
	.string "This POKéMON GYM is always closed.$"

ViridianCity_Text_HowsTeachyTVHelping_Placeholder:
	.string "Well, now, I've had my coffee, and\n"
	.string "that's what I need to get going!$"

ViridianCity_Text_GoShoppingInPewterOccasionally_Placeholder:
	.string "I go shopping in PEWTER CITY\n"
	.string "occasionally.$"

ViridianCity_Text_WantToKnowAboutCaterpillarMons_Placeholder:
	.string "You want to know about the two\n"
	.string "kinds of caterpillar POKéMON?$"

ViridianCity_Text_CanCarryMonsAnywhere:
	.string "Those POKé BALLS at your waist!\n"
	.string "You have POKéMON, don't you?\p"
	.string "It's great that you can carry and\n"
	.string "use POKéMON anytime, anywhere.$"

ViridianCity_Text_CatchMonsForEasierBattles:
	.string "TRAINER TIPS\p"
	.string "Catch POKéMON and expand your\n"
	.string "collection.\p"
	.string "The more you have, the easier it\n"
	.string "is to battle.$"

ViridianCity_Text_GymSign:
	.string "VIRIDIAN CITY POKéMON GYM$"

ViridianCity_Text_MovesLimitedByPP:
	.string "TRAINER TIPS\p"
	.string "The battle moves of POKéMON are\n"
	.string "limited by their POWER POINTS, PP.\p"
	.string "To replenish PP, rest your tired\n"
	.string "POKéMON at a POKéMON CENTER.$"

ViridianCity_Text_CitySign:
	.string "VIRIDIAN CITY \n"
	.string "The Eternally Green Paradise$"

ViridianCity_Text_GymDoorsAreLocked:
	.string "VIRIDIAN GYM's doors are locked…$"
@ END ditto:import_frlg_events
