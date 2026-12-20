
@ Project Ditto placeholder: WHITNEY hands over the PLAINBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
GoldenrodGym_EventScript_Whitney::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_3_GET, GoldenrodGym_EventScript_Whitney_HaveBadge
	msgbox GoldenrodGym_Text_Whitney_Placeholder, MSGBOX_DEFAULT
	message GoldenrodGym_Text_Whitney_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_3_GET
	waitbuttonpress
	release
	end

GoldenrodGym_EventScript_Whitney_HaveBadge::
	msgbox GoldenrodGym_Text_Whitney_HaveBadge, MSGBOX_DEFAULT
	release
	end

GoldenrodGym_Text_Whitney_Placeholder:
	.string "WHITNEY: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the PLAINBADGE.$"

GoldenrodGym_Text_Whitney_ReceivedBadge:
	.string "{PLAYER} received the PLAINBADGE\n"
	.string "from WHITNEY.$"

GoldenrodGym_Text_Whitney_HaveBadge:
	.string "WHITNEY: You already have the\n"
	.string "PLAINBADGE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodGym, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): GoldenrodGymNoop1Scene, SCENE_GOLDENRODGYM_NOOP
@ Crystal scene script not ported (story state): GoldenrodGymNoop2Scene, SCENE_GOLDENRODGYM_WHITNEY_STOPS_CRYING
@ Crystal trigger not placed: (8, 5) SCENE_GOLDENRODGYM_WHITNEY_STOPS_CRYING -> WhitneyCriesScript

GoldenrodGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerLassCarrie)
GoldenrodGym_TrainerLassCarrie::
	msgbox GoldenrodGym_LassCarrieSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerLassBridget)
GoldenrodGym_TrainerLassBridget::
	msgbox GoldenrodGym_LassBridgetSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBeautyVictoria)
GoldenrodGym_TrainerBeautyVictoria::
	msgbox GoldenrodGym_BeautyVictoriaSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBeautySamantha)
GoldenrodGym_TrainerBeautySamantha::
	msgbox GoldenrodGym_BeautySamanthaSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal GoldenrodGymGuideScript)
GoldenrodGym_GuideScript::
	msgbox GoldenrodGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal GoldenrodGymStatue)
GoldenrodGym_Statue::
	end

GoldenrodGym_LassCarrieSeenText_Placeholder:
	.string "Don't let my POKéMON's cute looks fool\n"
	.string "you. They can whip you!$"

GoldenrodGym_LassBridgetSeenText_Placeholder:
	.string "I like cute POKé MON better than strong\n"
	.string "POKéMON.$"

GoldenrodGym_BeautyVictoriaSeenText_Placeholder:
	.string "Oh, you are a cute little trainer!$"

GoldenrodGym_BeautySamanthaSeenText_Placeholder:
	.string "Give it your best shot, or I'll take you\n"
	.string "down!$"

GoldenrodGym_GuideText_Placeholder:
	.string "Yo! CHAMP in making!$"
@ END ditto:import_crystal_events
