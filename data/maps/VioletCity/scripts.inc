@ Project Ditto: Earl (johto_scripting.md, area 1). He walks the player to his Academy as in Crystal
@ (its `follow` is done by moving both at once, the player one step behind), spinning on the way.
VioletCity_EarlScript::
	lock
	faceplayer
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_EarlSpin
	waitmovement 0
	faceplayer
	msgbox VioletCity_EarlAsks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VioletCity_EventScript_EarlFollow
	msgbox VioletCity_VeryNice, MSGBOX_DEFAULT
	release
	end

@ Earl starts at (13, 16). VAR_FACING is the side he was talked to from.
VioletCity_EventScript_EarlFollow::
	msgbox VioletCity_FollowEarl, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_GSC_SHOW_ME_AROUND, FALSE
	@ a player below him is in his way: he steps round, and the player takes his old place
	goto_if_eq VAR_FACING, DIR_NORTH, VioletCity_EventScript_EarlRound
	call_if_eq VAR_FACING, DIR_SOUTH, VioletCity_EventScript_EarlStartFromAbove
	call_if_eq VAR_FACING, DIR_EAST, VioletCity_EventScript_EarlStartFromWest
	call_if_eq VAR_FACING, DIR_WEST, VioletCity_EventScript_EarlStartFromEast
	call VioletCity_EventScript_EarlStops
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl2
	applymovement LOCALID_PLAYER, VioletCity_Movement_Player2
	waitmovement 0
	goto VioletCity_EventScript_EarlLastLeg
	end

VioletCity_EventScript_EarlRound::
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl1Round
	applymovement LOCALID_PLAYER, VioletCity_Movement_PlayerBelow1
	waitmovement 0
	call VioletCity_EventScript_EarlStops
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl2Round
	applymovement LOCALID_PLAYER, VioletCity_Movement_Player2Round
	waitmovement 0
	goto VioletCity_EventScript_EarlLastLeg
	end

VioletCity_EventScript_EarlStartFromAbove::
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl1
	applymovement LOCALID_PLAYER, VioletCity_Movement_PlayerAbove1
	waitmovement 0
	return

VioletCity_EventScript_EarlStartFromWest::
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl1
	applymovement LOCALID_PLAYER, VioletCity_Movement_PlayerWest1
	waitmovement 0
	return

VioletCity_EventScript_EarlStartFromEast::
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl1
	applymovement LOCALID_PLAYER, VioletCity_Movement_PlayerEast1
	waitmovement 0
	return

VioletCity_EventScript_EarlStops::
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_EarlSpin
	waitmovement 0
	return

VioletCity_EventScript_EarlLastLeg::
	call VioletCity_EventScript_EarlStops
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl3
	applymovement LOCALID_PLAYER, VioletCity_Movement_Player3
	waitmovement 0
	call VioletCity_EventScript_EarlStops
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl4
	applymovement LOCALID_PLAYER, VioletCity_Movement_Player4
	waitmovement 0
	call VioletCity_EventScript_EarlStops
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl5
	applymovement LOCALID_PLAYER, VioletCity_Movement_Player5
	waitmovement 0
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_EarlSpin
	waitmovement 0
	fadedefaultbgm
@ Project Ditto: NEW LINE for Sasha's review (Crystal: "Good it is you study here!")
	msgbox VioletCity_Text_HereTeacher, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_EarlSpin
	waitmovement 0
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_Earl5
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_VIOLET_CITY_EARL
	setflag FLAG_JOHTO_HIDE_VIOLET_CITY_EARL
	clearflag FLAG_JOHTO_HIDE_EARLS_ACADEMY_EARL
	release
	end

VioletCity_Movement_EarlSpin:
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_4
	step_end

VioletCity_Movement_Earl1:
	walk_down
	walk_down
	step_end

VioletCity_Movement_Earl1Round:
	walk_right
	walk_down
	walk_down
	step_end

VioletCity_Movement_Earl2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

VioletCity_Movement_Earl2Round:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

VioletCity_Movement_Earl3:
	walk_down
	step_end

VioletCity_Movement_Earl4:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

VioletCity_Movement_Earl5:
	walk_up
	step_end

VioletCity_Movement_PlayerAbove1:
	delay_1
	walk_down
	walk_down
	step_end

VioletCity_Movement_PlayerWest1:
	delay_1
	walk_right
	walk_down
	step_end

VioletCity_Movement_PlayerEast1:
	delay_1
	walk_left
	walk_down
	step_end

VioletCity_Movement_PlayerBelow1:
	delay_1
	walk_up
	walk_right
	walk_down
	step_end

VioletCity_Movement_Player2:
	delay_1
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

VioletCity_Movement_Player2Round:
	delay_1
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

VioletCity_Movement_Player3:
	delay_1
	walk_right
	step_end

VioletCity_Movement_Player4:
	delay_1
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

VioletCity_Movement_Player5:
	delay_1
	walk_right
	face_up
	step_end

VioletCity_EarlAsks:
	.string "Hello! You are trainer?\p"
	.string "Battle GYM LEADER, win you did?$"

VioletCity_VeryNice:
	.string "Ooh, la la! Very indeed nice!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal takes the player for a pupil)
VioletCity_FollowEarl:
	.string "Is that so? Then visit you must!\p"
	.string "My students, a real trainer they should\n"
	.string "meet! Follow me!$"

VioletCity_Text_HereTeacher:
	.string "Here, teacher I am. Good it is you\n"
	.string "visit!\p"
	.string "My students, much to ask they have!$"

@ Project Ditto: NEW LINE for Sasha's review
VioletCity_LassScript::
	msgbox VioletCity_Text_Ghosts, MSGBOX_NPC
	end

VioletCity_Text_Ghosts:
	.string "At night, GHOST POKéMON come out in\n"
	.string "SPROUT TOWER.\p"
	.string "I've never dared to go and look!$"

@ Project Ditto: NEW LINE for Sasha's review
VioletCity_SuperNerdScript::
	msgbox VioletCity_Text_Badges, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
VioletCity_Text_Badges:
	.string "Hey, you're a POKéMON trainer? A\n"
	.string "strong one, by the look of you.\p"
	.string "Our GYM LEADER is going to love you!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, VioletCityFlypointCallback

VioletCity_MapScripts::
	.byte 0

VioletCity_GrampsScript::
	msgbox VioletCity_GrampsText, MSGBOX_NPC
	end

VioletCity_YoungsterScript::
	msgbox VioletCity_YoungsterText, MSGBOX_NPC
	end

VioletCity_FruitTree::
	setvar VAR_0x8008, ITEM_CHERI_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_VIOLET_CITY, VioletCity_FruitTree_PickedToday
	goto VioletCity_FruitTree_Bears

VioletCity_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, VioletCity_FruitTree_Picked
	end

VioletCity_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_VIOLET_CITY
	end

VioletCity_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

VioletCity_PPUp::
	finditem ITEM_PP_UP
	end

VioletCity_RareCandy::
	finditem ITEM_RARE_CANDY
	end

VioletCity_Sign::
	msgbox VioletCity_SignText, MSGBOX_SIGN
	end

VioletCity_VioletGymSign::
	msgbox VioletCity_VioletGymSignText, MSGBOX_SIGN
	end

VioletCity_SproutTowerSign::
	msgbox VioletCity_SproutTowerSignText, MSGBOX_SIGN
	end

VioletCity_EarlsPokemonAcademySign::
	msgbox VioletCity_EarlsPokemonAcademySignText, MSGBOX_SIGN
	end

VioletCity_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

VioletCity_MartSign::
	goto DittoJohto_EventScript_MartSign

VioletCity_GrampsText:
	.string "FALKNER, from the VIOLET POKéMON GYM,\n"
	.string "is a fine trainer!\p"
	.string "He inherited his father's gym and has\n"
	.string "done a great job with it.$"

VioletCity_YoungsterText:
	.string "I saw a wiggly tree up ahead!\p"
	.string "If you touch it, it squirms and dances!\n"
	.string "Cool!$"

VioletCity_SignText:
	.string "VIOLET CITY\n"
	.string "The City of Nostalgic Scents$"

VioletCity_VioletGymSignText:
	.string "VIOLET CITY POKéMON GYM LEADER:\n"
	.string "FALKNER The Elegant Master of Flying\l"
	.string "POKéMON$"

VioletCity_SproutTowerSignText:
	.string "SPROUT TOWER\n"
	.string "Experience the Way of POKéMON$"

VioletCity_EarlsPokemonAcademySignText:
	.string "EARL'S POKéMON ACADEMY$"
@ END ditto:import_crystal_events
