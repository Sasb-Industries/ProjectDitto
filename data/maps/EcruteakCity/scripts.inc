@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, EcruteakCityFlypointCallback

EcruteakCity_MapScripts::
	.byte 0

EcruteakCity_Gramps1Script::
	msgbox EcruteakCity_Gramps1Text, MSGBOX_NPC
	end

EcruteakCity_Gramps2Script::
	msgbox EcruteakCity_Gramps2Text, MSGBOX_NPC
	end

EcruteakCity_Lass1Script::
	msgbox EcruteakCity_Lass1Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal EcruteakCityLass2Script)
EcruteakCity_Lass2Script::
	msgbox EcruteakCity_Lass2Text_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal EcruteakCityFisherScript)
EcruteakCity_FisherScript::
	msgbox EcruteakCity_FisherText_Placeholder, MSGBOX_NPC
	end

EcruteakCity_YoungsterScript::
	msgbox EcruteakCity_YoungsterText, MSGBOX_NPC
	end

EcruteakCity_Gramps3Script::
	msgbox EcruteakCity_Gramps3Text, MSGBOX_NPC
	end

EcruteakCity_Sign::
	msgbox EcruteakCity_SignText, MSGBOX_SIGN
	end

EcruteakCity_TinTowerSign::
	msgbox EcruteakCity_TinTowerSignText, MSGBOX_SIGN
	end

EcruteakCity_EcruteakGymSign::
	msgbox EcruteakCity_EcruteakGymSignText, MSGBOX_SIGN
	end

EcruteakCity_EcruteakDanceTheaterSign::
	msgbox EcruteakCity_EcruteakDanceTheaterSignText, MSGBOX_SIGN
	end

EcruteakCity_BurnedTowerSign::
	msgbox EcruteakCity_BurnedTowerSignText, MSGBOX_SIGN
	end

EcruteakCity_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

EcruteakCity_MartSign::
	goto DittoJohto_EventScript_MartSign

EcruteakCity_Gramps1Text:
	.string "ECRUTEAK used to have two towers:\p"
	.string "one each in the east and west.$"

EcruteakCity_Gramps2Text:
	.string "Ah, child. Have you learned to dance like\n"
	.string "the KIMONO GIRLS?\p"
	.string "If you go to their DANCE THEATER, an\n"
	.string "odd old man will give you something nice,\l"
	.string "I hear.$"

EcruteakCity_Lass1Text:
	.string "I'm going to practice at the DANCE\n"
	.string "THEATER. Care to join me?$"

EcruteakCity_Lass2Text_Placeholder:
	.string "The tower that used to be here…$"

EcruteakCity_FisherText_Placeholder:
	.string "I heard a rumor about OLIVINE\n"
	.string "LIGHTHOUSE.$"

EcruteakCity_YoungsterText:
	.string "I hear POKéMON are rampaging at the\n"
	.string "LAKE OF RAGE. I'd like to see that.$"

EcruteakCity_Gramps3Text:
	.string "In the distant past…\p"
	.string "This tower burned in a fire. Three\n"
	.string "nameless POKéMON perished in it.\p"
	.string "A rainbow-colored POKéMON descended\n"
	.string "from the sky and resurrected them…\p"
	.string "It's a legend that has been passed down\n"
	.string "by ECRUTEAK GYM LEADERS.\p"
	.string "Me?\p"
	.string "I was a trainer way back when. Hohoho!$"

EcruteakCity_SignText:
	.string "ECRUTEAK CITY A Historical City Where\n"
	.string "the Past Meets the Present$"

EcruteakCity_TinTowerSignText:
	.string "TIN TOWER A legendary POKé MON is said\n"
	.string "to roost here.$"

EcruteakCity_EcruteakGymSignText:
	.string "ECRUTEAK CITY POKéMON GYM LEADER:\n"
	.string "MORTY The Mystic Seer of the Future$"

EcruteakCity_EcruteakDanceTheaterSignText:
	.string "ECRUTEAK DANCE THEATER$"

EcruteakCity_BurnedTowerSignText:
	.string "BURNED TOWER It was destroyed by a\n"
	.string "mysterious fire.\p"
	.string "Please stay away, as it is unsafe.$"
@ END ditto:import_crystal_events
