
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

MahoganyGym_TrainerSkierRoxanne::
	trainerbattle_single TRAINER_JOHTO_SKIER_ROXANNE, MahoganyGym_SkierRoxanneSeenText, MahoganyGym_SkierRoxanneBeatenText
	msgbox MahoganyGym_SkierRoxanneAfterBattleText, MSGBOX_AUTOCLOSE
	end

MahoganyGym_TrainerBoarderRonald::
	trainerbattle_single TRAINER_JOHTO_BOARDER_RONALD, MahoganyGym_BoarderRonaldSeenText, MahoganyGym_BoarderRonaldBeatenText
	msgbox MahoganyGym_BoarderRonaldAfterBattleText, MSGBOX_AUTOCLOSE
	end

MahoganyGym_TrainerSkierClarissa::
	trainerbattle_single TRAINER_JOHTO_SKIER_CLARISSA, MahoganyGym_SkierClarissaSeenText, MahoganyGym_SkierClarissaBeatenText
	msgbox MahoganyGym_SkierClarissaAfterBattleText, MSGBOX_AUTOCLOSE
	end

MahoganyGym_TrainerBoarderBrad::
	trainerbattle_single TRAINER_JOHTO_BOARDER_BRAD, MahoganyGym_BoarderBradSeenText, MahoganyGym_BoarderBradBeatenText
	msgbox MahoganyGym_BoarderBradAfterBattleText, MSGBOX_AUTOCLOSE
	end

MahoganyGym_TrainerBoarderDouglas::
	trainerbattle_single TRAINER_JOHTO_BOARDER_DOUGLAS, MahoganyGym_BoarderDouglasSeenText, MahoganyGym_BoarderDouglasBeatenText
	msgbox MahoganyGym_BoarderDouglasAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal MahoganyGymGuideScript)
MahoganyGym_GuideScript::
	msgbox MahoganyGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal MahoganyGymStatue)
MahoganyGym_Statue::
	end

MahoganyGym_SkierRoxanneSeenText:
	.string "To get to PRYCE, our GYM LEADER, you\n"
	.string "need to think before you skate.$"

MahoganyGym_SkierRoxanneBeatenText:
	.string "I wouldn't lose to you in skiing!$"

MahoganyGym_SkierRoxanneAfterBattleText:
	.string "If you don't skate with precision, you\n"
	.string "won't get far in this GYM.$"

MahoganyGym_BoarderRonaldSeenText:
	.string "I'll freeze your POKéMON, so you can't\n"
	.string "do a thing!$"

MahoganyGym_BoarderRonaldBeatenText:
	.string "Darn. I couldn't do a thing.$"

MahoganyGym_BoarderRonaldAfterBattleText:
	.string "I think there's a move a POKéMON can\n"
	.string "use while it's frozen.$"

MahoganyGym_SkierClarissaSeenText:
	.string "Check out my parallel turn!$"

MahoganyGym_SkierClarissaBeatenText:
	.string "No! You made me wipe out!$"

MahoganyGym_SkierClarissaAfterBattleText:
	.string "I shouldn't have been bragging about my\n"
	.string "skiing…$"

MahoganyGym_BoarderBradSeenText:
	.string "This GYM has a slippery floor.\p"
	.string "It's fun, isn't it?\p"
	.string "But hey--we're not playing games here!$"

MahoganyGym_BoarderBradBeatenText:
	.string "Do you see how serious we are?$"

MahoganyGym_BoarderBradAfterBattleText:
	.string "This GYM is great. I love boarding with\n"
	.string "my POKéMON!$"

MahoganyGym_BoarderDouglasSeenText:
	.string "I know PRYCE's secret.$"

MahoganyGym_BoarderDouglasBeatenText:
	.string "OK. I'll tell you PRYCE's secret.$"

MahoganyGym_BoarderDouglasAfterBattleText:
	.string "The secret behind PRYCE's power…\p"
	.string "He meditates under a waterfall daily to\n"
	.string "strengthen his mind and body.$"

MahoganyGym_GuideText_Placeholder:
	.string "PRYCE is a veteran who has trained\n"
	.string "POKéMON for some 50 years.$"
@ END ditto:import_crystal_events
