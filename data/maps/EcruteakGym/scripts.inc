
@ Project Ditto placeholder: MORTY hands over the FOGBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
EcruteakGym_EventScript_Morty::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_4_GET, EcruteakGym_EventScript_Morty_HaveBadge
	msgbox EcruteakGym_Text_Morty_Placeholder, MSGBOX_DEFAULT
	message EcruteakGym_Text_Morty_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_4_GET
	waitbuttonpress
	release
	end

EcruteakGym_EventScript_Morty_HaveBadge::
	msgbox EcruteakGym_Text_Morty_HaveBadge, MSGBOX_DEFAULT
	release
	end

EcruteakGym_Text_Morty_Placeholder:
	.string "MORTY: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the FOGBADGE.$"

EcruteakGym_Text_Morty_ReceivedBadge:
	.string "{PLAYER} received the FOGBADGE\n"
	.string "from MORTY.$"

EcruteakGym_Text_Morty_HaveBadge:
	.string "MORTY: You already have the\n"
	.string "FOGBADGE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakGym, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): EcruteakGymForcedToLeaveScene, SCENE_ECRUTEAKGYM_FORCED_TO_LEAVE
@ Crystal scene script not ported (story state): EcruteakGymNoopScene, SCENE_ECRUTEAKGYM_NOOP

EcruteakGym_MapScripts::
	.byte 0

EcruteakGym_TrainerSageJeffrey::
	trainerbattle_single TRAINER_JOHTO_SAGE_JEFFREY, EcruteakGym_SageJeffreySeenText, EcruteakGym_SageJeffreyBeatenText
	msgbox EcruteakGym_SageJeffreyAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakGym_TrainerSagePing::
	trainerbattle_single TRAINER_JOHTO_SAGE_PING, EcruteakGym_SagePingSeenText, EcruteakGym_SagePingBeatenText
	msgbox EcruteakGym_SagePingAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakGym_TrainerMediumMartha::
	trainerbattle_single TRAINER_JOHTO_MEDIUM_MARTHA, EcruteakGym_MediumMarthaSeenText, EcruteakGym_MediumMarthaBeatenText
	msgbox EcruteakGym_MediumMarthaAfterBattleText, MSGBOX_AUTOCLOSE
	end

EcruteakGym_TrainerMediumGrace::
	trainerbattle_single TRAINER_JOHTO_MEDIUM_GRACE, EcruteakGym_MediumGraceSeenText, EcruteakGym_MediumGraceBeatenText
	msgbox EcruteakGym_MediumGraceAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal EcruteakGymGuideScript)
EcruteakGym_GuideScript::
	msgbox EcruteakGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
EcruteakGym_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal EcruteakGymStatue)
EcruteakGym_Statue::
	end

EcruteakGym_SageJeffreySeenText:
	.string "I spent the spring with my POKéMON.\p"
	.string "Then summer, fall and winter…\p"
	.string "Then spring came again. We have lived\n"
	.string "together for a long time.$"

EcruteakGym_SageJeffreyBeatenText:
	.string "Wins and losses, I experienced both.$"

EcruteakGym_SageJeffreyAfterBattleText:
	.string "Where did POKéMON come from?$"

EcruteakGym_SagePingSeenText:
	.string "Can you inflict any damage on our\n"
	.string "POKéMON?$"

EcruteakGym_SagePingBeatenText:
	.string "Ah! Well done!$"

EcruteakGym_SagePingAfterBattleText:
	.string "We use only ghosttype POKéMON.\p"
	.string "No normal-type attack can harm them!$"

EcruteakGym_MediumMarthaSeenText:
	.string "I shall win!$"

EcruteakGym_MediumMarthaBeatenText:
	.string "I, I, I lost!$"

EcruteakGym_MediumMarthaAfterBattleText:
	.string "The one who wants to win most--will!$"

EcruteakGym_MediumGraceSeenText:
	.string "Stumped by our invisible floor?\p"
	.string "Defeat me if you want a hint!$"

EcruteakGym_MediumGraceBeatenText:
	.string "Wha-what?$"

EcruteakGym_MediumGraceAfterBattleText:
	.string "Fine. I shall tell you the secret of the\n"
	.string "invisible floor.\p"
	.string "The path is right before our eyes!$"

EcruteakGym_GuideText_Placeholder:
	.string "The trainers here have secret motives.$"
@ END ditto:import_crystal_events
