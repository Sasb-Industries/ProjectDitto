@ Project Ditto: Olivine Gym, hand-scripted from Crystal (johto_scripting.md, area 5).
@ Jasmine is in the Lighthouse until AMPHY is cured (FLAG_JOHTO_STORY_AMPHY_CURED), so she is hidden
@ here until then (the map script sets her hide flag on every load). Her real battle gives the
@ MINERALBADGE and TM23 Iron Tail.

OlivineGym_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivineGym_OnTransition
	.byte 0

OlivineGym_OnTransition:
	goto_if_set FLAG_JOHTO_STORY_AMPHY_CURED, OlivineGym_JasmineHere
	setflag FLAG_JOHTO_HIDE_OLIVINE_GYM_JASMINE
	end

OlivineGym_JasmineHere::
	clearflag FLAG_JOHTO_HIDE_OLIVINE_GYM_JASMINE
	end

OlivineGym_EventScript_Jasmine::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_6_GET, OlivineGym_AfterBattle
	msgbox OlivineGym_Text_JasmineIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_JASMINE1, OlivineGym_Text_JasmineDefeat
	message OlivineGym_Text_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_6_GET
OlivineGym_AfterBattle::
	goto_if_set FLAG_JOHTO_STORY_GOT_TM23_IRON_TAIL, OlivineGym_GotIronTail
	msgbox OlivineGym_Text_BadgeSpeech, MSGBOX_DEFAULT
	checkitemspace ITEM_TM23
	goto_if_eq VAR_RESULT, FALSE, OlivineGym_NoRoomForIronTail
	giveitem ITEM_TM23
	setflag FLAG_JOHTO_STORY_GOT_TM23_IRON_TAIL
	msgbox OlivineGym_Text_IronTailSpeech, MSGBOX_DEFAULT
	release
	end

OlivineGym_GotIronTail::
	msgbox OlivineGym_Text_GoodLuck, MSGBOX_DEFAULT
	release
	end

OlivineGym_NoRoomForIronTail::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

OlivineGym_GuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_6_GET, OlivineGym_GuideWon
	goto_if_unset FLAG_JOHTO_STORY_AMPHY_CURED, OlivineGym_GuidePre
	msgbox OlivineGym_Text_GuideText, MSGBOX_DEFAULT
	release
	end

OlivineGym_GuideWon::
	msgbox OlivineGym_Text_GuideWinText, MSGBOX_DEFAULT
	release
	end

OlivineGym_GuidePre::
	msgbox OlivineGym_Text_GuidePreText, MSGBOX_DEFAULT
	release
	end

OlivineGym_Statue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_6_GET, OlivineGym_StatueWon
	msgbox OlivineGym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

OlivineGym_StatueWon::
	msgbox OlivineGym_Text_StatueWon, MSGBOX_DEFAULT
	releaseall
	end

OlivineGym_Text_ReceivedBadge:
	.string "{PLAYER} received the MINERALBADGE.$"

OlivineGym_Text_Statue:
	.string "OLIVINE CITY POKéMON GYM$"

OlivineGym_Text_StatueWon:
	.string "OLIVINE CITY POKéMON GYM\p"
	.string "LEADER: JASMINE\p"
	.string "WINNING TRAINERS:\n"
	.string "{PLAYER}$"

@ Project Ditto: NEW LINE for Sasha's review
OlivineGym_Text_JasmineIntro:
	.string "…Thank you for your help at the\n"
	.string "LIGHTHOUSE…\p"
	.string "But this is different. Please allow me\n"
	.string "to introduce myself.\p"
	.string "I am JASMINE, a GYM LEADER. I use the\n"
	.string "steel-type.\p"
	.string "…Steel does not bend easily.\n"
	.string "Neither do I, when I battle.\p"
	.string "…Um… May I begin?$"

OlivineGym_Text_JasmineDefeat:
	.string "…You are a better trainer than me, in\n"
	.string "both skill and kindness.\p"
	.string "In accordance with LEAGUE rules, I\n"
	.string "confer upon you this BADGE.$"

@ Project Ditto: NEW LINE for Sasha's review
OlivineGym_Text_BadgeSpeech:
	.string "…Um…\p"
	.string "Please take this too…$"

OlivineGym_Text_IronTailSpeech:
	.string "…You could use that TM to teach IRON\n"
	.string "TAIL.$"

OlivineGym_Text_GoodLuck:
	.string "Um… I don't know how to say this, but\n"
	.string "good luck…$"

@ Project Ditto: NEW LINE for Sasha's review
OlivineGym_Text_GuideText:
	.string "JASMINE uses the steel-type.\p"
	.string "Every POKéMON on her team hates fire.\n"
	.string "Turn up the heat!$"

@ Project Ditto: NEW LINE for Sasha's review
OlivineGym_Text_GuideWinText:
	.string "That was awesome.\p"
	.string "You broke right through that wall of\n"
	.string "steel!$"

OlivineGym_Text_GuidePreText:
	.string "JASMINE, the GYM LEADER, is at the\n"
	.string "LIGHTHOUSE.\p"
	.string "She's been tending to a sick POKéMON.\p"
	.string "A strong trainer has to be\n"
	.string "compassionate.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineGym, translated by tools/ditto/import_crystal_events.py.
@ END ditto:import_crystal_events
