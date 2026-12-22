
@ FireRed's one-time Substitute tutor (Emerald's tutor system; texts in data/scripts/ditto_kanto_tutors.inc).
FuchsiaCity_EventScript_SubstituteTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_SUBSTITUTE
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, FuchsiaCity_EventScript_SubstituteTutor_Taught
	msgbox DittoKanto_Tutor_Text_SubstituteTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FuchsiaCity_EventScript_SubstituteTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_SUBSTITUTE
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, FuchsiaCity_EventScript_SubstituteTutor_Declined
	msgbox DittoKanto_Tutor_Text_SubstituteWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_SUBSTITUTE
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, FuchsiaCity_EventScript_SubstituteTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_SUBSTITUTE
	special DittoTutorCountLesson
FuchsiaCity_EventScript_SubstituteTutor_Taught::
	msgbox DittoKanto_Tutor_Text_SubstituteTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_SUBSTITUTE
	call MoveTutor_EventScript_SayIfSpent
	release
	end

FuchsiaCity_EventScript_SubstituteTutor_Declined::
	msgbox DittoKanto_Tutor_Text_SubstituteDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION FuchsiaCity_OnTransition

FuchsiaCity_MapScripts::
	.byte 0

FuchsiaCity_EventScript_Erik::
	msgbox FuchsiaCity_Text_WheresSara, MSGBOX_NPC
	end

FuchsiaCity_EventScript_Youngster::
	msgbox FuchsiaCity_Text_ItemBallInThere, MSGBOX_NPC
	end

FuchsiaCity_EventScript_LittleBoy::
	msgbox FuchsiaCity_Text_DidYouTrySafariGame, MSGBOX_NPC
	end

FuchsiaCity_EventScript_OldMan::
	msgbox FuchsiaCity_Text_SafariZoneZooInFront, MSGBOX_NPC
	end

FuchsiaCity_EventScript_Lass::
	lock
	faceplayer
	msgbox FuchsiaCity_Text_MyFatherIsGymLeader
	release
	end

FuchsiaCity_EventScript_CitySign::
	msgbox FuchsiaCity_Text_CitySign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_SafariZoneSign::
	msgbox FuchsiaCity_Text_SafariZoneSign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_GymSign::
	lockall
	msgbox FuchsiaCity_Text_GymSign
	releaseall
	end

FuchsiaCity_EventScript_WardensHomeSign::
	msgbox FuchsiaCity_Text_WardensHomeSign, MSGBOX_SIGN
	end

FuchsiaCity_EventScript_VoltorbSign::
	lockall
	showmonpic SPECIES_VOLTORB, 10, 3
	msgbox FuchsiaCity_Text_VoltorbSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_SlowpokeSign::
	lockall
	showmonpic SPECIES_SLOWPOKE, 10, 3
	msgbox FuchsiaCity_Text_SlowpokeSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_ChanseySign::
	lockall
	showmonpic SPECIES_CHANSEY, 10, 3
	msgbox FuchsiaCity_Text_ChanseySign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_KangaskhanSign::
	lockall
	showmonpic SPECIES_KANGASKHAN, 10, 3
	msgbox FuchsiaCity_Text_KangaskhanSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_FossilMonSign::
	lockall
	goto_if_set FLAG_KANTO_GOT_DOME_FOSSIL, FuchsiaCity_EventScript_OmanyteSign
	showmonpic SPECIES_KABUTO, 10, 3
	msgbox FuchsiaCity_Text_KabutoSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_OmanyteSign::
	showmonpic SPECIES_OMANYTE, 10, 3
	msgbox FuchsiaCity_Text_OmanyteSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_LaprasSign::
	lockall
	showmonpic SPECIES_LAPRAS, 10, 3
	msgbox FuchsiaCity_Text_LaprasSign
	hidemonpic
	releaseall
	end

FuchsiaCity_EventScript_SafariGameSign::
	msgbox FuchsiaCity_Text_SafariGameSign, MSGBOX_SIGN
	end

FuchsiaCity_Text_WheresSara:
	.string "ERIK: Where's SARA?\n"
	.string "I said I'd meet her here.$"

FuchsiaCity_Text_ItemBallInThere:
	.string "That item ball in there…\n"
	.string "Were you wanting that?\p"
	.string "Me, too!\n"
	.string "…Huh? That's a POKéMON?$"

FuchsiaCity_Text_DidYouTrySafariGame:
	.string "Did you try the SAFARI GAME?\p"
	.string "There are some rare POKéMON that\n"
	.string "can only be caught there.$"

FuchsiaCity_Text_SafariZoneZooInFront:
	.string "The SAFARI ZONE has a zoo in front\n"
	.string "of the entrance.\p"
	.string "Out back is the SAFARI GAME for\n"
	.string "catching POKéMON.$"

FuchsiaCity_Text_MyFatherIsGymLeader:
	.string "My father is the GYM LEADER of\n"
	.string "this town.\p"
	.string "I'm training to use POISON POKéMON\n"
	.string "as well as my father.$"

FuchsiaCity_Text_CitySign:
	.string "FUCHSIA CITY\n"
	.string "Behold! It's Passion Pink!$"

FuchsiaCity_Text_SafariZoneSign:
	.string "POKéMON PARADISE\n"
	.string "SAFARI ZONE$"

FuchsiaCity_Text_GymSign:
	.string "FUCHSIA CITY POKéMON GYM\n"
	.string "LEADER: KOGA\l"
	.string "The Poisonous Ninja Master$"

FuchsiaCity_Text_WardensHomeSign:
	.string "SAFARI ZONE\n"
	.string "WARDEN'S HOME$"

FuchsiaCity_Text_VoltorbSign:
	.string "Name: VOLTORB\n"
	.string "The very image of a POKé BALL.$"

FuchsiaCity_Text_SlowpokeSign:
	.string "Name: SLOWPOKE\n"
	.string "Friendly and very slow moving.$"

FuchsiaCity_Text_ChanseySign:
	.string "Name: CHANSEY\n"
	.string "Catching one is all up to chance.$"

FuchsiaCity_Text_KangaskhanSign:
	.string "Name: KANGASKHAN\p"
	.string "A maternal POKéMON that raises its\n"
	.string "young in a pouch on its belly.$"

FuchsiaCity_Text_KabutoSign:
	.string "Name: KABUTO\n"
	.string "An extremely rare POKéMON that was\l"
	.string "regenerated from a fossil.$"

FuchsiaCity_Text_OmanyteSign:
	.string "Name: OMANYTE\n"
	.string "An extremely rare POKéMON that was\l"
	.string "regenerated from a fossil.$"

FuchsiaCity_Text_LaprasSign:
	.string "Name: LAPRAS\n"
	.string "AKA the king of the seas.$"

FuchsiaCity_Text_SafariGameSign:
	.string "SAFARI GAME\n"
	.string "POKéMON-U-CATCH!$"
@ END ditto:import_frlg_events
