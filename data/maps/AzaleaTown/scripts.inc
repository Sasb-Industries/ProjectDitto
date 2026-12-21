@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaTown, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): AzaleaTownNoop1Scene, SCENE_AZALEATOWN_NOOP
@ Crystal scene script not ported (story state): AzaleaTownNoop2Scene, SCENE_AZALEATOWN_RIVAL_BATTLE
@ Crystal scene script not ported (story state): AzaleaTownNoop3Scene, SCENE_AZALEATOWN_KURT_RETURNS_GS_BALL
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, AzaleaTownFlypointCallback
@ Crystal trigger not placed: (5, 10) SCENE_AZALEATOWN_RIVAL_BATTLE -> AzaleaTownRivalBattleScene1
@ Crystal trigger not placed: (5, 11) SCENE_AZALEATOWN_RIVAL_BATTLE -> AzaleaTownRivalBattleScene2
@ Crystal trigger not placed: (9, 6) SCENE_AZALEATOWN_KURT_RETURNS_GS_BALL -> AzaleaTownCelebiScene

AzaleaTown_MapScripts::
	.byte 0

AzaleaTown_Rocket1Script::
	msgbox AzaleaTown_Rocket1Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal AzaleaTownGrampsScript)
AzaleaTown_GrampsScript::
	msgbox AzaleaTown_GrampsTextBefore_Placeholder, MSGBOX_NPC
	end

AzaleaTown_TeacherScript::
	msgbox AzaleaTown_TeacherText, MSGBOX_NPC
	end

AzaleaTown_YoungsterScript::
	msgbox AzaleaTown_YoungsterText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: pause; Crystal AzaleaTownSlowpokeScript)
AzaleaTown_SlowpokeScript::
	msgbox AzaleaTown_SlowpokeText1_Placeholder, MSGBOX_NPC
	end

AzaleaTown_WhiteApricornTree::
	setvar VAR_0x8008, ITEM_WHITE_APRICORN
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_AZALEA_TOWN, AzaleaTown_WhiteApricornTree_PickedToday
	goto AzaleaTown_WhiteApricornTree_Bears

AzaleaTown_WhiteApricornTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, AzaleaTown_WhiteApricornTree_Picked
	end

AzaleaTown_WhiteApricornTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_AZALEA_TOWN
	end

AzaleaTown_WhiteApricornTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
AzaleaTown_ObjectEvent::
	end

AzaleaTown_Rocket2Script::
	msgbox AzaleaTown_Rocket2Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal AzaleaTownKurtScript)
AzaleaTown_KurtScript::
	msgbox AzaleaTown_KurtText3_Placeholder, MSGBOX_NPC
	end

AzaleaTown_Sign::
	msgbox AzaleaTown_SignText, MSGBOX_SIGN
	end

AzaleaTown_KurtsHouseSign::
	msgbox AzaleaTown_KurtsHouseSignText, MSGBOX_SIGN
	end

AzaleaTown_AzaleaGymSign::
	msgbox AzaleaTown_AzaleaGymSignText, MSGBOX_SIGN
	end

AzaleaTown_SlowpokeWellSign::
	msgbox AzaleaTown_SlowpokeWellSignText, MSGBOX_SIGN
	end

AzaleaTown_CharcoalKilnSign::
	msgbox AzaleaTown_CharcoalKilnSignText, MSGBOX_SIGN
	end

AzaleaTown_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

AzaleaTown_MartSign::
	goto DittoJohto_EventScript_MartSign

AzaleaTown_IlextForestSign::
	msgbox AzaleaTown_IlexForestSignText, MSGBOX_SIGN
	end

AzaleaTown_Rocket1Text:
	.string "It's unsafe to go in there, so I'm\n"
	.string "standing guard.\p"
	.string "Aren't I a good Samaritan?$"

AzaleaTown_GrampsTextBefore_Placeholder:
	.string "The SLOWPOKE have disappeared from\n"
	.string "town…$"

AzaleaTown_TeacherText:
	.string "Did you come to get KURT to make some\n"
	.string "BALLS?\p"
	.string "A lot of people do just that.$"

AzaleaTown_YoungsterText:
	.string "Cut through AZALEA and you'll be in\n"
	.string "ILEX FOREST.\p"
	.string "But these skinny trees make it\n"
	.string "impossible to get through.\p"
	.string "The CHARCOAL MAN's POKéMON can CUT\n"
	.string "down trees.$"

AzaleaTown_SlowpokeText1_Placeholder:
	.string "SLOWPOKE: …$"

AzaleaTown_Rocket2Text:
	.string "Do you know about SLOWPOKETAIL? I\n"
	.string "heard it's tasty!\p"
	.string "Aren't you glad I told you that?$"

AzaleaTown_KurtText3_Placeholder:
	.string "Could you go see why ILEX FOREST is so\n"
	.string "restless?$"

AzaleaTown_SignText:
	.string "AZALEA TOWN Where People and POKéMON\n"
	.string "Live in Happy Harmony$"

AzaleaTown_KurtsHouseSignText:
	.string "KURT'S HOUSE$"

AzaleaTown_AzaleaGymSignText:
	.string "AZALEA TOWN POKéMON GYM LEADER: BUGSY\n"
	.string "The Walking Bug POKéMON Encyclopedia$"

AzaleaTown_SlowpokeWellSignText:
	.string "SLOWPOKE WELL Also known as the\n"
	.string "RAINMAKER WELL.\p"
	.string "Locals believe that a SLOWPOKE's yawn\n"
	.string "summons rain.\p"
	.string "Records show that a SLOWPOKE's yawn\n"
	.string "ended a drought 400 years ago.$"

AzaleaTown_CharcoalKilnSignText:
	.string "CHARCOAL KILN$"

AzaleaTown_IlexForestSignText:
	.string "ILEX FOREST Enter through the gate.$"
@ END ditto:import_crystal_events
