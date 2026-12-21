@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUndergroundSwitchRoomEntrances, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): GoldenrodUndergroundSwitchRoomEntrancesNoop1Scene, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE
@ Crystal scene script not ported (story state): GoldenrodUndergroundSwitchRoomEntrancesNoop2Scene, SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodUndergroundSwitchRoomEntrancesUpdateDoorPositionsCallback
@ Crystal trigger not placed: (19, 4) SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE -> UndergroundRivalScene1
@ Crystal trigger not placed: (19, 5) SCENE_GOLDENRODUNDERGROUNDSWITCHROOMENTRANCES_RIVAL_BATTLE -> UndergroundRivalScene2

GoldenrodUndergroundSwitchRoomEntrances_MapScripts::
	.byte 0

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarDuncan::
	trainerbattle_single TRAINER_JOHTO_BURGLAR_DUNCAN, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanBeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerBurglarEddie::
	trainerbattle_single TRAINER_JOHTO_BURGLAR_EDDIE, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText, GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieBeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM13::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_13, GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM13BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM13AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM11::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_11, GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM11BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM11AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntM25::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_25, GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntM25BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntM25AfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUndergroundSwitchRoomEntrances_TrainerGruntF3::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_3, GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText, GoldenrodUndergroundSwitchRoomEntrances_GruntF3BeatenText
	msgbox GoldenrodUndergroundSwitchRoomEntrances_GruntF3AfterBattleText, MSGBOX_AUTOCLOSE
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

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanSeenText:
	.string "Fork over your goodies!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanBeatenText:
	.string "Mercy!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarDuncanAfterBattleText:
	.string "Steal and sell! That's basic in crime,\n"
	.string "kid!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieSeenText:
	.string "They ditched this project before they\n"
	.string "finished.\p"
	.string "I'm searching for leftover loot.$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieBeatenText:
	.string "Over the top!$"

GoldenrodUndergroundSwitchRoomEntrances_BurglarEddieAfterBattleText:
	.string "UNDERGROUND WARE-HOUSE?\p"
	.string "What do you want to go there for?\p"
	.string "There's nothing down there.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13SeenText:
	.string "I don't care if you're lost.\p"
	.string "You show up here, you're nothing but a\n"
	.string "victim!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13BeatenText:
	.string "Urk! Yeah, think you're cool, huh?$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM13AfterBattleText:
	.string "You must have ice in your veins to dis\n"
	.string "TEAM ROCKET.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11SeenText:
	.string "Open one shutter, another closes.\p"
	.string "Bet you can't get where you want!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11BeatenText:
	.string "Drat! I was sunk by indecision!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM11AfterBattleText:
	.string "I'm confused too… The switch on the end\n"
	.string "is the one to press first, but…$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25SeenText:
	.string "Kwahaha!\p"
	.string "Confounded by the shutters, are we?\p"
	.string "I'll let you in on a secret if you can\n"
	.string "beat me!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25BeatenText:
	.string "Uwww… I blew it.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntM25AfterBattleText:
	.string "All right. A hint!\p"
	.string "Change the order of switching.\p"
	.string "That'll change the ways the shutters\n"
	.string "open and close.$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3SeenText:
	.string "Are you lost? No, you can't be.\p"
	.string "You don't have that scared look.\p"
	.string "I'll give you something to be scared\n"
	.string "about!$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3BeatenText:
	.string "How could you?$"

GoldenrodUndergroundSwitchRoomEntrances_GruntF3AfterBattleText:
	.string "Go wherever you'd like! Get lost! See if\n"
	.string "I care!$"

GoldenrodUndergroundSwitchRoomEntrances_TeacherText:
	.string "There are some shops downstairs…\p"
	.string "But there are also trainers.\p"
	.string "I'm scared to go down there.$"

GoldenrodUndergroundSwitchRoomEntrances_SuperNerdText:
	.string "I was challenged to a battle\n"
	.string "downstairs.\p"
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
