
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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageJeffrey)
EcruteakGym_TrainerSageJeffrey::
	msgbox EcruteakGym_SageJeffreySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSagePing)
EcruteakGym_TrainerSagePing::
	msgbox EcruteakGym_SagePingSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerMediumMartha)
EcruteakGym_TrainerMediumMartha::
	msgbox EcruteakGym_MediumMarthaSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerMediumGrace)
EcruteakGym_TrainerMediumGrace::
	msgbox EcruteakGym_MediumGraceSeenText_Placeholder, MSGBOX_NPC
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

EcruteakGym_SageJeffreySeenText_Placeholder:
	.string "I spent the spring with my POKéMON.$"

EcruteakGym_SagePingSeenText_Placeholder:
	.string "Can you inflict any damage on our\n"
	.string "POKéMON?$"

EcruteakGym_MediumMarthaSeenText_Placeholder:
	.string "I shall win!$"

EcruteakGym_MediumGraceSeenText_Placeholder:
	.string "Stumped by our in-visible floor?$"

EcruteakGym_GuideText_Placeholder:
	.string "The trainers here have secret mo-tives.$"
@ END ditto:import_crystal_events
