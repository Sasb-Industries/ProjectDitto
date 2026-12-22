@ Project Ditto: the Cianwood Lugia house's lass gives the SILVER WING (new, johto_scripting.md area 5).
@ Crystal's lass only tells the player that the sea creature can be seen with a SILVER WING. Here, once the
@ player has JASMINE's MINERALBADGE, she hands one over (her old line stays for everyone else). Area 9's
@ Whirl Islands read FLAG_JOHTO_STORY_GOT_SILVER_WING / the SILVER WING item.
CianwoodLugiaSpeechHouse_LassScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_SILVER_WING, CianwoodLugiaSpeechHouse_LassTalk
	goto_if_unset FLAG_BADGE_JOHTO_6_GET, CianwoodLugiaSpeechHouse_LassTalk
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox CianwoodLugiaSpeechHouse_Text_LassGiveWing, MSGBOX_DEFAULT
	checkitemspace ITEM_SILVER_WING
	goto_if_eq VAR_RESULT, FALSE, CianwoodLugiaSpeechHouse_LassNoRoom
	giveitem ITEM_SILVER_WING
	setflag FLAG_JOHTO_STORY_GOT_SILVER_WING
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox CianwoodLugiaSpeechHouse_Text_LassWingAdvice, MSGBOX_DEFAULT
	release
	end

CianwoodLugiaSpeechHouse_LassNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

CianwoodLugiaSpeechHouse_LassTalk::
	msgbox CianwoodLugiaSpeechHouse_Text_Lass, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
CianwoodLugiaSpeechHouse_Text_LassGiveWing:
	.string "You beat the GYM LEADER in OLIVINE?\p"
	.string "Then you should have this. I found it\n"
	.string "on the shore long ago.\p"
	.string "It has the same scent as the sea\n"
	.string "creature.$"

@ Project Ditto: NEW LINE for Sasha's review
CianwoodLugiaSpeechHouse_Text_LassWingAdvice:
	.string "Take it to the four islands. But watch\n"
	.string "out for the whirlpools!$"

CianwoodLugiaSpeechHouse_Text_Lass:
	.string "I heard that you can only see it if you\n"
	.string "have a SILVER WING.\p"
	.string "It must have the same scent as the\n"
	.string "creature.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodLugiaSpeechHouse, translated by tools/ditto/import_crystal_events.py.

CianwoodLugiaSpeechHouse_MapScripts::
	.byte 0

CianwoodLugiaSpeechHouse_TeacherScript::
	msgbox CianwoodLugiaSpeechHouse_TeacherText, MSGBOX_NPC
	end

CianwoodLugiaSpeechHouse_TwinScript::
	msgbox CianwoodLugiaSpeechHouse_TwinText, MSGBOX_NPC
	end

CianwoodLugiaSpeechHouse_Bookshelf::
	goto DittoJohto_EventScript_PictureBookshelf

CianwoodLugiaSpeechHouse_TeacherText:
	.string "You came from OLIVINE?\p"
	.string "Do you remember the four islands along\n"
	.string "the way?\p"
	.string "I heard that a mythical sea creature is\n"
	.string "hiding in them.$"

CianwoodLugiaSpeechHouse_TwinText:
	.string "I've heard that the whirlpools around\n"
	.string "the islands are caused by the sea\l"
	.string "creature.\p"
	.string "You might need a special move to get\n"
	.string "past them.$"
@ END ditto:import_crystal_events
