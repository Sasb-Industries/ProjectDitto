CherrygroveCity_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): CherrygroveCityNoop1Scene, SCENE_CHERRYGROVECITY_NOOP
@ Crystal scene script not ported (story state): CherrygroveCityNoop2Scene, SCENE_CHERRYGROVECITY_MEET_RIVAL
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, CherrygroveCityFlypointCallback
@ Crystal trigger not placed: (33, 6) SCENE_CHERRYGROVECITY_MEET_RIVAL -> CherrygroveRivalSceneNorth
@ Crystal trigger not placed: (33, 7) SCENE_CHERRYGROVECITY_MEET_RIVAL -> CherrygroveRivalSceneSouth

@ Project Ditto placeholder: needs hand script (Crystal special: special RestartMapMusic; Crystal CherrygroveCityGuideGent)
CherrygroveCity_GuideGent::
	msgbox CherrygroveCity_GuideGentIntroText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
CherrygroveCity_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal CherrygroveTeacherScript)
CherrygroveCity_CherrygroveTeacherScript::
	msgbox CherrygroveCity_CherrygroveTeacherText_NoMapCard_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal CherrygroveYoungsterScript)
CherrygroveCity_CherrygroveYoungsterScript::
	msgbox CherrygroveCity_CherrygroveYoungsterText_NoPokedex_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal MysticWaterGuy)
CherrygroveCity_MysticWaterGuy::
	msgbox CherrygroveCity_MysticWaterGuyTextBefore_Placeholder, MSGBOX_NPC
	end

CherrygroveCity_Sign::
	msgbox CherrygroveCity_SignText, MSGBOX_SIGN
	end

CherrygroveCity_GuideGentsHouseSign::
	msgbox CherrygroveCity_GuideGentsHouseSignText, MSGBOX_SIGN
	end

CherrygroveCity_MartSign::
	goto DittoJohto_EventScript_MartSign

CherrygroveCity_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

CherrygroveCity_GuideGentIntroText_Placeholder:
	.string "You're a rookie trainer, aren't you? I\n"
	.string "can tell!$"

CherrygroveCity_CherrygroveTeacherText_NoMapCard_Placeholder:
	.string "Did you talk to the old man by the\n"
	.string "POKéMON CENTER?$"

CherrygroveCity_CherrygroveYoungsterText_NoPokedex_Placeholder:
	.string "MR.POKéMON's house is still farther up\n"
	.string "ahead.$"

CherrygroveCity_MysticWaterGuyTextBefore_Placeholder:
	.string "A POKéMON I caught had an item.$"

CherrygroveCity_SignText:
	.string "CHERRYGROVE CITY\p"
	.string "The City of Cute, Fragrant Flowers$"

CherrygroveCity_GuideGentsHouseSignText:
	.string "GUIDE GENT'S HOUSE$"
@ END ditto:import_crystal_events
