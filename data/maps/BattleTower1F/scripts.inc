@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BattleTower1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): BattleTower1FCheckStateScene, SCENE_BATTLETOWER1F_CHECKSTATE
@ Crystal scene script not ported (story state): BattleTower1FNoopScene, SCENE_BATTLETOWER1F_NOOP

BattleTower1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special BattleTowerAction; Crystal BattleTower1FReceptionistScript)
BattleTower1F_ReceptionistScript::
	msgbox BattleTower1F_Text_BattleTowerWelcomesYou_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal BattleTower1FYoungsterScript)
BattleTower1F_YoungsterScript::
	msgbox BattleTower1F_Text_BattleTowerYoungster_Placeholder, MSGBOX_NPC
	end

BattleTower1F_CooltrainerFScript::
	msgbox BattleTower1F_Text_BattleTowerCooltrainerF, MSGBOX_NPC
	end

BattleTower1F_BugCatcherScript::
	msgbox BattleTower1F_Text_BattleTowerBugCatcher, MSGBOX_NPC
	end

BattleTower1F_GrannyScript::
	msgbox BattleTower1F_Text_BattleTowerGranny, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: iffalse; Crystal BattleTower1FRulesSign)
BattleTower1F_RulesSign::
	msgbox BattleTower1F_Text_ReadBattleTowerRules_Placeholder, MSGBOX_SIGN
	end

BattleTower1F_Text_BattleTowerWelcomesYou_Placeholder:
	.string "BATTLE TOWER welcomes you!$"

BattleTower1F_Text_BattleTowerYoungster_Placeholder:
	.string "Destroyed by the first opponent in no\n"
	.string "time at all… I'm no good…$"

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

BattleTower1F_Text_ReadBattleTowerRules_Placeholder:
	.string "BATTLE TOWER rules are written here.$"
@ END ditto:import_crystal_events
