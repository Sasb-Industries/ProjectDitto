
@ Project Ditto: FireRed's Rockets. After CELIO asks for the gemstone the Ruby Path's mouth is open,
@ they are overheard at (37..39, 43) and can be fought; both beaten, they leave.
MtEmber_Exterior_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtEmber_Exterior_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MtEmber_Exterior_OnLoad
	.byte 0

MtEmber_Exterior_OnTransition:
	@ the eavesdropping triggers run while VAR_TEMP_1 is 0
	setvar VAR_TEMP_1, 1
	call_if_set FLAG_DITTO_RUBY_ASKED, MtEmber_Exterior_EventScript_ArmEavesdrop
	call_if_set FLAG_DITTO_MT_EMBER_PASSWORD, MtEmber_Exterior_EventScript_RocketsFaceDown
	end

MtEmber_Exterior_EventScript_ArmEavesdrop::
	call_if_unset FLAG_DITTO_MT_EMBER_PASSWORD, MtEmber_Exterior_EventScript_ListenOn
	return

MtEmber_Exterior_EventScript_ListenOn::
	setvar VAR_TEMP_1, 0
	return

MtEmber_Exterior_EventScript_RocketsFaceDown::
	setobjectmovementtype LOCALID_MT_EMBER_GRUNT1, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MT_EMBER_GRUNT2, MOVEMENT_TYPE_FACE_DOWN
	return

MtEmber_Exterior_OnLoad:
	call_if_set FLAG_DITTO_RUBY_ASKED, MtEmber_Exterior_EventScript_OpenCave
	end

MtEmber_Exterior_EventScript_OpenCave::
	setmetatile 42, 39, 0x346, FALSE  @ METATILE_MtEmber_CaveEntrance
	return

MtEmber_Exterior_EventScript_RocketPasswordScene::
	lockall
	msgbox MtEmber_Exterior_Text_PunchedThroughAtLast
	message MtEmber_Exterior_Text_WhatsPasswordAgain
	waitmessage
	playse SE_PIN
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_QuestionMark
	waitmovement 0
	waitbuttonpress
	msgbox MtEmber_Exterior_Text_FirstPasswordGoldeen
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	call MtEmber_Exterior_EventScript_RocketsFaceDown
	msgbox MtEmber_Exterior_Text_SnoopsBeenListeningIn
	setflag FLAG_DITTO_MT_EMBER_PASSWORD
	setvar VAR_TEMP_1, 1
	releaseall
	end

MtEmber_Exterior_EventScript_Grunt1::
	lock
	goto_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_EventScript_Grunt1Defeated
	goto_if_set FLAG_DITTO_RUBY_ASKED, MtEmber_Exterior_EventScript_BattleGrunt1
	msgbox MtEmber_Exterior_Text_WellTryDiggingHere
	release
	end

MtEmber_Exterior_EventScript_Grunt1Defeated::
	msgbox MtEmber_Exterior_Text_Grunt1PostBattle
	release
	end

MtEmber_Exterior_EventScript_BattleGrunt1::
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox MtEmber_Exterior_Text_Grunt1Intro
	trainerbattle_no_intro TRAINER_KANTO_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_Text_Grunt1Defeat
	msgbox MtEmber_Exterior_Text_Grunt1PostBattle
	goto_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_EventScript_DefeatedBothGrunts
	release
	end

MtEmber_Exterior_EventScript_DefeatedBothGrunts::
	msgbox MtEmber_Exterior_Text_WellRegroupDontStepInsideThere
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MT_EMBER_GRUNT1
	removeobject LOCALID_MT_EMBER_GRUNT2
	fadescreen FADE_FROM_BLACK
	release
	end

MtEmber_Exterior_EventScript_Grunt2::
	lock
	faceplayer
	goto_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_EventScript_DefeatedGrunt2
	goto_if_set FLAG_DITTO_RUBY_ASKED, MtEmber_Exterior_EventScript_BattleGrunt2
	msgbox MtEmber_Exterior_Text_YoureInTheWayGetLost
	closemessage
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MtEmber_Exterior_EventScript_DefeatedGrunt2::
	msgbox MtEmber_Exterior_Text_Grunt2PostBattle
	release
	end

MtEmber_Exterior_EventScript_BattleGrunt2::
	playbgm MUS_RG_ENCOUNTER_ROCKET, FALSE
	msgbox MtEmber_Exterior_Text_Grunt2Intro
	trainerbattle_no_intro TRAINER_KANTO_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_Text_Grunt2Defeat
	msgbox MtEmber_Exterior_Text_Grunt2PostBattle
	goto_if_defeated TRAINER_KANTO_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_EventScript_DefeatedBothGrunts
	release
	end

@ Project Ditto: FireRed's one-time Explosion tutor (Emerald's tutor system, as Kanto's other tutors).
MtEmber_Exterior_EventScript_ExplosionTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_EXPLOSION
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, MtEmber_Exterior_EventScript_ExplosionTutor_Taught
	msgbox DittoKanto_Tutor_Text_ExplosionTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtEmber_Exterior_EventScript_ExplosionTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_EXPLOSION
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, MtEmber_Exterior_EventScript_ExplosionTutor_Declined
	msgbox DittoKanto_Tutor_Text_ExplosionWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_EXPLOSION
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MtEmber_Exterior_EventScript_ExplosionTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_EXPLOSION
	special DittoTutorCountLesson
MtEmber_Exterior_EventScript_ExplosionTutor_Taught::
	msgbox DittoKanto_Tutor_Text_ExplosionTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_EXPLOSION
	call MoveTutor_EventScript_SayIfSpent
	release
	end

MtEmber_Exterior_EventScript_ExplosionTutor_Declined::
	msgbox DittoKanto_Tutor_Text_ExplosionDeclined, MSGBOX_DEFAULT
	release
	end

MtEmber_Exterior_Text_WellTryDiggingHere:
	.string "Over here.\n"
	.string "We'll try digging here.\p"
	.string "That treasure the ADMINS've been\n"
	.string "talking about should be here.$"

MtEmber_Exterior_Text_YoureInTheWayGetLost:
	.string "What the…?\n"
	.string "You're in the way. Get lost.$"

MtEmber_Exterior_Text_PunchedThroughAtLast:
	.string "Whew, punched through at last.\n"
	.string "Let's go treasure hunting!$"

MtEmber_Exterior_Text_WhatsPasswordAgain:
	.string "Any treasure we find, we haul back\n"
	.string "to the WAREHOUSE, understood?\p"
	.string "…Oh, and what're the passwords?\n"
	.string "At the ROCKET WAREHOUSE, I mean.$"

MtEmber_Exterior_Text_FirstPasswordGoldeen:
	.string "What, you forgot the password?\n"
	.string "There're actually two.\p"
	.string "The first one's “GOLDEEN need\n"
	.string "log.”\p"
	.string "And the second one is…$"

MtEmber_Exterior_Text_SnoopsBeenListeningIn:
	.string "Hey!\n"
	.string "This snoop's been listening in!$"

MtEmber_Exterior_Text_Grunt1Intro:
	.string "You've been eavesdropping on us,\n"
	.string "haven't you?$"

MtEmber_Exterior_Text_Grunt1Defeat:
	.string "Huh, what?$"

MtEmber_Exterior_Text_Grunt1PostBattle:
	.string "Why'd you have to win?$"

MtEmber_Exterior_Text_Grunt2Intro:
	.string "Trying to horn in on our treasure?\n"
	.string "Don't bet on it!$"

MtEmber_Exterior_Text_Grunt2Defeat:
	.string "Wait!\n"
	.string "But how?$"

MtEmber_Exterior_Text_Grunt2PostBattle:
	.string "Develop amnesia conveniently and\n"
	.string "forget everything you heard!$"

MtEmber_Exterior_Text_WellRegroupDontStepInsideThere:
	.string "What a setback…\n"
	.string "We'll have to regroup.\p"
	.string "You! Don't even think about taking\n"
	.string "a step inside here!\p"
	.string "If you know what's good for you,\n"
	.string "don't even think about this!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for MtEmber_Exterior, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION MtEmber_Exterior_OnTransition; MAP_SCRIPT_ON_LOAD MtEmber_Exterior_OnLoad
@ FireRed trigger not placed: (37, 43) VAR_MAP_SCENE_MT_EMBER_EXTERIOR == 1 -> MtEmber_Exterior_EventScript_RocketPasswordScene
@ FireRed trigger not placed: (38, 43) VAR_MAP_SCENE_MT_EMBER_EXTERIOR == 1 -> MtEmber_Exterior_EventScript_RocketPasswordScene
@ FireRed trigger not placed: (39, 43) VAR_MAP_SCENE_MT_EMBER_EXTERIOR == 1 -> MtEmber_Exterior_EventScript_RocketPasswordScene

MtEmber_Exterior_EventScript_Jocelyn::
	trainerbattle_single TRAINER_KANTO_CRUSH_GIRL_JOCELYN, MtEmber_Exterior_Text_JocelynIntro, MtEmber_Exterior_Text_JocelynDefeat
	msgbox MtEmber_Exterior_Text_JocelynPostBattle, MSGBOX_AUTOCLOSE
	end

MtEmber_Exterior_EventScript_Logan::
	trainerbattle_single TRAINER_KANTO_PKMN_RANGER_LOGAN, MtEmber_Exterior_Text_LoganIntro, MtEmber_Exterior_Text_LoganDefeat
	msgbox MtEmber_Exterior_Text_LoganPostBattle, MSGBOX_AUTOCLOSE
	end

MtEmber_Exterior_EventScript_Beth::
	trainerbattle_single TRAINER_KANTO_PKMN_RANGER_BETH, MtEmber_Exterior_Text_BethIntro, MtEmber_Exterior_Text_BethDefeat
	msgbox MtEmber_Exterior_Text_BethPostBattle, MSGBOX_AUTOCLOSE
	end

MtEmber_Exterior_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end

MtEmber_Exterior_EventScript_ItemFireStone::
	finditem ITEM_FIRE_STONE
	end

MtEmber_Exterior_EventScript_ItemDireHit::
	finditem ITEM_DIRE_HIT
	end

MtEmber_Exterior_Text_JocelynIntro:
	.string "I've been in training so I can mend\n"
	.string "my broken heart…\p"
	.string "It toughened me up physically at\n"
	.string "least! Hi-yah!$"

MtEmber_Exterior_Text_JocelynDefeat:
	.string "I think I tried to overdo it…$"

MtEmber_Exterior_Text_JocelynPostBattle:
	.string "The way you battle, it reminds me\n"
	.string "of the guy who dumped me…$"

MtEmber_Exterior_Text_LoganIntro:
	.string "An active volcano is one that's\n"
	.string "erupting, or about to.$"

MtEmber_Exterior_Text_LoganDefeat:
	.string "Whew… That was hot!\n"
	.string "Sweat's erupting from me!$"

MtEmber_Exterior_Text_LoganPostBattle:
	.string "They say there're over 1,500\n"
	.string "active volcanoes in the world.\p"
	.string "Just thinking about them makes me\n"
	.string "feel all hot and gooey inside!$"

MtEmber_Exterior_Text_BethIntro:
	.string "Do you know how caves form inside\n"
	.string "volcanoes?$"

MtEmber_Exterior_Text_BethDefeat:
	.string "Atchah!\n"
	.string "You're shockingly good!$"

MtEmber_Exterior_Text_BethPostBattle:
	.string "When lava at the surface of magma\n"
	.string "hardens, and the magma inside flows\l"
	.string "out, caverns are left behind.$"
@ END ditto:import_frlg_events
