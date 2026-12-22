@ Project Ditto: the Pokecenter's friendship checker, Crystal's HappinessCheckScript (area 8). It reads the
@ lead Pokemon's friendship score (GetLeadMonFriendshipScore: bands 0-49, 50-99, ...) with Crystal's
@ thresholds: under 50, under 150, and up.
BlackthornPokecenter1F_CooltrainerMScript::
	lock
	faceplayer
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_lt VAR_RESULT, FRIENDSHIP_50_TO_99, BlackthornPokecenter1F_Unhappy
	goto_if_lt VAR_RESULT, FRIENDSHIP_150_TO_199, BlackthornPokecenter1F_KindaHappy
	msgbox BlackthornPokecenter1F_Text_Happy3, MSGBOX_DEFAULT
	release
	end

BlackthornPokecenter1F_KindaHappy::
	msgbox BlackthornPokecenter1F_Text_Happy2, MSGBOX_DEFAULT
	release
	end

BlackthornPokecenter1F_Unhappy::
	msgbox BlackthornPokecenter1F_Text_Happy1, MSGBOX_DEFAULT
	release
	end

BlackthornPokecenter1F_Text_Happy1:
	.string "You haven't tamed\n"
	.string "your POKéMON.\p"
	.string "If you aren't nice, it'll pout.$"

BlackthornPokecenter1F_Text_Happy2:
	.string "POKéMON get more friendly if you\n"
	.string "spend time with them.$"

BlackthornPokecenter1F_Text_Happy3:
	.string "Wow! You and your POKéMON are really\n"
	.string "close!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornPokecenter1F, translated by tools/ditto/import_crystal_events.py.

BlackthornPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BlackthornPokecenter1F_OnTransition_Respawn
	.byte 0

BlackthornPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_BLACKTHORN_CITY
	end

BlackthornPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_BLACKTHORN_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

BlackthornPokecenter1F_GentlemanScript::
	msgbox BlackthornPokecenter1F_GentlemanText, MSGBOX_NPC
	end

BlackthornPokecenter1F_TwinScript::
	msgbox BlackthornPokecenter1F_TwinText, MSGBOX_NPC
	end

BlackthornPokecenter1F_GentlemanText:
	.string "Deep inside faroff INDIGO PLATEAU is\n"
	.string "the POKéMON LEAGUE.\p"
	.string "I hear the best trainers gather there\n"
	.string "from around the country.$"

BlackthornPokecenter1F_TwinText:
	.string "There was this move I just had to teach\n"
	.string "my POKé MON.\p"
	.string "So I got the MOVE DELETER to make it\n"
	.string "forget an HM move.$"
@ END ditto:import_crystal_events
