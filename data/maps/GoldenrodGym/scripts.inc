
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

GoldenrodGym_TrainerLassCarrie::
	trainerbattle_single TRAINER_JOHTO_LASS_CARRIE, GoldenrodGym_LassCarrieSeenText, GoldenrodGym_LassCarrieBeatenText
	msgbox GoldenrodGym_LassCarrieAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodGym_TrainerLassBridget::
	trainerbattle_single TRAINER_JOHTO_LASS_BRIDGET, GoldenrodGym_LassBridgetSeenText, GoldenrodGym_LassBridgetBeatenText
	msgbox GoldenrodGym_LassBridgetAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodGym_TrainerBeautyVictoria::
	trainerbattle_single TRAINER_JOHTO_BEAUTY_VICTORIA, GoldenrodGym_BeautyVictoriaSeenText, GoldenrodGym_BeautyVictoriaBeatenText
	msgbox GoldenrodGym_BeautyVictoriaAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodGym_TrainerBeautySamantha::
	trainerbattle_single TRAINER_JOHTO_BEAUTY_SAMANTHA, GoldenrodGym_BeautySamanthaSeenText, GoldenrodGym_BeautySamanthaBeatenText
	msgbox GoldenrodGym_BeautySamanthaAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal GoldenrodGymGuideScript)
GoldenrodGym_GuideScript::
	msgbox GoldenrodGym_GuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal GoldenrodGymStatue)
GoldenrodGym_Statue::
	end

GoldenrodGym_LassCarrieSeenText:
	.string "Don't let my POKéMON's cute looks fool\n"
	.string "you. They can whip you!$"

GoldenrodGym_LassCarrieBeatenText:
	.string "Darn… I thought you were weak…$"

GoldenrodGym_LassCarrieAfterBattleText:
	.string "Do my POKéMON think I'm cute?$"

GoldenrodGym_LassBridgetSeenText:
	.string "I like cute POKé MON better than strong\n"
	.string "POKéMON.\p"
	.string "But I have strong and cute POKéMON!$"

GoldenrodGym_LassBridgetBeatenText:
	.string "Oh, no, no, no!$"

GoldenrodGym_LassBridgetAfterBattleText:
	.string "I'm trying to beat WHITNEY, but… It's\n"
	.string "depressing.\p"
	.string "I'm okay! If I lose, I'll just try harder\n"
	.string "next time!$"

GoldenrodGym_BeautyVictoriaSeenText:
	.string "Oh, you are a cute little trainer!\p"
	.string "I like you, but I won't hold back!$"

GoldenrodGym_BeautyVictoriaBeatenText:
	.string "Let's see… Oops, it's over?$"

GoldenrodGym_BeautyVictoriaAfterBattleText:
	.string "Wow, you must be good to beat me! Keep\n"
	.string "it up!$"

GoldenrodGym_BeautySamanthaSeenText:
	.string "Give it your best shot, or I'll take you\n"
	.string "down!$"

GoldenrodGym_BeautySamanthaBeatenText:
	.string "No! Oh, MEOWTH, I'm so sorry!$"

GoldenrodGym_BeautySamanthaAfterBattleText:
	.string "I taught MEOWTH moves for taking on\n"
	.string "any type…$"

GoldenrodGym_GuideText_Placeholder:
	.string "Yo! CHAMP in making!$"
@ END ditto:import_crystal_events
