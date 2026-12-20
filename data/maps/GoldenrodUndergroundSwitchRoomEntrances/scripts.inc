@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUndergroundSwitchRoomEntrances, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): GoldenrodUndergroundSwitchRoomEntrancesNoop1Scene, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE
@ Crystal scene script not ported (story state): GoldenrodUndergroundSwitchRoomEntrancesNoop2Scene, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback
@ Crystal trigger not placed: (19, 4) SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE -> UndergroundRivalScene1
@ Crystal trigger not placed: (19, 5) SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE -> UndergroundRivalScene2

GoldenrodUndergroundSwitchRoomEntrances_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBurglarDuncan)
GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBurglarEddie)
GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM13)
GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM11)
GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM25)
GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntF3)
GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText_Placeholder, MSGBOX_NPC
	end

GoldenrodUndergroundSwitchRoomEntrances_TeacherScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_TeacherText, MSGBOX_NPC
	end

GoldenrodUndergroundSwitchRoomEntrances_SuperNerdScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_SuperNerdText, MSGBOX_NPC
	end

GoldenrodUndergroundSwitchRoomEntrances_SmokeBall::
	finditem ITEM_SMOKE_BALL
	end

GoldenrodUndergroundSwitchRoomEntrances_FullHeal::
	finditem ITEM_FULL_HEAL
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
GoldenrodUndergroundSwitchRoomEntrances_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (cutscene: playsound; Crystal Switch1Script)
GoldenrodUndergroundSwitchRoomEntrances_Switch1Script::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch1_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (cutscene: playsound; Crystal Switch2Script)
GoldenrodUndergroundSwitchRoomEntrances_Switch2Script::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch2_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (cutscene: playsound; Crystal Switch3Script)
GoldenrodUndergroundSwitchRoomEntrances_Switch3Script::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch3_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (cutscene: playsound; Crystal EmergencySwitchScript)
GoldenrodUndergroundSwitchRoomEntrances_EmergencySwitchScript::
	msgbox GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Emergency_Placeholder, MSGBOX_SIGN
	end

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText_Placeholder:
	.string "Fork over your goodies!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText_Placeholder:
	.string "They ditched this project before they\n"
	.string "finished.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText_Placeholder:
	.string "I don't care if you're lost.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText_Placeholder:
	.string "Open one shutter, another closes.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText_Placeholder:
	.string "Kwahaha!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText_Placeholder:
	.string "Are you lost? No, you can't be.$"

GoldenrodUndergroundSwitchRoomEntrances_TeacherText:
	.string "There are some shops downstairs…\p"
	.string "But there are also trainers.\p"
	.string "I'm scared to go down there.$"

GoldenrodUndergroundSwitchRoomEntrances_SuperNerdText:
	.string "I was challenged to a battle\n"
	.string "down-stairs.\p"
	.string "It's rough down there. You'd better be\n"
	.string "careful.$"

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch1_Placeholder:
	.string "It's labeled SWITCH 1.$"

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch2_Placeholder:
	.string "It's labeled SWITCH 2.$"

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Switch3_Placeholder:
	.string "It's labeled SWITCH 3.$"

GoldenrodUndergroundSwitchRoomEntrances_SwitchRoomText_Emergency_Placeholder:
	.string "It's labeled EMERGENCY.$"
@ END ditto:import_crystal_events
