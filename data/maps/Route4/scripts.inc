
@ FireRed's one-time MegaPunch tutor (Emerald's tutor system; texts in data/scripts/ditto_kanto_tutors.inc).
Route4_EventScript_MegaPunchTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_PUNCH
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, Route4_EventScript_MegaPunchTutor_Taught
	msgbox DittoKanto_Tutor_Text_MegaPunchTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route4_EventScript_MegaPunchTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_PUNCH
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, Route4_EventScript_MegaPunchTutor_Declined
	msgbox DittoKanto_Tutor_Text_MegaPunchWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_PUNCH
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, Route4_EventScript_MegaPunchTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_PUNCH
	special DittoTutorCountLesson
Route4_EventScript_MegaPunchTutor_Taught::
	msgbox DittoKanto_Tutor_Text_MegaPunchTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_PUNCH
	call MoveTutor_EventScript_SayIfSpent
	release
	end

Route4_EventScript_MegaPunchTutor_Declined::
	msgbox DittoKanto_Tutor_Text_MegaPunchDeclined, MSGBOX_DEFAULT
	release
	end

@ FireRed's one-time MegaKick tutor (Emerald's tutor system; texts in data/scripts/ditto_kanto_tutors.inc).
Route4_EventScript_MegaKickTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_KICK
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, Route4_EventScript_MegaKickTutor_Taught
	msgbox DittoKanto_Tutor_Text_MegaKickTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route4_EventScript_MegaKickTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_KICK
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, Route4_EventScript_MegaKickTutor_Declined
	msgbox DittoKanto_Tutor_Text_MegaKickWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_KICK
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, Route4_EventScript_MegaKickTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_KICK
	special DittoTutorCountLesson
Route4_EventScript_MegaKickTutor_Taught::
	msgbox DittoKanto_Tutor_Text_MegaKickTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_MEGA_KICK
	call MoveTutor_EventScript_SayIfSpent
	release
	end

Route4_EventScript_MegaKickTutor_Declined::
	msgbox DittoKanto_Tutor_Text_MegaKickDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route4, translated by tools/ditto/import_frlg_events.py.

Route4_MapScripts::
	.byte 0

Route4_EventScript_Woman::
	msgbox Route4_Text_TrippedOverGeodude, MSGBOX_NPC
	end

Route4_EventScript_Crissy::
	trainerbattle_single TRAINER_KANTO_LASS_CRISSY, Route4_Text_CrissyIntro, Route4_Text_CrissyDefeat
	msgbox Route4_Text_CrissyPostBattle, MSGBOX_AUTOCLOSE
	end

Route4_EventScript_ItemTM05::
	finditem ITEM_TM05
	end

Route4_EventScript_Boy::
	lock
	faceplayer
	msgbox Route4_Text_PeopleLikeAndRespectBrock
	release
	end

Route4_EventScript_MtMoonSign::
	msgbox Route4_Text_MtMoonEntrance, MSGBOX_SIGN
	end

Route4_EventScript_RouteSign::
	msgbox Route4_Text_RouteSign, MSGBOX_SIGN
	end

Route4_Text_TrippedOverGeodude:
	.string "Ouch! I tripped over a rocky\n"
	.string "POKéMON, GEODUDE!$"

Route4_Text_CrissyIntro:
	.string "I came to MT. MOON in search of\n"
	.string "mushroom POKéMON.$"

Route4_Text_CrissyDefeat:
	.string "After all I did to catch them!$"

Route4_Text_CrissyPostBattle:
	.string "There might not be any more\n"
	.string "mushrooms here.\p"
	.string "I think I got them all.$"

Route4_Text_PeopleLikeAndRespectBrock:
	.string "Oh, wow, that's the BOULDERBADGE!\n"
	.string "You got it from BROCK, didn't you?\p"
	.string "BROCK is cool. He's not just tough.\n"
	.string "People like and respect him.\p"
	.string "I want to become a GYM LEADER\n"
	.string "like him.$"

Route4_Text_MtMoonEntrance:
	.string "MT. MOON\n"
	.string "Tunnel Entrance$"

Route4_Text_RouteSign:
	.string "ROUTE 4\n"
	.string "MT. MOON - CERULEAN CITY$"
@ END ditto:import_frlg_events
