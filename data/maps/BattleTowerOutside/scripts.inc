
@ Before the HOENN LEAGUE is beaten the doors are closed, as before Crystal's tower opened. The step in
@ front of them turns the player back (coord events, VAR_TEMP_1 0).
BattleTowerOutside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BattleTowerOutside_OnTransition
	.byte 0

BattleTowerOutside_OnTransition:
	call_if_set FLAG_SYS_GAME_CLEAR, BattleTowerOutside_EventScript_Open
	end

BattleTowerOutside_EventScript_Open::
	setvar VAR_TEMP_1, 1
	call BattleTowerOutside_EventScript_ShowCivilians
	return

BattleTowerOutside_EventScript_ShowCivilians::
	clearflag FLAG_JOHTO_HIDE_BATTLE_TOWER_OPEN_CIVILIANS
	return

BattleTowerOutside_EventScript_DoorsClosed::
	lockall
	msgbox BattleTowerOutside_Text_DoorsClosed, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_PLAYER, BattleTowerOutside_Movement_StepBack
	releaseall
	end

BattleTowerOutside_Movement_StepBack:
	walk_down
	step_end

BattleTowerOutside_YoungsterScript::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, BattleTowerOutside_EventScript_YoungsterClosed
	msgbox BattleTowerOutside_Text_Youngster, MSGBOX_DEFAULT
	release
	end

BattleTowerOutside_EventScript_YoungsterClosed::
	msgbox BattleTowerOutside_Text_YoungsterClosed, MSGBOX_DEFAULT
	release
	end

BattleTowerOutside_BeautyScript::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, BattleTowerOutside_EventScript_BeautyClosed
	msgbox BattleTowerOutside_Text_Beauty, MSGBOX_DEFAULT
	release
	end

BattleTowerOutside_EventScript_BeautyClosed::
	msgbox BattleTowerOutside_Text_BeautyClosed, MSGBOX_DEFAULT
	release
	end

@ Crystal's lass only says its leftover "Object event".
BattleTowerOutside_ObjectEvent::
	msgbox BattleTowerOutside_Text_Lass, MSGBOX_NPC
	end

BattleTowerOutside_Sign::
	lockall
	goto_if_unset FLAG_SYS_GAME_CLEAR, BattleTowerOutside_EventScript_SignClosed
	msgbox BattleTowerOutside_Text_Sign, MSGBOX_DEFAULT
	releaseall
	end

BattleTowerOutside_EventScript_SignClosed::
	msgbox BattleTowerOutside_Text_SignClosed, MSGBOX_DEFAULT
	releaseall
	end

BattleTowerOutside_Text_DoorsClosed:
	.string "The BATTLE TOWER's doors are closed…$"

BattleTowerOutside_Text_Youngster:
	.string "Wow, the BATTLE TOWER is huge!\p"
	.string "There must be many kinds of POKéMON in\n"
	.string "there!$"

BattleTowerOutside_Text_YoungsterClosed:
	.string "Wow, the BATTLE TOWER is huge! My neck\n"
	.string "is tired from looking up at it.$"

BattleTowerOutside_Text_Beauty:
	.string "You can use only three POKéMON.\p"
	.string "It's so hard to decide which three\n"
	.string "should go into battle…$"

BattleTowerOutside_Text_BeautyClosed:
	.string "What on earth do they do here?\p"
	.string "If the name says anything, I guess it\n"
	.string "must be for POKéMON battles.$"

@ Project Ditto: NEW LINE for Sasha's review
BattleTowerOutside_Text_Lass:
	.string "Just looking up at that tower makes my\n"
	.string "heart pound!$"

BattleTowerOutside_Text_Sign:
	.string "BATTLE TOWER\p"
	.string "Take the Ultimate Trainer Challenge!$"

BattleTowerOutside_Text_SignClosed:
	.string "BATTLE TOWER$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BattleTowerOutside, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, BattleTowerOutsideNoopCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, BattleTowerOutsideShowCiviliansCallback

BattleTowerOutside_SailorScript::
	msgbox BattleTowerOutside_SailorText, MSGBOX_NPC
	end

BattleTowerOutside_SailorText:
	.string "Hehehe, I snuck out from work.\p"
	.string "I can't bail out until I've won!\p"
	.string "I have to win it all. That I must!$"
@ END ditto:import_crystal_events
