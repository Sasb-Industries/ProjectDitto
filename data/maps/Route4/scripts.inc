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

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed Route4_EventScript_MegaPunchTutor)
Route4_EventScript_MegaPunchTutor::
	msgbox Route4_Text_MegaPunchTeach_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed Route4_EventScript_MegaKickTutor)
Route4_EventScript_MegaKickTutor::
	msgbox Route4_Text_MegaKickTeach_Placeholder, MSGBOX_NPC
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

Route4_Text_MegaPunchTeach_Placeholder:
	.string "A punch of roaring ferocity!$"

Route4_Text_MegaKickTeach_Placeholder:
	.string "A kick of brutal ferocity!$"

Route4_Text_MtMoonEntrance:
	.string "MT. MOON\n"
	.string "Tunnel Entrance$"

Route4_Text_RouteSign:
	.string "ROUTE 4\n"
	.string "MT. MOON - CERULEAN CITY$"
@ END ditto:import_frlg_events
