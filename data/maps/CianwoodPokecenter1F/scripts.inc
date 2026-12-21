@ Project Ditto: the Cianwood gym guide, hand-scripted from Crystal (johto_scripting.md, area 5).
CianwoodPokecenter1F_CianwoodGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_5_GET, CianwoodPokecenter1F_GymGuideWon
	msgbox CianwoodPokecenter1F_Text_GymGuide, MSGBOX_DEFAULT
	release
	end

CianwoodPokecenter1F_GymGuideWon::
	msgbox CianwoodPokecenter1F_Text_GymGuideWin, MSGBOX_DEFAULT
	release
	end

CianwoodPokecenter1F_Text_GymGuide:
	.string "The POKéMON GYM trainers here are\n"
	.string "macho bullies.\p"
	.string "If I stick around, they might come\n"
	.string "after me.\p"
	.string "Here's some advice: the GYM LEADER uses\n"
	.string "the fighting-type.\p"
	.string "So you should confound him with psychic\n"
	.string "POKéMON.\p"
	.string "Wipe out his POKé MON before they can\n"
	.string "use their physical strength.\p"
	.string "And those boulders in the middle of the\n"
	.string "GYM?\p"
	.string "If you don't move them correctly, you\n"
	.string "won't reach the GYM LEADER.\p"
	.string "If you get stuck, go outside.$"

CianwoodPokecenter1F_Text_GymGuideWin:
	.string "{PLAYER}! You won! I could tell by\n"
	.string "looking at you!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodPokecenter1F, translated by tools/ditto/import_crystal_events.py.

CianwoodPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodPokecenter1F_OnTransition_Respawn
	.byte 0

CianwoodPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_CIANWOOD_CITY
	end

CianwoodPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_CIANWOOD_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

CianwoodPokecenter1F_LassScript::
	msgbox CianwoodPokecenter1F_LassText, MSGBOX_NPC
	end

CianwoodPokecenter1F_SuperNerdScript::
	msgbox CianwoodPokecenter1F_SuperNerdText, MSGBOX_NPC
	end

CianwoodPokecenter1F_LassText:
	.string "Did you meet the POKéMANIAC?\p"
	.string "He's always bragging about his rare\n"
	.string "POKéMON.$"

CianwoodPokecenter1F_SuperNerdText:
	.string "I love showing off the POKéMON that\n"
	.string "I've raised. Don't you?\p"
	.string "I'm going to get into a bunch of\n"
	.string "battles, and show off my POKéMON!$"
@ END ditto:import_crystal_events
