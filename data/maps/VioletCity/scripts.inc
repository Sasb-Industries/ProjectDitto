@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, VioletCityFlypointCallback

VioletCity_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special RestartMapMusic; Crystal VioletCityEarlScript)
VioletCity_EarlScript::
	msgbox VioletCity_Text_EarlAsksIfYouBeatFalkner_Placeholder, MSGBOX_NPC
	end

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

VioletCity_Text_EarlAsksIfYouBeatFalkner_Placeholder:
	.string "Hello! You are trainer?$"

VioletCity_LassText:
	.string "Ghosts are rumored to appear in SPROUT\n"
	.string "TOWER.\p"
	.string "They said normaltype POKéMON moves had\n"
	.string "no effect on ghosts.$"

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
	.string "VIOLET CITY The City of Nostalgic\n"
	.string "Scents$"

VioletCity_VioletGymSignText:
	.string "VIOLET CITY POKéMON GYM LEADER:\n"
	.string "FALKNER The Elegant Master of Flying\l"
	.string "POKéMON$"

VioletCity_SproutTowerSignText:
	.string "SPROUT TOWER Experience the Way of\n"
	.string "POKéMON$"

VioletCity_EarlsPokemonAcademySignText:
	.string "EARL'S POKéMON ACADEMY$"
@ END ditto:import_crystal_events
