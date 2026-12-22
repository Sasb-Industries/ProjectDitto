@ Project Ditto: hand-scripted from FireRed. The CHANSEY dance heals the party, once a visit.
SevenIsland_SevaultCanyon_House_EventScript_ChanseyDanceMan::
	lock
	goto_if_set FLAG_TEMP_2, SevenIsland_SevaultCanyon_House_EventScript_AlreadyDanced
	playbgm MUS_SCHOOL, FALSE
	applymovement VAR_LAST_TALKED, SevenIsland_SevaultCanyon_House_Movement_ChanseyDance
	waitmovement 0
	fadedefaultbgm
	delay 30
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SevenIsland_SevaultCanyon_House_Text_ChanseyDanceJoinIn
	msgbox SevenIsland_SevaultCanyon_House_Text_WouldYouLikeToDance, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SevenIsland_SevaultCanyon_House_EventScript_DeclineDance
	msgbox SevenIsland_SevaultCanyon_House_Text_DancedChanseyDance
	closemessage
	delay 30
	playbgm MUS_SCHOOL, FALSE
	applymovement LOCALID_PLAYER, SevenIsland_SevaultCanyon_House_Movement_ChanseyDance
	waitmovement 0
	fadedefaultbgm
	delay 30
	special HealPlayerParty
	msgbox SevenIsland_SevaultCanyon_House_Text_YoureAllChipperNow
	setflag FLAG_TEMP_2
	release
	end

SevenIsland_SevaultCanyon_House_EventScript_AlreadyDanced::
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SevenIsland_SevaultCanyon_House_Text_ChanseyDanceJoinIn
	release
	end

SevenIsland_SevaultCanyon_House_EventScript_DeclineDance::
	msgbox SevenIsland_SevaultCanyon_House_Text_ComeOnDance
	release
	end

SevenIsland_SevaultCanyon_House_Movement_ChanseyDance:
	walk_in_place_down
	delay_16
	walk_in_place_down
	delay_16
	walk_in_place_down
	delay_16
	walk_in_place_down
	delay_16
	walk_in_place_faster_right
	delay_4
	walk_in_place_faster_up
	delay_4
	walk_in_place_faster_left
	delay_4
	walk_in_place_faster_down
	delay_4
	step_end

SevenIsland_SevaultCanyon_House_Text_ChanseyDanceJoinIn:
    .string "Dance, dance!\n"
    .string "CHANSEY Dance!\p"
    .string "You join in, too!\n"
    .string "Dance, dance!$"

SevenIsland_SevaultCanyon_House_Text_WouldYouLikeToDance:
    .string "Would you like to dance?$"

SevenIsland_SevaultCanyon_House_Text_DancedChanseyDance:
    .string "{PLAYER} danced the CHANSEY Dance!$"

SevenIsland_SevaultCanyon_House_Text_YoureAllChipperNow:
    .string "Ahahahaha!\p"
    .string "There, you're all chipper now!\n"
    .string "Lucky!$"

SevenIsland_SevaultCanyon_House_Text_ComeOnDance:
    .string "Come on, dance!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_SevaultCanyon_House, translated by tools/ditto/import_frlg_events.py.

SevenIsland_SevaultCanyon_House_MapScripts::
	.byte 0

SevenIsland_SevaultCanyon_House_EventScript_Chansey::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox SevenIsland_SevaultCanyon_House_Text_Chansey
	waitmoncry
	release
	end

SevenIsland_SevaultCanyon_House_EventScript_ItemLuckyPunch::
	finditem ITEM_LUCKY_PUNCH
	end

SevenIsland_SevaultCanyon_House_Text_Chansey:
	.string "CHANSEY: Chansi! Chansi!$"
@ END ditto:import_frlg_events
