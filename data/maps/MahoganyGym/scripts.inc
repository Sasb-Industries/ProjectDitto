
@ Project Ditto placeholder: PRYCE hands over the GLACIERBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
MahoganyGym_EventScript_Pryce::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_7_GET, MahoganyGym_EventScript_Pryce_HaveBadge
	msgbox MahoganyGym_Text_Pryce_Placeholder, MSGBOX_DEFAULT
	message MahoganyGym_Text_Pryce_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_7_GET
	waitbuttonpress
	release
	end

MahoganyGym_EventScript_Pryce_HaveBadge::
	msgbox MahoganyGym_Text_Pryce_HaveBadge, MSGBOX_DEFAULT
	release
	end

MahoganyGym_Text_Pryce_Placeholder:
	.string "PRYCE: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the GLACIERBADGE.$"

MahoganyGym_Text_Pryce_ReceivedBadge:
	.string "{PLAYER} received the GLACIERBADGE\n"
	.string "from PRYCE.$"

MahoganyGym_Text_Pryce_HaveBadge:
	.string "PRYCE: You already have the\n"
	.string "GLACIERBADGE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyGym, translated by tools/ditto/import_crystal_events.py.

MahoganyGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSkierRoxanne)
MahoganyGym_TrainerSkierRoxanne::
	msgbox MahoganyGym_SkierRoxanneSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBoarderRonald)
MahoganyGym_TrainerBoarderRonald::
	msgbox MahoganyGym_BoarderRonaldSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSkierClarissa)
MahoganyGym_TrainerSkierClarissa::
	msgbox MahoganyGym_SkierClarissaSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBoarderBrad)
MahoganyGym_TrainerBoarderBrad::
	msgbox MahoganyGym_BoarderBradSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBoarderDouglas)
MahoganyGym_TrainerBoarderDouglas::
	msgbox MahoganyGym_BoarderDouglasSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal MahoganyGymGuideScript)
MahoganyGym_GuideScript::
	msgbox MahoganyGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal MahoganyGymStatue)
MahoganyGym_Statue::
	end

MahoganyGym_SkierRoxanneSeenText_Placeholder:
	.string "To get to PRYCE, our GYM LEADER, you\n"
	.string "need to think before you skate.$"

MahoganyGym_BoarderRonaldSeenText_Placeholder:
	.string "I'll freeze your POKéMON, so you can't\n"
	.string "do a thing!$"

MahoganyGym_SkierClarissaSeenText_Placeholder:
	.string "Check out my parallel turn!$"

MahoganyGym_BoarderBradSeenText_Placeholder:
	.string "This GYM has a slippery floor.$"

MahoganyGym_BoarderDouglasSeenText_Placeholder:
	.string "I know PRYCE's secret.$"

MahoganyGym_GuideText_Placeholder:
	.string "PRYCE is a veteran who has trained\n"
	.string "POKéMON for some 50 years.$"
@ END ditto:import_crystal_events
