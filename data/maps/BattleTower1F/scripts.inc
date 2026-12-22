
BattleTower1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTower1F_OnFrame
	.byte 0

BattleTower1F_OnFrame:
	map_script_2 VAR_0x800B, DITTO_TOWER_ARRIVED_DOWN, BattleTower1F_EventScript_BackInJohto
	.2byte 0

BattleTower1F_EventScript_BackInJohto::
	setvar VAR_0x800B, 0
	lockall
	msgbox BattleTowerBattleRoom_Text_ThanksForVisiting, MSGBOX_DEFAULT
	releaseall
	end

@ The receptionist takes a challenger up to the elevator, and the elevator comes out in the BATTLE
@ FRONTIER's BATTLE TOWER. The player stands at (7,7), across the counter from her.
BattleTower1F_ReceptionistScript::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, BattleTower1F_EventScript_Closed
	msgbox BattleTower1F_Text_BattleTowerWelcomesYou, MSGBOX_DEFAULT
	msgbox BattleTower1F_Text_RoomsAreAtTheFrontier, MSGBOX_DEFAULT
	msgbox BattleTower1F_Text_WantToGoIntoABattleRoom, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleTower1F_EventScript_ServeYouAgain
	msgbox BattleTower1F_Text_RightThisWay, MSGBOX_DEFAULT
	closemessage
	lockall
	applymovement 1, BattleTower1F_Movement_ReceptionistToElevator
	applymovement LOCALID_PLAYER, BattleTower1F_Movement_ToElevator
	waitmovement 0
	playse SE_EXIT
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkUp
	setflag FLAG_JOHTO_TOWER_RODE
	setvar VAR_0x800B, DITTO_TOWER_GOING_UP
	warp MAP_BATTLE_TOWER_ELEVATOR, 2, 2
	waitstate
	end

BattleTower1F_EventScript_ServeYouAgain::
	msgbox BattleTower1F_Text_WeHopeToServeYouAgain, MSGBOX_DEFAULT
	release
	end

BattleTower1F_EventScript_Closed::
	msgbox BattleTowerOutside_Text_DoorsClosed, MSGBOX_DEFAULT
	release
	end

BattleTower1F_Movement_ToElevator:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BattleTower1F_Movement_ReceptionistToElevator:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	set_invisible
	step_end

BattleTower1F_YoungsterScript::
	lock
	faceplayer
	msgbox BattleTower1F_Text_BattleTowerYoungster, MSGBOX_DEFAULT
	closemessage
	applywaitmovement VAR_LAST_TALKED, Common_Movement_FaceRight
	release
	end

BattleTower1F_RulesSign::
	lockall
	msgbox BattleTower1F_Text_ReadBattleTowerRules, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BattleTower1F_EventScript_RulesDone
	msgbox BattleTower1F_Text_BattleTowerRules, MSGBOX_DEFAULT
BattleTower1F_EventScript_RulesDone::
	releaseall
	end

BattleTower1F_Text_BattleTowerWelcomesYou:
	.string "BATTLE TOWER welcomes you!\p"
	.string "I could show you to a BATTLE ROOM.$"

@ Project Ditto: NEW LINE for Sasha's review
BattleTower1F_Text_RoomsAreAtTheFrontier:
	.string "Our elevator now goes to the BATTLE\n"
	.string "TOWER at the BATTLE FRONTIER.\p"
	.string "The BATTLE ROOMS there are open to\n"
	.string "challengers from JOHTO.$"

BattleTower1F_Text_WantToGoIntoABattleRoom:
	.string "Want to go into a BATTLE ROOM?$"

BattleTower1F_Text_RightThisWay:
	.string "Right this way to your BATTLE ROOM.$"

BattleTower1F_Text_WeHopeToServeYouAgain:
	.string "We hope to serve you again.$"

BattleTower1F_Text_BattleTowerYoungster:
	.string "Destroyed by the first opponent in no\n"
	.string "time at all… I'm no good…$"

BattleTower1F_Text_ReadBattleTowerRules:
	.string "BATTLE TOWER rules are written here.\p"
	.string "Read the rules?$"

@ Crystal's rules, which the BATTLE FRONTIER's tower shares.
BattleTower1F_Text_BattleTowerRules:
	.string "Three POKéMON may enter battles.\p"
	.string "All three must be different.\p"
	.string "The items they hold must also be\n"
	.string "different.\p"
	.string "Certain POKéMON may also have level\n"
	.string "restrictions placed on them.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BattleTower1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): BattleTower1FCheckStateScene, SCENE_BATTLETOWER1F_CHECKSTATE
@ Crystal scene script not ported (story state): BattleTower1FNoopScene, SCENE_BATTLETOWER1F_NOOP

BattleTower1F_CooltrainerFScript::
	msgbox BattleTower1F_Text_BattleTowerCooltrainerF, MSGBOX_NPC
	end

BattleTower1F_BugCatcherScript::
	msgbox BattleTower1F_Text_BattleTowerBugCatcher, MSGBOX_NPC
	end

BattleTower1F_GrannyScript::
	msgbox BattleTower1F_Text_BattleTowerGranny, MSGBOX_NPC
	end

BattleTower1F_Text_BattleTowerCooltrainerF:
	.string "There are lots of BATTLE ROOMS, but I'm\n"
	.string "going to win them all!$"

BattleTower1F_Text_BattleTowerBugCatcher:
	.string "I'm trying to see how far I can go using\n"
	.string "just bug POKéMON.\p"
	.string "Don't let there be any fire POKéMON…$"

BattleTower1F_Text_BattleTowerGranny:
	.string "It's a grueling task, not being able to\n"
	.string "use items in battle.\p"
	.string "Making your POKéMON hold items is the\n"
	.string "key to winning battles.$"
@ END ditto:import_crystal_events
