@ Project Ditto: area 4. Two talkers change with the story.
EcruteakCity_Lass2Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_BEASTS_RELEASED, EcruteakCity_Lass2Released
	msgbox EcruteakCity_Text_Lass2, MSGBOX_DEFAULT
	release
	end

EcruteakCity_Lass2Released:
	msgbox EcruteakCity_Text_Lass2Released, MSGBOX_DEFAULT
	release
	end

EcruteakCity_FisherScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_AMPHY_CURED, EcruteakCity_FisherCured
	msgbox EcruteakCity_Text_Fisher, MSGBOX_DEFAULT
	release
	end

EcruteakCity_FisherCured:
	msgbox EcruteakCity_Text_FisherCured, MSGBOX_DEFAULT
	release
	end

EcruteakCity_Text_Lass2:
	.string "The tower that used to be here…\p"
	.string "My grandma told me it used to be much\n"
	.string "taller.$"

EcruteakCity_Text_Lass2Released:
	.string "Three big POKéMON ran off in different\n"
	.string "directions. What were they?$"

EcruteakCity_Text_Fisher:
	.string "I heard a rumor about OLIVINE\n"
	.string "LIGHTHOUSE.\p"
	.string "The POKéMON that serves as the beacon\n"
	.string "fell ill. Sounds like they are in\l"
	.string "trouble.$"

EcruteakCity_Text_FisherCured:
	.string "The POKéMON at OLIVINE LIGHTHOUSE has\n"
	.string "been cured.\p"
	.string "Boats can safely sail out to sea at\n"
	.string "night again.$"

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
	.string "ECRUTEAK CITY\n"
	.string "A Historical City\p"
	.string "Where the Past Meets the Present$"

EcruteakCity_TinTowerSignText:
	.string "TIN TOWER\p"
	.string "A legendary POKéMON is said to roost\n"
	.string "here.$"

EcruteakCity_EcruteakGymSignText:
	.string "ECRUTEAK CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: MORTY\p"
	.string "The Mystic Seer of the Future$"

EcruteakCity_EcruteakDanceTheaterSignText:
	.string "ECRUTEAK DANCE\n"
	.string "THEATER$"

EcruteakCity_BurnedTowerSignText:
	.string "BURNED TOWER\p"
	.string "It was destroyed by a mysterious fire.\p"
	.string "Please stay away, as it is unsafe.$"
@ END ditto:import_crystal_events
