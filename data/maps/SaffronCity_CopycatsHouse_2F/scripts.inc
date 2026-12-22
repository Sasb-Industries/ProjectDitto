
@ The Copycat: with a POKe DOLL, FireRed's one-time MIMIC tutor (the doll is taken); without
@ one, FireRed's mimicry. Texts in data/scripts/ditto_kanto_tutors.inc.
SaffronCity_CopycatsHouse_2F_EventScript_Copycat::
	lock
	faceplayer
	checkitem ITEM_POKE_DOLL
	goto_if_eq VAR_RESULT, TRUE, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Tutor
	checkplayergender
	call_if_eq VAR_RESULT, MALE, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_HobbyMale
	call_if_eq VAR_RESULT, FEMALE, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_HobbyFemale
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Copycat_HobbyMale::
	msgbox DittoKanto_Tutor_Text_MimickingFavoriteHobbyMale, MSGBOX_DEFAULT
	return

SaffronCity_CopycatsHouse_2F_EventScript_Copycat_HobbyFemale::
	msgbox DittoKanto_Tutor_Text_MimickingFavoriteHobbyFemale, MSGBOX_DEFAULT
	return

SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Tutor::
	setvar VAR_0x8005, TUTOR_MOVE_MIMIC
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Taught
	msgbox DittoKanto_Tutor_Text_MimicTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Declined
	setvar VAR_0x8005, TUTOR_MOVE_MIMIC
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Declined
	msgbox DittoKanto_Tutor_Text_MimicWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_MIMIC
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Declined
	removeitem ITEM_POKE_DOLL
	setvar VAR_0x8005, TUTOR_MOVE_MIMIC
	special DittoTutorCountLesson
SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Taught::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_TaughtMale
	call_if_eq VAR_RESULT, FEMALE, SaffronCity_CopycatsHouse_2F_EventScript_Copycat_TaughtFemale
	setvar VAR_0x8005, TUTOR_MOVE_MIMIC
	call MoveTutor_EventScript_SayIfSpent
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Copycat_TaughtMale::
	msgbox DittoKanto_Tutor_Text_MimicTaughtMale, MSGBOX_DEFAULT
	return

SaffronCity_CopycatsHouse_2F_EventScript_Copycat_TaughtFemale::
	msgbox DittoKanto_Tutor_Text_MimicTaughtFemale, MSGBOX_DEFAULT
	return

SaffronCity_CopycatsHouse_2F_EventScript_Copycat_Declined::
	msgbox DittoKanto_Tutor_Text_MimicDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SaffronCity_CopycatsHouse_2F, translated by tools/ditto/import_frlg_events.py.

SaffronCity_CopycatsHouse_2F_MapScripts::
	.byte 0

SaffronCity_CopycatsHouse_2F_EventScript_Doduo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
	msgbox SaffronCity_CopycatsHouse_2F_Text_Doduo
	waitmoncry
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Doll::
	lock
	msgbox SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Computer::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MySecrets, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_EventScript_Game::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_Text_Doduo:
	.string "DODUO: Giiih!\p"
	.string "PRETTY MIRROR LOOK AT ME,\n"
	.string "SEE HOW PRETTY I CAN BE?$"

SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll:
	.string "This is a rare POKéMON!\n"
	.string "Huh? It's only a doll!$"

SaffronCity_CopycatsHouse_2F_Text_MySecrets:
	.string "…\p"
	.string "My Secrets!\p"
	.string "Skill: Mimicry!\n"
	.string "Hobby: Collecting dolls!\l"
	.string "Favorite POKéMON: CLEFAIRY!$"

SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket:
	.string "A game with MARIO wearing a bucket\n"
	.string "on his head!$"
@ END ditto:import_frlg_events
