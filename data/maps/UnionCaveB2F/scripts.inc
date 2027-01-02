
@ ---- Area 2 hand scripts (Project Ditto). Crystal's Friday LAPRAS: it appears only on Fridays and only once a day
@ (FLAG_DAILY_JOHTO_A2_UNION_CAVE_LAPRAS, cleared at midnight), gone for the day however the battle ends.
@ Level 55: static levels are multiples of 5 (the bugsy stage's wild band tops at 57).
UnionCaveB2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, UnionCaveB2F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, UnionCaveB2F_OnResume
	.byte 0

UnionCaveB2F_OnTransition::
	goto_if_set FLAG_DAILY_JOHTO_A2_UNION_CAVE_LAPRAS, UnionCaveB2F_OnTransition_Hide
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_FRIDAY, UnionCaveB2F_OnTransition_Show
UnionCaveB2F_OnTransition_Hide::
	setflag FLAG_JOHTO_HIDE_UNION_CAVE_B2F_LAPRAS
	end

UnionCaveB2F_OnTransition_Show::
	clearflag FLAG_JOHTO_HIDE_UNION_CAVE_B2F_LAPRAS
	end

UnionCaveB2F_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, UnionCaveB2F_RemoveLapras
	end

UnionCaveB2F_RemoveLapras::
	removeobject VAR_LAST_TALKED
	return

UnionCaveB2F_UnionCaveLapras::
	lock
	faceplayer
	setwildbattle SPECIES_LAPRAS, 55
@ Project Ditto: Friday's LAPRAS has perfect IVs and full HP and SP. ATK EVs
	special DittoMakeEnemyMonPerfectLapras
	waitse
	playmoncry SPECIES_LAPRAS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_DAILY_JOHTO_A2_UNION_CAVE_LAPRAS
	setflag FLAG_JOHTO_HIDE_UNION_CAVE_B2F_LAPRAS
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	release
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for UnionCaveB2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, UnionCaveB2FLaprasCallback

UnionCaveB2F_TrainerCooltrainermNick::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_NICK, UnionCaveB2F_CooltrainermNickSeenText, UnionCaveB2F_CooltrainermNickBeatenText
	msgbox UnionCaveB2F_CooltrainermNickAfterBattleText, MSGBOX_AUTOCLOSE
	end

UnionCaveB2F_TrainerCooltrainerfGwen::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_GWEN, UnionCaveB2F_CooltrainerfGwenSeenText, UnionCaveB2F_CooltrainerfGwenBeatenText
	msgbox UnionCaveB2F_CooltrainerfGwenAfterBattleText, MSGBOX_AUTOCLOSE
	end

UnionCaveB2F_TrainerCooltrainerfEmma::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_EMMA, UnionCaveB2F_CooltrainerfEmmaSeenText, UnionCaveB2F_CooltrainerfEmmaBeatenText
	msgbox UnionCaveB2F_CooltrainerfEmmaAfterBattleText, MSGBOX_AUTOCLOSE
	end

UnionCaveB2F_Elixer::
	finditem ITEM_MAX_ELIXIR
	end

UnionCaveB2F_HyperPotion::
	finditem ITEM_FULL_RESTORE
	end

UnionCaveB2F_CooltrainermNickSeenText:
	.string "There are two kinds of people.\p"
	.string "Those who have style, and those who\n"
	.string "don't.\p"
	.string "What kind of person are you?$"

UnionCaveB2F_CooltrainermNickBeatenText:
	.string "You've got dazzling style!$"

UnionCaveB2F_CooltrainermNickAfterBattleText:
	.string "Your POKéMON style is stunning and\n"
	.string "colorful, I admit.\p"
	.string "You'll just keep getting better!$"

UnionCaveB2F_CooltrainerfGwenSeenText:
	.string "I'm in training. Care for a round?$"

UnionCaveB2F_CooltrainerfGwenBeatenText:
	.string "Aww, no! You're too good for me.$"

UnionCaveB2F_CooltrainerfGwenAfterBattleText:
	.string "I'm going to train by myself until I\n"
	.string "improve.$"

UnionCaveB2F_CooltrainerfEmmaSeenText:
	.string "If the POKéMON I liked were there, I'd\n"
	.string "go anywhere.\p"
	.string "That's what a real trainer does.$"

UnionCaveB2F_CooltrainerfEmmaBeatenText:
	.string "I'd rather pet my babies than this!$"

UnionCaveB2F_CooltrainerfEmmaAfterBattleText:
	.string "Just once a week, a POKéMON comes to\n"
	.string "the water's edge.\p"
	.string "I wanted to see that POKéMON…$"
@ END ditto:import_crystal_events
