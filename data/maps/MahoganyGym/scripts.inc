@ Pryce, the real gym battle (Crystal's MahoganyGymPryceScript). Beating him gives the GLACIERBADGE and,
@ once, TM54 ICY WIND (Crystal's TM16 Icy Wind; this game's Icy Wind is TM54). The gym's trainers count as
@ beaten from then on, as in Crystal.
@ Local ids: 1-5 the trainers, 6 the guide, 7 PRYCE.
MahoganyGym_EventScript_Pryce::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_7_GET, MahoganyGym_EventScript_Pryce_FightDone
	msgbox MahoganyGym_Text_PryceIntro, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, 7
	trainerbattle_no_intro TRAINER_JOHTO_PRYCE1, MahoganyGym_Text_PryceImpressed
	message MahoganyGym_Text_ReceivedGlacierBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_7_GET
	waitbuttonpress
	goto MahoganyGym_EventScript_Pryce_FightDone
	end

MahoganyGym_EventScript_Pryce_FightDone::
	goto_if_set FLAG_JOHTO_A6_GOT_ICY_WIND, MahoganyGym_EventScript_Pryce_Defeated
	call MahoganyGym_EventScript_MarkTrainersBeaten
	msgbox MahoganyGym_Text_PryceGlacierBadgeSpeech, MSGBOX_DEFAULT
	giveitem ITEM_TM54
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_JOHTO_A6_GOT_ICY_WIND
	msgbox MahoganyGym_Text_PryceIcyWindSpeech, MSGBOX_DEFAULT
	release
	end

MahoganyGym_EventScript_Pryce_Defeated::
	msgbox MahoganyGym_Text_PryceCherishYourPokemon, MSGBOX_DEFAULT
	release
	end

MahoganyGym_EventScript_MarkTrainersBeaten::
	setflag TRAINER_FLAGS_2_START + (TRAINER_JOHTO_SKIER_ROXANNE - MAX_EMERALD_TRAINERS_COUNT)
	setflag TRAINER_FLAGS_2_START + (TRAINER_JOHTO_SKIER_CLARISSA - MAX_EMERALD_TRAINERS_COUNT)
	setflag TRAINER_FLAGS_2_START + (TRAINER_JOHTO_BOARDER_RONALD - MAX_EMERALD_TRAINERS_COUNT)
	setflag TRAINER_FLAGS_2_START + (TRAINER_JOHTO_BOARDER_BRAD - MAX_EMERALD_TRAINERS_COUNT)
	setflag TRAINER_FLAGS_2_START + (TRAINER_JOHTO_BOARDER_DOUGLAS - MAX_EMERALD_TRAINERS_COUNT)
	return

MahoganyGym_Text_PryceIntro:
	.string "POKéMON have many experiences in their\n"
	.string "lives, just like we do.\p"
	.string "I, too, have seen and suffered much in\n"
	.string "my life.\p"
	.string "Since I am your elder, let me show you\n"
	.string "what I mean.\p"
	.string "I have been with POKéMON since before\n"
	.string "you were born.\p"
	.string "I do not lose easily.\p"
	.string "I, PRYCE--the winter trainer-- shall\n"
	.string "demonstrate my power!$"

MahoganyGym_Text_PryceImpressed:
	.string "Ah, I am impressed by your prowess.\p"
	.string "With your strong will, I know you will\n"
	.string "overcome all life's obstacles.\p"
	.string "You are worthy of this BADGE!$"

MahoganyGym_Text_ReceivedGlacierBadge:
	.string "{PLAYER} received GLACIERBADGE.$"

MahoganyGym_Text_PryceGlacierBadgeSpeech:
	.string "That BADGE will raise the SPECIAL stats\n"
	.string "of POKéMON.\p"
	.string "It also lets your POKéMON use\n"
	.string "WHIRL-POOL to get across real\l"
	.string "whirlpools.\p"
	.string "And this… This is a gift from me!$"

MahoganyGym_Text_PryceIcyWindSpeech:
	.string "That TM contains ICY WIND.\p"
	.string "It inflicts damage and lowers speed.\p"
	.string "It demonstrates the harshness of\n"
	.string "winter.$"

MahoganyGym_Text_PryceCherishYourPokemon:
	.string "When the ice and snow melt, spring\n"
	.string "arrives.\p"
	.string "You and your POKéMON will be together\n"
	.string "for many years to come.\p"
	.string "Cherish your time together!$"

MahoganyGym_Text_MahoganyGymGuide:
	.string "PRYCE is a veteran who has trained\n"
	.string "POKéMON for some 50 years.\p"
	.string "He's said to be good at freezing\n"
	.string "opponents with ice-type moves.\p"
	.string "That means you should melt him with\n"
	.string "your burning ambition!$"

MahoganyGym_Text_MahoganyGymGuideWin:
	.string "PRYCE is something, but you're\n"
	.string "something else!\p"
	.string "That was a hot battle that bridged the\n"
	.string "generation gap!$"


@ Project Ditto: NEW LINE for Sasha's review (Crystal's statue shows the player's trainer card name, as
@ in Kanto's gyms; this follows the Kanto wording)
MahoganyGym_Text_Statue:
	.string "MAHOGANY POKéMON GYM\n"
	.string "LEADER: PRYCE\p"
	.string "WINNING TRAINERS:\n"
	.string "???$"

MahoganyGym_Text_StatueBeaten:
	.string "MAHOGANY POKéMON GYM\n"
	.string "LEADER: PRYCE\p"
	.string "WINNING TRAINERS:\n"
	.string "???, {PLAYER}$"

MahoganyGym_GuideScript::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_7_GET, MahoganyGym_GuideWin
	msgbox MahoganyGym_Text_MahoganyGymGuide, MSGBOX_DEFAULT
	release
	end

MahoganyGym_GuideWin::
	msgbox MahoganyGym_Text_MahoganyGymGuideWin, MSGBOX_DEFAULT
	release
	end

MahoganyGym_Statue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_7_GET, MahoganyGym_StatueBeaten
	msgbox MahoganyGym_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

MahoganyGym_StatueBeaten::
	msgbox MahoganyGym_Text_StatueBeaten, MSGBOX_DEFAULT
	releaseall
	end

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
@ END ditto:import_crystal_events
