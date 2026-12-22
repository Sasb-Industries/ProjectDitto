@ Project Ditto: Crystal's TIN TOWER sages. Phase 1 (before the Radio Tower is cleared) they only check the
@ FOGBADGE and let anyone through; once the Radio Tower is cleared they block again until the CLEAR BELL is
@ owned (FLAG_JOHTO_STORY_GOT_CLEAR_BELL stands in for Crystal's checkitem CLEAR_BELL). The scene var is
@ VAR_JOHTO_TIN_TOWER_SAGE_SCENE: 0 = the sages step in front of the player, 1 = they do not.
EcruteakTinTowerEntrance_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakTinTowerEntrance_OnTransition
	.byte 0

EcruteakTinTowerEntrance_OnTransition:
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUICUNE, EcruteakTinTowerEntrance_DontBlockTower
	goto_if_set FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE, EcruteakTinTowerEntrance_DontBlockTower
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, EcruteakTinTowerEntrance_BlockTower
	end

EcruteakTinTowerEntrance_BlockTower:
	clearflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_1
	setflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_2
	setflag FLAG_JOHTO_HIDE_ECRUTEAK_TIN_TOWER_ENTRANCE_WANDERING_SAGE
	goto_if_set FLAG_JOHTO_STORY_GOT_CLEAR_BELL, EcruteakTinTowerEntrance_NoClearBell
	setvar VAR_JOHTO_TIN_TOWER_SAGE_SCENE, 0
EcruteakTinTowerEntrance_NoClearBell:
	end

EcruteakTinTowerEntrance_DontBlockTower:
	clearflag FLAG_JOHTO_HIDE_ECRUTEAK_TIN_TOWER_ENTRANCE_WANDERING_SAGE
	end

EcruteakTinTowerEntrance_SageBlocksLeft::
	goto_if_set FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_2, EcruteakTinTowerEntrance_AlreadyBlocked
	lockall
	applymovement LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE2, EcruteakTinTowerEntrance_Movement_SageBlocksLeft
	waitmovement 0
	setobjectxyperm LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE1, 4, 6
	clearflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_1
	addobject LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE1
	delay 5
	setflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_2
	removeobject LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE2
	releaseall
	end

EcruteakTinTowerEntrance_SageBlocksRight::
	goto_if_set FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_1, EcruteakTinTowerEntrance_AlreadyBlocked
	lockall
	applymovement LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE1, EcruteakTinTowerEntrance_Movement_SageBlocksRight
	waitmovement 0
	setobjectxyperm LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE2, 5, 6
	clearflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_2
	addobject LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE2
	delay 5
	setflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_1
	removeobject LOCALID_ECRUTEAK_TIN_TOWER_ENTRANCE_SAGE1
	releaseall
	end

EcruteakTinTowerEntrance_AlreadyBlocked:
	lockall
	releaseall
	end

EcruteakTinTowerEntrance_SageScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, EcruteakTinTowerEntrance_SageCheckForClearBell
	goto_if_set FLAG_BADGE_JOHTO_4_GET, EcruteakTinTowerEntrance_SageGotFogBadge
	msgbox EcruteakTinTowerEntrance_Text_Sage1, MSGBOX_DEFAULT
	release
	end

EcruteakTinTowerEntrance_SageGotFogBadge:
	msgbox EcruteakTinTowerEntrance_Text_GotFog, MSGBOX_DEFAULT
	release
	end

EcruteakTinTowerEntrance_SageCheckForClearBell:
	goto_if_set FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE, EcruteakTinTowerEntrance_SageAllowedThrough
	goto_if_set FLAG_TEMP_1, EcruteakTinTowerEntrance_SageRangClearBell
	goto_if_set FLAG_JOHTO_STORY_GOT_CLEAR_BELL, EcruteakTinTowerEntrance_SageGotClearBell
	msgbox EcruteakTinTowerEntrance_Text_NoBell, MSGBOX_DEFAULT
	release
	end

EcruteakTinTowerEntrance_SageGotClearBell:
	msgbox EcruteakTinTowerEntrance_Text_HearsBell, MSGBOX_DEFAULT
	setvar VAR_JOHTO_TIN_TOWER_SAGE_SCENE, 1
	setflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_2
	clearflag FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_1
	setflag FLAG_TEMP_1
	release
	end

EcruteakTinTowerEntrance_SageAllowedThrough:
	msgbox EcruteakTinTowerEntrance_Text_GoOn, MSGBOX_DEFAULT
	release
	end

EcruteakTinTowerEntrance_SageRangClearBell:
	msgbox EcruteakTinTowerEntrance_Text_HeardBell, MSGBOX_DEFAULT
	release
	end

EcruteakTinTowerEntrance_WanderingSageScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_CLEAR_BELL, EcruteakTinTowerEntrance_WanderingSageGotBell
	msgbox EcruteakTinTowerEntrance_Text_Wander, MSGBOX_DEFAULT
	release
	end

EcruteakTinTowerEntrance_WanderingSageGotBell:
	msgbox EcruteakTinTowerEntrance_Text_WanderBell, MSGBOX_DEFAULT
	release
	end

EcruteakTinTowerEntrance_Movement_SageBlocksLeft:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_down
	step_end

EcruteakTinTowerEntrance_Movement_SageBlocksRight:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	face_down
	step_end

EcruteakTinTowerEntrance_Text_Sage1:
	.string "TIN TOWER is off limits to anyone\n"
	.string "without ECRUTEAK GYM's BADGE.\p"
	.string "Sorry, but you'll have to leave.$"

EcruteakTinTowerEntrance_Text_GotFog:
	.string "TIN TOWER is off limits to anyone\n"
	.string "without ECRUTEAK GYM's BADGE.\p"
	.string "Ah!\p"
	.string "ECRUTEAK's GYM BADGE! Please, go right\n"
	.string "through.$"

EcruteakTinTowerEntrance_Text_NoBell:
	.string "A momentous event has occurred.\p"
	.string "I beg your pardon, but I must ask you to\n"
	.string "leave.\p"
	.string "…What soothes the soul…\p"
	.string "The WISE TRIO say things that are so\n"
	.string "very difficult to understand…$"

EcruteakTinTowerEntrance_Text_HearsBell:
	.string "A momentous event has occurred.\p"
	.string "I beg your pardon, but I must ask you to\n"
	.string "leave.\p"
	.string "………………\p"
	.string "Ah!\p"
	.string "The sound of that CLEAR BELL!\p"
	.string "It… It's sublime!\p"
	.string "I've never heard so beautiful a sound\n"
	.string "before!\p"
	.string "That bell's chime is indicative of the\n"
	.string "bearer's soul.\p"
	.string "You…\p"
	.string "You may be able to make it through TIN\n"
	.string "TOWER.\p"
	.string "Please, do go on.$"

EcruteakTinTowerEntrance_Text_GoOn:
	.string "Please, do go on.$"

EcruteakTinTowerEntrance_Text_HeardBell:
	.string "That bell's chime is indicative of the\n"
	.string "bearer's soul.\p"
	.string "You…\p"
	.string "You may be able to make it through TIN\n"
	.string "TOWER.\p"
	.string "Please, do go on.$"

EcruteakTinTowerEntrance_Text_WanderBell:
	.string "The TIN TOWER shook! A POKéMON must\n"
	.string "have returned to the top!$"

EcruteakTinTowerEntrance_Text_Wander:
	.string "The TIN TOWER ahead is a nine- tier\n"
	.string "tower of divine beauty.\p"
	.string "It soothes the soul of all who see it.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakTinTowerEntrance, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): EcruteakTinTowerEntranceNoop1Scene, SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS
@ Crystal scene script not ported (story state): EcruteakTinTowerEntranceNoop2Scene, SCENE_ECRUTEAKTINTOWERENTRANCE_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, EcruteakTinTowerEntranceInitializeSagesCallback
@ Crystal trigger not placed: (4, 7) SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS -> EcruteakTinTowerEntranceSageBlocksLeft
@ Crystal trigger not placed: (5, 7) SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS -> EcruteakTinTowerEntranceSageBlocksRight

EcruteakTinTowerEntrance_GrampsScript::
	msgbox EcruteakTinTowerEntrance_GrampsText, MSGBOX_NPC
	end

EcruteakTinTowerEntrance_GrampsText:
	.string "Two towers… Two POKéMON…\p"
	.string "But when one burned down, both POKéMON\n"
	.string "flew away, never to return.$"
@ END ditto:import_crystal_events
