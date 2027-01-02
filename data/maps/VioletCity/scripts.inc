@ Project Ditto: Earl (johto_scripting.md, area 1). Crystal's `follow` (Earl leads the player to the
@ Academy) is not in this engine: Earl spins, says his line, then walks to his Academy by himself
@ and appears inside (FLAG_JOHTO_HIDE_EARLS_ACADEMY_EARL cleared). Crystal's last line, spoken at the
@ door, is dropped with it.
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

VioletCity_EventScript_EarlFollow::
	msgbox VioletCity_FollowEarl, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VIOLET_CITY_EARL, VioletCity_Movement_EarlToAcademy
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_VIOLET_CITY_EARL
	setflag FLAG_JOHTO_HIDE_VIOLET_CITY_EARL
	clearflag FLAG_JOHTO_HIDE_EARLS_ACADEMY_EARL
	release
	end

VioletCity_Movement_EarlSpin:
	face_down
	face_left
	face_up
	face_right
	face_down
	step_end

VioletCity_Movement_EarlToAcademy:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_up
	step_end

VioletCity_EarlAsks:
	.string "Hello! You are trainer?\p"
	.string "Battle GYM LEADER, win you did?$"

VioletCity_VeryNice:
	.string "Ooh, la la! Very indeed nice!$"

VioletCity_FollowEarl:
	.string "Is that so? Then study shall you!\n"
	.string "Follow me!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, VioletCityFlypointCallback

VioletCity_MapScripts::
	.byte 0

VioletCity_LassScript::
	msgbox VioletCity_LassText, MSGBOX_NPC
	end

VioletCity_SuperNerdScript::
	msgbox VioletCity_SuperNerdText, MSGBOX_NPC
	end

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

VioletCity_LassText:
	.string "Ghosts are rumored to appear in SPROUT\n"
	.string "TOWER.\p"
	.string "They said normal-type POKéMON moves\n"
	.string "had no effect on ghosts.$"

VioletCity_SuperNerdText:
	.string "Hey, you're a POKéMON trainer?\p"
	.string "If you beat the GYM LEADER here, you'll\n"
	.string "be ready for prime time!$"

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
	.string "VIOLET CITY\p"
	.string "The City of Nostalgic Scents$"

VioletCity_VioletGymSignText:
	.string "VIOLET CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: FALKNER\p"
	.string "The Elegant Master of Flying POKéMON$"

VioletCity_SproutTowerSignText:
	.string "SPROUT TOWER\p"
	.string "Experience the Way of POKéMON$"

VioletCity_EarlsPokemonAcademySignText:
	.string "EARL'S POKéMON\n"
	.string "ACADEMY$"
@ END ditto:import_crystal_events
