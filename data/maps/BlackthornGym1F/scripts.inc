
@ Project Ditto placeholder: CLAIR hands over the RISINGBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
@ NOT at Clair's Crystal spot (5,3): that room is reached only after Strength boulders
@ dropped from 2F fill the floor (Crystal's BlackthornGym1FBouldersCallback), which is
@ not ported. (6,6) is the nearest reachable tile, via the 2F ladder at (7,9).
BlackthornGym1F_EventScript_Clair::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_8_GET, BlackthornGym1F_EventScript_Clair_HaveBadge
	msgbox BlackthornGym1F_Text_Clair_Placeholder, MSGBOX_DEFAULT
	message BlackthornGym1F_Text_Clair_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_8_GET
	waitbuttonpress
	release
	end

BlackthornGym1F_EventScript_Clair_HaveBadge::
	msgbox BlackthornGym1F_Text_Clair_HaveBadge, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_Text_Clair_Placeholder:
	.string "CLAIR: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the RISINGBADGE.$"

BlackthornGym1F_Text_Clair_ReceivedBadge:
	.string "{PLAYER} received the RISINGBADGE\n"
	.string "from CLAIR.$"

BlackthornGym1F_Text_Clair_HaveBadge:
	.string "CLAIR: You already have the\n"
	.string "RISINGBADGE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornGym1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, BlackthornGym1FBouldersCallback

BlackthornGym1F_MapScripts::
	.byte 0

BlackthornGym1F_TrainerCooltrainermMike::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_MIKE, BlackthornGym1F_CooltrainermMikeSeenText, BlackthornGym1F_CooltrainermMikeBeatenText
	msgbox BlackthornGym1F_CooltrainermMikeAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornGym1F_TrainerCooltrainermPaul::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_PAUL, BlackthornGym1F_CooltrainermPaulSeenText, BlackthornGym1F_CooltrainermPaulBeatenText
	msgbox BlackthornGym1F_CooltrainermPaulAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornGym1F_TrainerCooltrainerfLola::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_LOLA, BlackthornGym1F_CooltrainerfLolaSeenText, BlackthornGym1F_CooltrainerfLolaBeatenText
	msgbox BlackthornGym1F_CooltrainerfLolaAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BlackthornGymGuideScript)
BlackthornGym1F_BlackthornGymGuideScript::
	msgbox BlackthornGym1F_BlackthornGymGuideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal BlackthornGymStatue)
BlackthornGym1F_BlackthornGymStatue::
	end

BlackthornGym1F_CooltrainermMikeSeenText:
	.string "My chance of losing? Not even one\n"
	.string "percent!$"

BlackthornGym1F_CooltrainermMikeBeatenText:
	.string "That's odd.$"

BlackthornGym1F_CooltrainermMikeAfterBattleText:
	.string "I know my shortcomings now.\p"
	.string "Thanks for showing me!$"

BlackthornGym1F_CooltrainermPaulSeenText:
	.string "Your first battle against dragons?\p"
	.string "I'll show you how tough they are!$"

BlackthornGym1F_CooltrainermPaulBeatenText:
	.string "My dragon POKéMON lost?$"

BlackthornGym1F_CooltrainermPaulAfterBattleText:
	.string "LANCE told you that he'd like to see you\n"
	.string "again? Not a chance!$"

BlackthornGym1F_CooltrainerfLolaSeenText:
	.string "Dragons are sacred POKéMON.\p"
	.string "They are full of life energy.\p"
	.string "If you're not serious, you won't be able\n"
	.string "to beat them.$"

BlackthornGym1F_CooltrainerfLolaBeatenText:
	.string "Way to go!$"

BlackthornGym1F_CooltrainerfLolaAfterBattleText:
	.string "Dragons are weak against dragontype\n"
	.string "moves.$"

BlackthornGym1F_BlackthornGymGuideText_Placeholder:
	.string "Yo! CHAMP in making!$"
@ END ditto:import_crystal_events
