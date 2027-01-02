@ Project Ditto: the Pokecenter's friendship checker, Crystal's HappinessCheckScript (area 5). It reads the
@ lead Pokemon's friendship score (GetLeadMonFriendshipScore: bands 0-49, 50-99, ...) with Crystal's
@ thresholds: under 50, under 150, and up.
OlivinePokecenter1F_FishingGuruScript::
	lock
	faceplayer
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_lt VAR_RESULT, FRIENDSHIP_50_TO_99, OlivinePokecenter1F_Unhappy
	goto_if_lt VAR_RESULT, FRIENDSHIP_150_TO_199, OlivinePokecenter1F_KindaHappy
	msgbox OlivinePokecenter1F_Text_Happy3, MSGBOX_DEFAULT
	release
	end

OlivinePokecenter1F_KindaHappy::
	msgbox OlivinePokecenter1F_Text_Happy2, MSGBOX_DEFAULT
	release
	end

OlivinePokecenter1F_Unhappy::
	msgbox OlivinePokecenter1F_Text_Happy1, MSGBOX_DEFAULT
	release
	end

OlivinePokecenter1F_Text_Happy1:
	.string "You haven't tamed\n"
	.string "your POKéMON.\p"
	.string "If you aren't nice, it'll pout.$"

OlivinePokecenter1F_Text_Happy2:
	.string "POKéMON get more friendly if you\n"
	.string "spend time with them.$"

OlivinePokecenter1F_Text_Happy3:
	.string "Wow! You and your POKéMON are really\n"
	.string "close!$"

@ Project Ditto: NEW LINE for Sasha's review
OlivinePokecenter1F_FisherText:
	.string "The SAILOR in the OLIVINE CAFE next\n"
	.string "door is really generous.\p"
	.string "He gave my POKéMON a BLACK BELT.\p"
	.string "Its punches are something else now.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivinePokecenter1F, translated by tools/ditto/import_crystal_events.py.

OlivinePokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivinePokecenter1F_OnTransition_Respawn
	.byte 0

OlivinePokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_OLIVINE_CITY
	end

OlivinePokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_OLIVINE_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

OlivinePokecenter1F_FisherScript::
	msgbox OlivinePokecenter1F_FisherText, MSGBOX_NPC
	end

OlivinePokecenter1F_TeacherScript::
	msgbox OlivinePokecenter1F_TeacherText, MSGBOX_NPC
	end

OlivinePokecenter1F_TeacherText:
	.string "There's a person in CIANWOOD CITY\n"
	.string "across the sea.\p"
	.string "I heard him bragging about his rare\n"
	.string "POKéMON.$"
@ END ditto:import_crystal_events
