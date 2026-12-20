CianwoodCity_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): CianwoodCityNoop1Scene, SCENE_CIANWOODCITY_NOOP
@ Crystal scene script not ported (story state): CianwoodCityNoop2Scene, SCENE_CIANWOODCITY_SUICUNE_AND_EUSINE
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, CianwoodCityFlypointAndSuicuneCallback
@ Crystal trigger not placed: (11, 16) SCENE_CIANWOODCITY_SUICUNE_AND_EUSINE -> CianwoodCitySuicuneAndEusine

CianwoodCity_Youngster::
	msgbox CianwoodCity_YoungsterText, MSGBOX_NPC
	end

CianwoodCity_PokefanM::
	msgbox CianwoodCity_PokefanMText, MSGBOX_NPC
	end

CianwoodCity_Lass::
	msgbox CianwoodCity_LassText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal CianwoodCityChucksWife)
CianwoodCity_ChucksWife::
	msgbox CianwoodCity_ChucksWifeEasierToFlyText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
CianwoodCity_ObjectEvent::
	end

CianwoodCity_Sign::
	msgbox CianwoodCity_SignText, MSGBOX_SIGN
	end

CianwoodCity_CianwoodGymSign::
	msgbox CianwoodCity_CianwoodGymSignText, MSGBOX_SIGN
	end

CianwoodCity_CianwoodPokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

CianwoodCity_CianwoodPharmacySign::
	msgbox CianwoodCity_CianwoodPharmacySignText, MSGBOX_SIGN
	end

CianwoodCity_CianwoodPhotoStudioSign::
	msgbox CianwoodCity_CianwoodPhotoStudioSignText, MSGBOX_SIGN
	end

CianwoodCity_CianwoodPokeSeerSign::
	msgbox CianwoodCity_CianwoodPokeSeerSignText, MSGBOX_SIGN
	end

CianwoodCity_YoungsterText:
	.string "If you use FLY, you can get back\p"
	.string "to OLIVINE in-stantly.$"

CianwoodCity_PokefanMText:
	.string "Boulders to the north of town can be\n"
	.string "crushed.\p"
	.string "They may be hiding something.\p"
	.string "Your POKéMON could use ROCK SMASH to\n"
	.string "break them.$"

CianwoodCity_LassText:
	.string "CHUCK, the GYM LEADER, spars with\p"
	.string "his fighting POKé MON.$"

CianwoodCity_ChucksWifeEasierToFlyText_Placeholder:
	.string "You crossed the sea to get here?$"

CianwoodCity_SignText:
	.string "CIANWOOD CITY\p"
	.string "A Port Surrounded by Rough Seas$"

CianwoodCity_CianwoodGymSignText:
	.string "CIANWOOD CITY POKéMON GYM\p"
	.string "LEADER: CHUCK\p"
	.string "His Roaring Fists Do the Talking$"

CianwoodCity_CianwoodPharmacySignText:
	.string "500 Years of Tradition\p"
	.string "CIANWOOD CITY PHARMACY\p"
	.string "We Await Your Medicinal Queries$"

CianwoodCity_CianwoodPhotoStudioSignText:
	.string "CIANWOOD CITY PHOTO STUDIO\p"
	.string "Take a Snapshot as a Keepsake!$"

CianwoodCity_CianwoodPokeSeerSignText:
	.string "THE POKé SEER AHEAD$"
@ END ditto:import_crystal_events
