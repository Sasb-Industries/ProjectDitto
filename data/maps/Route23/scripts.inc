@ Project Ditto: the badge gates, hand-scripted from FireRed's shared badge-guard script.
@ Each guard wants his KANTO badge (all eight). VAR_KANTO_ROUTE23 holds the highest badge number
@ already shown, so a guard only stops you once. Entering this route also resets VICTORY ROAD's
@ switches and boulders, as in FireRed.
Route23_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route23_OnTransition
	.byte 0

Route23_OnTransition::
	clearflag FLAG_KANTO_HIDE_VICTORY_ROAD_3F_BOULDER
	setflag FLAG_KANTO_HIDE_VICTORY_ROAD_2F_BOULDER
	clearflag FLAG_KANTO_STORY_VR_SWITCH_1F
	clearflag FLAG_KANTO_STORY_VR_SWITCH_2F_A
	clearflag FLAG_KANTO_STORY_VR_SWITCH_2F_B
	clearflag FLAG_KANTO_STORY_VR_SWITCH_3F
	end

Route23_EventScript_CascadeBadgeGuard::
	lock
	faceplayer
	setvar VAR_0x8008, 2
	bufferstring STR_VAR_1, Route23_Text_CascadeBadge
	goto_if_ge VAR_KANTO_ROUTE23, 2, Route23_EventScript_AlreadyRecognized
	goto_if_set FLAG_BADGE_KANTO_2_GET, Route23_EventScript_Recognize
	goto Route23_EventScript_Missing

Route23_EventScript_CascadeBadgeGuardTrigger::
	lockall
	goto_if_ge VAR_KANTO_ROUTE23, 2, Route23_EventScript_Passed
	setvar VAR_0x8008, 2
	setvar VAR_0x8009, LOCALID_CASCADE_BADGE_GUARD
	bufferstring STR_VAR_1, Route23_Text_CascadeBadge
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_2_GET, Route23_EventScript_RecognizeTrigger
	goto Route23_EventScript_MissingTrigger

Route23_EventScript_ThunderBadgeGuard::
	lock
	faceplayer
	setvar VAR_0x8008, 3
	bufferstring STR_VAR_1, Route23_Text_ThunderBadge
	goto_if_ge VAR_KANTO_ROUTE23, 3, Route23_EventScript_AlreadyRecognized
	goto_if_set FLAG_BADGE_KANTO_3_GET, Route23_EventScript_Recognize
	goto Route23_EventScript_Missing

Route23_EventScript_ThunderBadgeGuardTrigger::
	lockall
	goto_if_ge VAR_KANTO_ROUTE23, 3, Route23_EventScript_Passed
	setvar VAR_0x8008, 3
	setvar VAR_0x8009, LOCALID_THUNDER_BADGE_GUARD
	bufferstring STR_VAR_1, Route23_Text_ThunderBadge
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_3_GET, Route23_EventScript_RecognizeTrigger
	goto Route23_EventScript_MissingTrigger

Route23_EventScript_RainbowBadgeGuard::
	lock
	faceplayer
	setvar VAR_0x8008, 4
	bufferstring STR_VAR_1, Route23_Text_RainbowBadge
	goto_if_ge VAR_KANTO_ROUTE23, 4, Route23_EventScript_AlreadyRecognized
	goto_if_set FLAG_BADGE_KANTO_4_GET, Route23_EventScript_Recognize
	goto Route23_EventScript_Missing

Route23_EventScript_RainbowBadgeGuardTrigger::
	lockall
	goto_if_ge VAR_KANTO_ROUTE23, 4, Route23_EventScript_Passed
	setvar VAR_0x8008, 4
	setvar VAR_0x8009, LOCALID_RAINBOW_BADGE_GUARD
	bufferstring STR_VAR_1, Route23_Text_RainbowBadge
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_4_GET, Route23_EventScript_RecognizeTrigger
	goto Route23_EventScript_MissingTrigger

Route23_EventScript_SoulBadgeGuard::
	lock
	faceplayer
	setvar VAR_0x8008, 5
	bufferstring STR_VAR_1, Route23_Text_SoulBadge
	goto_if_ge VAR_KANTO_ROUTE23, 5, Route23_EventScript_AlreadyRecognized
	goto_if_set FLAG_BADGE_KANTO_5_GET, Route23_EventScript_Recognize
	goto Route23_EventScript_Missing

Route23_EventScript_SoulBadgeGuardTrigger::
	lockall
	goto_if_ge VAR_KANTO_ROUTE23, 5, Route23_EventScript_Passed
	setvar VAR_0x8008, 5
	setvar VAR_0x8009, LOCALID_SOUL_BADGE_GUARD
	bufferstring STR_VAR_1, Route23_Text_SoulBadge
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_5_GET, Route23_EventScript_RecognizeTrigger
	goto Route23_EventScript_MissingTrigger

Route23_EventScript_MarshBadgeGuard::
	lock
	faceplayer
	setvar VAR_0x8008, 6
	bufferstring STR_VAR_1, Route23_Text_MarshBadge
	goto_if_ge VAR_KANTO_ROUTE23, 6, Route23_EventScript_AlreadyRecognized
	goto_if_set FLAG_BADGE_KANTO_6_GET, Route23_EventScript_Recognize
	goto Route23_EventScript_Missing

Route23_EventScript_MarshBadgeGuardTrigger::
	lockall
	goto_if_ge VAR_KANTO_ROUTE23, 6, Route23_EventScript_Passed
	setvar VAR_0x8008, 6
	setvar VAR_0x8009, LOCALID_MARSH_BADGE_GUARD
	bufferstring STR_VAR_1, Route23_Text_MarshBadge
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_6_GET, Route23_EventScript_RecognizeTrigger
	goto Route23_EventScript_MissingTrigger

Route23_EventScript_VolcanoBadgeGuard::
	lock
	faceplayer
	setvar VAR_0x8008, 7
	bufferstring STR_VAR_1, Route23_Text_VolcanoBadge
	goto_if_ge VAR_KANTO_ROUTE23, 7, Route23_EventScript_AlreadyRecognized
	goto_if_set FLAG_BADGE_KANTO_7_GET, Route23_EventScript_Recognize
	goto Route23_EventScript_Missing

Route23_EventScript_VolcanoBadgeGuardTrigger::
	lockall
	goto_if_ge VAR_KANTO_ROUTE23, 7, Route23_EventScript_Passed
	setvar VAR_0x8008, 7
	setvar VAR_0x8009, LOCALID_VOLCANO_BADGE_GUARD
	bufferstring STR_VAR_1, Route23_Text_VolcanoBadge
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_7_GET, Route23_EventScript_RecognizeTrigger
	goto Route23_EventScript_MissingTrigger

Route23_EventScript_EarthBadgeGuard::
	lock
	faceplayer
	setvar VAR_0x8008, 8
	bufferstring STR_VAR_1, Route23_Text_EarthBadge
	goto_if_ge VAR_KANTO_ROUTE23, 8, Route23_EventScript_AlreadyRecognized
	goto_if_set FLAG_BADGE_KANTO_8_GET, Route23_EventScript_Recognize
	goto Route23_EventScript_Missing

Route23_EventScript_EarthBadgeGuardTrigger::
	lockall
	goto_if_ge VAR_KANTO_ROUTE23, 8, Route23_EventScript_Passed
	setvar VAR_0x8008, 8
	setvar VAR_0x8009, LOCALID_EARTH_BADGE_GUARD
	bufferstring STR_VAR_1, Route23_Text_EarthBadge
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto_if_set FLAG_BADGE_KANTO_8_GET, Route23_EventScript_RecognizeTrigger
	goto Route23_EventScript_MissingTrigger

Route23_EventScript_Passed::
	releaseall
	end

Route23_EventScript_AlreadyRecognized::
	msgbox Route23_Text_OnlyPassWithBadgeOhGoAhead
	release
	end

Route23_EventScript_Recognize::
	msgbox Route23_Text_OnlyPassWithBadgeOhGoAhead
	copyvar VAR_KANTO_ROUTE23, VAR_0x8008
	release
	end

Route23_EventScript_Missing::
	msgbox Route23_Text_OnlyPassWithBadgeDontHaveYet
	release
	end

Route23_EventScript_RecognizeTrigger::
	msgbox Route23_Text_OnlyPassWithBadgeOhGoAhead
	copyvar VAR_KANTO_ROUTE23, VAR_0x8008
	releaseall
	end

Route23_EventScript_MissingTrigger::
	msgbox Route23_Text_OnlyPassWithBadgeDontHaveYet
	playse SE_BOO
	closemessage
	applymovement LOCALID_PLAYER, Route23_Movement_WalkDown
	applymovement VAR_0x8009, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	releaseall
	end

Route23_Movement_WalkDown:
	walk_down
	step_end

Route23_Text_CascadeBadge:
	.string "CASCADEBADGE$"

Route23_Text_ThunderBadge:
	.string "THUNDERBADGE$"

Route23_Text_RainbowBadge:
	.string "RAINBOWBADGE$"

Route23_Text_SoulBadge:
	.string "SOULBADGE$"

Route23_Text_MarshBadge:
	.string "MARSHBADGE$"

Route23_Text_VolcanoBadge:
	.string "VOLCANOBADGE$"

Route23_Text_EarthBadge:
	.string "EARTHBADGE$"

Route23_Text_OnlyPassWithBadgeDontHaveYet:
	.string "You can pass here only if you have\n"
	.string "the {STR_VAR_1}.\p"
	.string "You don't have the {STR_VAR_1}\n"
	.string "yet.\p"
	.string "You have to have it to get to\n"
	.string "the POKéMON LEAGUE.$"

Route23_Text_OnlyPassWithBadgeOhGoAhead:
	.string "You can pass here only if you have\n"
	.string "the {STR_VAR_1}.\p"
	.string "Oh! That is the {STR_VAR_1}!{PAUSE 0x60}\p"
	.string "Okay, then.\n"
	.string "Please, go right ahead.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route23, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION Route23_OnTransition
@ FireRed trigger not placed: (13, 149) VAR_MAP_SCENE_ROUTE23 == 1 -> Route23_EventScript_CascadeBadgeGuardTrigger
@ FireRed trigger not placed: (7, 140) VAR_MAP_SCENE_ROUTE23 == 2 -> Route23_EventScript_ThunderBadgeGuardTrigger
@ FireRed trigger not placed: (12, 123) VAR_MAP_SCENE_ROUTE23 == 3 -> Route23_EventScript_RainbowBadgeGuardTrigger
@ FireRed trigger not placed: (11, 111) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (9, 94) VAR_MAP_SCENE_ROUTE23 == 5 -> Route23_EventScript_MarshBadgeGuardTrigger
@ FireRed trigger not placed: (12, 61) VAR_MAP_SCENE_ROUTE23 == 6 -> Route23_EventScript_VolcanoBadgeGuardTrigger
@ FireRed trigger not placed: (1, 35) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (1, 34) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (1, 32) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (1, 33) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (1, 31) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (1, 36) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (5, 35) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (4, 35) VAR_MAP_SCENE_ROUTE23 == 7 -> Route23_EventScript_EarthBadgeGuardTrigger
@ FireRed trigger not placed: (10, 60) VAR_MAP_SCENE_ROUTE23 == 6 -> Route23_EventScript_VolcanoBadgeGuardTrigger
@ FireRed trigger not placed: (13, 61) VAR_MAP_SCENE_ROUTE23 == 6 -> Route23_EventScript_VolcanoBadgeGuardTrigger
@ FireRed trigger not placed: (11, 60) VAR_MAP_SCENE_ROUTE23 == 6 -> Route23_EventScript_VolcanoBadgeGuardTrigger
@ FireRed trigger not placed: (8, 94) VAR_MAP_SCENE_ROUTE23 == 5 -> Route23_EventScript_MarshBadgeGuardTrigger
@ FireRed trigger not placed: (5, 92) VAR_MAP_SCENE_ROUTE23 == 5 -> Route23_EventScript_MarshBadgeGuardTrigger
@ FireRed trigger not placed: (7, 94) VAR_MAP_SCENE_ROUTE23 == 5 -> Route23_EventScript_MarshBadgeGuardTrigger
@ FireRed trigger not placed: (4, 92) VAR_MAP_SCENE_ROUTE23 == 5 -> Route23_EventScript_MarshBadgeGuardTrigger
@ FireRed trigger not placed: (3, 92) VAR_MAP_SCENE_ROUTE23 == 5 -> Route23_EventScript_MarshBadgeGuardTrigger
@ FireRed trigger not placed: (2, 92) VAR_MAP_SCENE_ROUTE23 == 5 -> Route23_EventScript_MarshBadgeGuardTrigger
@ FireRed trigger not placed: (4, 139) VAR_MAP_SCENE_ROUTE23 == 2 -> Route23_EventScript_ThunderBadgeGuardTrigger
@ FireRed trigger not placed: (5, 139) VAR_MAP_SCENE_ROUTE23 == 2 -> Route23_EventScript_ThunderBadgeGuardTrigger
@ FireRed trigger not placed: (6, 140) VAR_MAP_SCENE_ROUTE23 == 2 -> Route23_EventScript_ThunderBadgeGuardTrigger
@ FireRed trigger not placed: (10, 122) VAR_MAP_SCENE_ROUTE23 == 3 -> Route23_EventScript_RainbowBadgeGuardTrigger
@ FireRed trigger not placed: (11, 122) VAR_MAP_SCENE_ROUTE23 == 3 -> Route23_EventScript_RainbowBadgeGuardTrigger
@ FireRed trigger not placed: (13, 123) VAR_MAP_SCENE_ROUTE23 == 3 -> Route23_EventScript_RainbowBadgeGuardTrigger
@ FireRed trigger not placed: (8, 109) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (9, 109) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (10, 109) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (11, 109) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (12, 109) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (12, 111) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (14, 112) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (13, 112) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (15, 112) VAR_MAP_SCENE_ROUTE23 == 4 -> Route23_EventScript_SoulBadgeGuardTrigger
@ FireRed trigger not placed: (12, 148) VAR_MAP_SCENE_ROUTE23 == 1 -> Route23_EventScript_CascadeBadgeGuardTrigger
@ FireRed trigger not placed: (11, 148) VAR_MAP_SCENE_ROUTE23 == 1 -> Route23_EventScript_CascadeBadgeGuardTrigger
@ FireRed trigger not placed: (14, 149) VAR_MAP_SCENE_ROUTE23 == 1 -> Route23_EventScript_CascadeBadgeGuardTrigger
@ FireRed trigger not placed: (10, 148) VAR_MAP_SCENE_ROUTE23 == 1 -> Route23_EventScript_CascadeBadgeGuardTrigger

Route23_EventScript_VictoryRoadGateSign::
	msgbox Route23_Text_VictoryRoadGateSign, MSGBOX_SIGN
	end

Route23_Text_VictoryRoadGateSign:
	.string "VICTORY ROAD GATE -\n"
	.string "POKéMON LEAGUE$"
@ END ditto:import_frlg_events
