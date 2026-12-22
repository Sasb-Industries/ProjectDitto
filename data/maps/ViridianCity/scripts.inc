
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

@ Project Ditto: Viridian's story state, hand-scripted from FireRed (kanto_scripting.md, area 1).
@ The old man lies across the north road until Oak's Parcel is delivered (VAR_KANTO_OAKS_LAB_SCENE
@ 6), then stands at his usual spot. FireRed's catching tutorial battle is not ported.
@ The player arrives with Cut, so the fenced garden west of the road (Potion at (17,5), cut tree
@ at (18,5)) would lead round him: a gardener stands at (19,5) until the parcel is delivered.
ViridianCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_OnTransition
	.byte 0

ViridianCity_OnTransition::
	call_if_lt VAR_KANTO_OAKS_LAB_SCENE, 6, ViridianCity_EventScript_SetOldManBlockingRoad
	call_if_ge VAR_KANTO_OAKS_LAB_SCENE, 6, ViridianCity_EventScript_SetOldManNormal
	end

@ VAR_TEMP_1 is 0 on entering the map; 1 turns off the trigger at (22, 11).
ViridianCity_EventScript_SetOldManNormal::
	setvar VAR_TEMP_1, 1
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_KANTO_OLD_MAN_1
	return

ViridianCity_EventScript_SetOldManBlockingRoad::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_KANTO_OLD_MAN_LYING_DOWN
	setobjectxyperm LOCALID_TUTORIAL_MAN, 21, 11
	setobjectmovementtype LOCALID_TUTORIAL_MAN, MOVEMENT_TYPE_FACE_DOWN
	return

ViridianCity_EventScript_RoadBlocked::
	lockall
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	applymovement LOCALID_PLAYER, ViridianCity_Movement_WalkDown
	waitmovement 0
	releaseall
	end

ViridianCity_Movement_WalkDown:
	walk_down
	step_end

ViridianCity_EventScript_TutorialOldMan::
	lock
	faceplayer
	goto_if_ge VAR_KANTO_OAKS_LAB_SCENE, 6, ViridianCity_EventScript_TutorialCompleted
	msgbox ViridianCity_Text_ThisIsPrivateProperty
	closemessage
	release
	end

ViridianCity_EventScript_TutorialCompleted::
	msgbox ViridianCity_Text_WeakenMonsFirstToCatch
	release
	end

@ Other old man, not the tutorial old man. The gym stays shut until the KANTO return.
ViridianCity_EventScript_OldMan::
	lock
	faceplayer
@ Project Ditto: story thread, from Johto's eighth badge until GIOVANNI is beaten here
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, ViridianCity_EventScript_OldManUsual
	goto_if_set FLAG_BADGE_KANTO_8_GET, ViridianCity_EventScript_OldManGymDark
	msgbox ViridianCity_Text_DittoGymLights
	goto ViridianCity_EventScript_OldManDone

ViridianCity_EventScript_OldManGymDark::
	msgbox ViridianCity_Text_DittoGymDark
	goto ViridianCity_EventScript_OldManDone

ViridianCity_EventScript_OldManUsual::
	msgbox ViridianCity_Text_GymClosedWonderWhoLeaderIs
ViridianCity_EventScript_OldManDone::
	closemessage
	applymovement LOCALID_VIRIDIAN_OLD_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

ViridianCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox ViridianCity_Text_WantToKnowAboutCaterpillarMons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, ViridianCity_EventScript_YoungsterExplainCaterpillars
	msgbox ViridianCity_Text_OhOkayThen
	release
	end

ViridianCity_EventScript_YoungsterExplainCaterpillars::
	msgbox ViridianCity_Text_ExplainCaterpieWeedle
	release
	end

ViridianCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_lt VAR_KANTO_OAKS_LAB_SCENE, 6, ViridianCity_EventScript_WomanRoadBlocked
	msgbox ViridianCity_Text_GoShoppingInPewterOccasionally
	release
	end

ViridianCity_EventScript_WomanRoadBlocked::
	msgbox ViridianCity_Text_GrandpaHasntHadCoffeeYet
	closemessage
	applymovement LOCALID_VIRIDIAN_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@ New to this game: keeps a player with Cut from going round the old man through the garden.
ViridianCity_EventScript_Gardener::
	msgbox ViridianCity_Text_GardenerGrandpasGarden, MSGBOX_NPC
	end

ViridianCity_Text_GardenerGrandpasGarden:
	.string "This garden belongs to the old man\n"
	.string "lying in the road over there.\p"
	.string "He won't let anyone through until\n"
	.string "he's had his coffee. Sorry!$"

ViridianCity_Text_ThisIsPrivateProperty:
	.string "I absolutely forbid you from\n"
	.string "going through here!\p"
	.string "This is private property!$"

ViridianCity_Text_WeakenMonsFirstToCatch:
	.string "Well, now, I've had my coffee, and\n"
	.string "that's what I need to get going!\p"
	.string "But I made it too strong.\n"
	.string "It gave me a headache…\p"
	.string "Incidentally, are you filling your\n"
	.string "POKéDEX?\p"
	.string "At first, focus on weakening the\n"
	.string "POKéMON before trying to catch it.$"

ViridianCity_Text_GymClosedWonderWhoLeaderIs:
	.string "This POKéMON GYM is always closed.\p"
	.string "I wonder who the LEADER is?$"

ViridianCity_Text_WantToKnowAboutCaterpillarMons:
	.string "You want to know about the two\n"
	.string "kinds of caterpillar POKéMON?$"

ViridianCity_Text_OhOkayThen:
	.string "Oh, okay then!$"

ViridianCity_Text_ExplainCaterpieWeedle:
	.string "CATERPIE has no poison,\n"
	.string "but WEEDLE does.\p"
	.string "Watch that your POKéMON aren't\n"
	.string "stabbed by WEEDLE's POISON STING.$"

ViridianCity_Text_GrandpaHasntHadCoffeeYet:
	.string "Oh, Grandpa!\n"
	.string "Don't be so mean!\p"
	.string "I'm so sorry.\n"
	.string "He hasn't had his coffee yet.$"

ViridianCity_Text_GoShoppingInPewterOccasionally:
	.string "I go shopping in PEWTER CITY\n"
	.string "occasionally.\p"
	.string "I have to take the winding trail in\n"
	.string "VIRIDIAN FOREST when I go.$"

@ Project Ditto: FireRed's one-time Dream Eater tutor (Emerald's tutor system, as Kanto's other tutors).
ViridianCity_EventScript_DreamEaterTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_DREAM_EATER
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, ViridianCity_EventScript_DreamEaterTutor_Taught
	msgbox DittoKanto_Tutor_Text_DreamEaterTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_DreamEaterTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_DREAM_EATER
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, ViridianCity_EventScript_DreamEaterTutor_Declined
	msgbox DittoKanto_Tutor_Text_DreamEaterWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_DREAM_EATER
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, ViridianCity_EventScript_DreamEaterTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_DREAM_EATER
	special DittoTutorCountLesson
ViridianCity_EventScript_DreamEaterTutor_Taught::
	msgbox DittoKanto_Tutor_Text_DreamEaterTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_DREAM_EATER
	call MoveTutor_EventScript_SayIfSpent
	release
	end

ViridianCity_EventScript_DreamEaterTutor_Declined::
	msgbox DittoKanto_Tutor_Text_DreamEaterDeclined, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: story thread
ViridianCity_Text_DittoGymLights:
	.string "The GYM's lights are on again!\p"
	.string "The LEADER came back in the middle of\n"
	.string "the night.\p"
	.string "He didn't say a word to anyone.$"

@ Project Ditto: story thread, after GIOVANNI is beaten here
ViridianCity_Text_DittoGymDark:
	.string "The GYM's gone dark again.\p"
	.string "They say the LEADER lost and left\n"
	.string "that very night.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ViridianCity, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ViridianCity_OnTransition
@ FireRed trigger not placed: (22, 11) VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN == 0 -> ViridianCity_EventScript_RoadBlocked
@ FireRed trigger not placed: (36, 11) VAR_MAP_SCENE_VIRIDIAN_CITY_GYM_DOOR == 0 -> ViridianCity_EventScript_GymDoorLocked
@ FireRed trigger not placed: (20, 8) VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN == 1 -> ViridianCity_EventScript_TutorialTriggerLeft
@ FireRed trigger not placed: (22, 8) VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN == 1 -> ViridianCity_EventScript_TutorialTriggerRight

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
