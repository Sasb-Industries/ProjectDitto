
@ Project Ditto: FireRed's two grunts as they are before Celio's (post-league) errand: talk only, no battle.
MtEmber_Exterior_EventScript_Grunt1::
	lock
	msgbox MtEmber_Exterior_Text_WellTryDiggingHere
	release
	end

MtEmber_Exterior_EventScript_Grunt2::
	lock
	faceplayer
	msgbox MtEmber_Exterior_Text_YoureInTheWayGetLost
	closemessage
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_FaceOriginalDirection
	waitmovement 0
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

@ Project Ditto: FireRed's one-time Explosion tutor (Emerald's tutor system, as Kanto's other tutors).
MtEmber_Exterior_EventScript_ExplosionTutor::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_TUTOR_EXPLOSION, MtEmber_Exterior_EventScript_ExplosionTutor_Taught
	msgbox DittoKanto_Tutor_Text_ExplosionTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtEmber_Exterior_EventScript_ExplosionTutor_Declined
	call MoveTutor_EventScript_CanOnlyBeLearnedOnce
	goto_if_eq VAR_RESULT, NO, MtEmber_Exterior_EventScript_ExplosionTutor_Declined
	msgbox DittoKanto_Tutor_Text_ExplosionWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_EXPLOSION
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MtEmber_Exterior_EventScript_ExplosionTutor_Declined
	setflag FLAG_KANTO_TUTOR_EXPLOSION
MtEmber_Exterior_EventScript_ExplosionTutor_Taught::
	msgbox DittoKanto_Tutor_Text_ExplosionTaught, MSGBOX_DEFAULT
	release
	end

MtEmber_Exterior_EventScript_ExplosionTutor_Declined::
	msgbox DittoKanto_Tutor_Text_ExplosionDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for MtEmber_Exterior, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION MtEmber_Exterior_OnTransition; MAP_SCRIPT_ON_LOAD MtEmber_Exterior_OnLoad
@ FireRed trigger not placed: (37, 43) VAR_MAP_SCENE_MT_EMBER_EXTERIOR == 1 -> MtEmber_Exterior_EventScript_RocketPasswordScene
@ FireRed trigger not placed: (38, 43) VAR_MAP_SCENE_MT_EMBER_EXTERIOR == 1 -> MtEmber_Exterior_EventScript_RocketPasswordScene
@ FireRed trigger not placed: (39, 43) VAR_MAP_SCENE_MT_EMBER_EXTERIOR == 1 -> MtEmber_Exterior_EventScript_RocketPasswordScene

MtEmber_Exterior_MapScripts::
	.byte 0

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
