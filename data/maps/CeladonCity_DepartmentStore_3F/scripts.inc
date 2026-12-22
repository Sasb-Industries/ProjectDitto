@ Project Ditto (area 4): tells the elevator which floor the player came from.
CeladonCity_DepartmentStore_3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCity_DepartmentStore_3F_OnTransition
	.byte 0

CeladonCity_DepartmentStore_3F_OnTransition::
	setvar VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_3F
	end


@ FireRed's one-time Counter tutor (Emerald's tutor system; texts in data/scripts/ditto_kanto_tutors.inc).
CeladonCity_DepartmentStore_3F_EventScript_CounterTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_COUNTER
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, CeladonCity_DepartmentStore_3F_EventScript_CounterTutor_Taught
	msgbox DittoKanto_Tutor_Text_CounterTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeladonCity_DepartmentStore_3F_EventScript_CounterTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_COUNTER
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, CeladonCity_DepartmentStore_3F_EventScript_CounterTutor_Declined
	msgbox DittoKanto_Tutor_Text_CounterWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_COUNTER
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, CeladonCity_DepartmentStore_3F_EventScript_CounterTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_COUNTER
	special DittoTutorCountLesson
CeladonCity_DepartmentStore_3F_EventScript_CounterTutor_Taught::
	msgbox DittoKanto_Tutor_Text_CounterTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_COUNTER
	call MoveTutor_EventScript_SayIfSpent
	release
	end

CeladonCity_DepartmentStore_3F_EventScript_CounterTutor_Declined::
	msgbox DittoKanto_Tutor_Text_CounterDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_DepartmentStore_3F, translated by tools/ditto/import_frlg_events.py.

CeladonCity_DepartmentStore_3F_EventScript_GBAKid1::
	msgbox CeladonCity_DepartmentStore_3F_Text_OTStandsForOriginalTrainer, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_GBAKid3::
	msgbox CeladonCity_DepartmentStore_3F_Text_HaunterEvolvedOnTrade, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_GBAKid2::
	msgbox CeladonCity_DepartmentStore_3F_Text_BuddyTradingKangaskhanForHaunter, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_LittleGirl::
	msgbox CeladonCity_DepartmentStore_3F_Text_CanIdentifyTradeMonsByID, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_3F_Text_TVGameShop, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV1::
	msgbox CeladonCity_DepartmentStore_3F_Text_AnRPG, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV2::
	msgbox CeladonCity_DepartmentStore_3F_Text_SportsGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV3::
	msgbox CeladonCity_DepartmentStore_3F_Text_PuzzleGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV4::
	msgbox CeladonCity_DepartmentStore_3F_Text_FightingGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_SuperNES::
	msgbox CeladonCity_DepartmentStore_3F_Text_ItsSuperNES, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_Poster::
	msgbox CeladonCity_DepartmentStore_3F_Text_RedGreenBothArePokemon, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_Text_OTStandsForOriginalTrainer:
	.string "Captured POKéMON are registered\n"
	.string "with an ID No. and the OT.\p"
	.string "OT stands for “Original TRAINER” -\n"
	.string "the TRAINER that caught it first.$"

CeladonCity_DepartmentStore_3F_Text_HaunterEvolvedOnTrade:
	.string "Come on, HAUNTER!\p"
	.string "I love HAUNTER!\n"
	.string "I collect them!\p"
	.string "Huh?\p"
	.string "HAUNTER turned into a different\n"
	.string "POKéMON while being traded!$"

CeladonCity_DepartmentStore_3F_Text_BuddyTradingKangaskhanForHaunter:
	.string "All right!\p"
	.string "My buddy's going to trade me his\n"
	.string "KANGASKHAN for my HAUNTER!$"

CeladonCity_DepartmentStore_3F_Text_CanIdentifyTradeMonsByID:
	.string "You can identify POKéMON you get\n"
	.string "in trades by their ID Numbers.$"

CeladonCity_DepartmentStore_3F_Text_TVGameShop:
	.string "3F: TV GAME SHOP$"

CeladonCity_DepartmentStore_3F_Text_AnRPG:
	.string "An RPG!\n"
	.string "There's no time for that!$"

CeladonCity_DepartmentStore_3F_Text_SportsGame:
	.string "A sports game!\n"
	.string "Dad'll like that!$"

CeladonCity_DepartmentStore_3F_Text_PuzzleGame:
	.string "A puzzle game!\n"
	.string "Looks addictive!$"

CeladonCity_DepartmentStore_3F_Text_FightingGame:
	.string "A fighting game!\n"
	.string "Looks tough!$"

CeladonCity_DepartmentStore_3F_Text_ItsSuperNES:
	.string "It's a Super NES.$"

CeladonCity_DepartmentStore_3F_Text_RedGreenBothArePokemon:
	.string "Red and Green!\n"
	.string "Both are POKéMON!$"
@ END ditto:import_frlg_events
