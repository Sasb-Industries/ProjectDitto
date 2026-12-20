@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PewterCity, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION PewterCity_OnTransition
@ FireRed trigger not placed: (42, 21) VAR_MAP_SCENE_PEWTER_CITY == 0 -> PewterCity_EventScript_GymGuideTriggerTop
@ FireRed trigger not placed: (42, 22) VAR_MAP_SCENE_PEWTER_CITY == 0 -> PewterCity_EventScript_GymGuideTriggerMid
@ FireRed trigger not placed: (42, 23) VAR_MAP_SCENE_PEWTER_CITY == 0 -> PewterCity_EventScript_GymGuideTriggerBottom
@ FireRed trigger not placed: (43, 23) VAR_MAP_SCENE_PEWTER_CITY == 0 -> PewterCity_EventScript_GymGuideTriggerRight
@ FireRed trigger not placed: (46, 21) VAR_MAP_SCENE_PEWTER_CITY == 1 -> PewterCity_EventScript_RunningShoesAideTriggerTop
@ FireRed trigger not placed: (46, 22) VAR_MAP_SCENE_PEWTER_CITY == 1 -> PewterCity_EventScript_RunningShoesAideTriggerMid
@ FireRed trigger not placed: (46, 23) VAR_MAP_SCENE_PEWTER_CITY == 1 -> PewterCity_EventScript_RunningShoesAideTriggerBottom

PewterCity_MapScripts::
	.byte 0

PewterCity_EventScript_Lass::
	msgbox PewterCity_Text_ClefairyCameFromMoon, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed PewterCity_EventScript_MuseumGuide)
PewterCity_EventScript_MuseumGuide::
	msgbox PewterCity_Text_DidYouCheckOutMuseum_Placeholder, MSGBOX_NPC
	end

PewterCity_EventScript_FatMan::
	lock
	faceplayer
	msgbox PewterCity_Text_BrockOnlySeriousTrainerHere
	release
	end

@ Project Ditto placeholder: needs hand script (depends on story state: goto_if_eq; FireRed PewterCity_EventScript_BugCatcher)
PewterCity_EventScript_BugCatcher::
	msgbox PewterCity_Text_DoYouKnowWhatImDoing_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed PewterCity_EventScript_GymGuide)
PewterCity_EventScript_GymGuide::
	msgbox PewterCity_Text_BrocksLookingForChallengersFollowMe_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; FireRed PewterCity_EventScript_RunningShoesAide)
PewterCity_EventScript_RunningShoesAide::
	msgbox PewterCity_Text_OhPlayer_Placeholder, MSGBOX_NPC
	end

PewterCity_EventScript_MuseumSign::
	msgbox PewterCity_Text_MuseumOfScience, MSGBOX_SIGN
	end

PewterCity_EventScript_PoliceNotice::
	msgbox PewterCity_Text_CallPoliceIfInfoOnThieves, MSGBOX_SIGN
	end

PewterCity_EventScript_GymSign::
	lockall
	msgbox PewterCity_Text_GymSign
	releaseall
	end

PewterCity_EventScript_TrainerTips::
	msgbox PewterCity_Text_TrainerTipsEarningEXP, MSGBOX_SIGN
	end

PewterCity_EventScript_CitySign::
	msgbox PewterCity_Text_CitySign, MSGBOX_SIGN
	end

PewterCity_Text_ClefairyCameFromMoon:
	.string "CLEFAIRY came from the moon.\n"
	.string "That's what the rumor is.\p"
	.string "They appeared after MOON STONES\n"
	.string "fell on MT. MOON.$"

PewterCity_Text_DidYouCheckOutMuseum_Placeholder:
	.string "Did you check out the MUSEUM?$"

PewterCity_Text_BrockOnlySeriousTrainerHere:
	.string "There aren't many serious POKéMON\n"
	.string "TRAINERS here.\p"
	.string "They're all like BUG CATCHERS,\n"
	.string "you know, just hobbyists.\p"
	.string "But PEWTER GYM's BROCK isn't like\n"
	.string "that, not one bit.$"

PewterCity_Text_DoYouKnowWhatImDoing_Placeholder:
	.string "Psssst!\n"
	.string "Do you know what I'm doing?$"

PewterCity_Text_BrocksLookingForChallengersFollowMe_Placeholder:
	.string "You're a TRAINER, right?$"

PewterCity_Text_OhPlayer_Placeholder:
	.string "Oh, {PLAYER}{KUN}!$"

PewterCity_Text_MuseumOfScience:
	.string "PEWTER MUSEUM OF SCIENCE$"

PewterCity_Text_CallPoliceIfInfoOnThieves:
	.string "NOTICE!\p"
	.string "Thieves have been stealing POKéMON\n"
	.string "fossils from MT. MOON.\p"
	.string "Please call the PEWTER POLICE if\n"
	.string "you have any information.$"

PewterCity_Text_GymSign:
	.string "PEWTER CITY POKéMON GYM\n"
	.string "LEADER: BROCK\l"
	.string "The Rock-Solid POKéMON TRAINER!$"

PewterCity_Text_TrainerTipsEarningEXP:
	.string "TRAINER TIPS\p"
	.string "All POKéMON that appear in battle,\n"
	.string "however briefly, earn EXP Points.$"

PewterCity_Text_CitySign:
	.string "PEWTER CITY\n"
	.string "A Stone Gray City$"
@ END ditto:import_frlg_events
