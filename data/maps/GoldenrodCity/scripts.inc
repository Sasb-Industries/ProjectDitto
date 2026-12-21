@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodCityFlypointAndFloriaCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodCityMoveTutorCallback

GoldenrodCity_MapScripts::
	.byte 0

GoldenrodCity_PokefanMScript::
	msgbox GoldenrodCity_PokefanMText, MSGBOX_NPC
	end

GoldenrodCity_Youngster1Script::
	msgbox GoldenrodCity_Youngster1Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal GoldenrodCityCooltrainerF1Script)
GoldenrodCity_CooltrainerF1Script::
	msgbox GoldenrodCity_CooltrainerF1Text_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal GoldenrodCityCooltrainerF2Script)
GoldenrodCity_CooltrainerF2Script::
	msgbox GoldenrodCity_CooltrainerF2Text_Placeholder, MSGBOX_NPC
	end

GoldenrodCity_Youngster2Script::
	msgbox GoldenrodCity_Youngster2Text, MSGBOX_NPC
	end

GoldenrodCity_LassScript::
	msgbox GoldenrodCity_LassText, MSGBOX_NPC
	end

GoldenrodCity_GrampsScript::
	msgbox GoldenrodCity_GrampsText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodCityRocketScoutScript)
GoldenrodCity_RocketScoutScript::
	msgbox GoldenrodCity_RocketScoutText1_Placeholder, MSGBOX_NPC
	end

GoldenrodCity_Rocket1Script::
	msgbox GoldenrodCity_Rocket1Text, MSGBOX_NPC
	end

GoldenrodCity_Rocket2Script::
	msgbox GoldenrodCity_Rocket2Text, MSGBOX_NPC
	end

GoldenrodCity_Rocket3Script::
	msgbox GoldenrodCity_Rocket3Text, MSGBOX_NPC
	end

GoldenrodCity_Rocket4Script::
	msgbox GoldenrodCity_Rocket4Text, MSGBOX_NPC
	end

GoldenrodCity_Rocket5Script::
	msgbox GoldenrodCity_Rocket5Text, MSGBOX_NPC
	end

GoldenrodCity_Rocket6Script::
	msgbox GoldenrodCity_Rocket6Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayCoinCaseBalance; Crystal MoveTutorScript)
GoldenrodCity_MoveTutorScript::
	msgbox GoldenrodCity_MoveTutorAskTeachAMoveText_Placeholder, MSGBOX_NPC
	end

GoldenrodCity_StationSign::
	msgbox GoldenrodCity_StationSignText, MSGBOX_SIGN
	end

GoldenrodCity_RadioTowerSign::
	msgbox GoldenrodCity_RadioTowerSignText, MSGBOX_SIGN
	end

GoldenrodCity_GoldenrodDeptStoreSign::
	msgbox GoldenrodCity_GoldenrodDeptStoreSignText, MSGBOX_SIGN
	end

GoldenrodCity_GoldenrodGymSign::
	msgbox GoldenrodCity_GoldenrodGymSignText, MSGBOX_SIGN
	end

GoldenrodCity_Sign::
	msgbox GoldenrodCity_SignText, MSGBOX_SIGN
	end

GoldenrodCity_BikeShopSign::
	msgbox GoldenrodCity_BikeShopSignText, MSGBOX_SIGN
	end

GoldenrodCity_GameCornerSign::
	msgbox GoldenrodCity_GameCornerSignText, MSGBOX_SIGN
	end

GoldenrodCity_NameRaterSign::
	msgbox GoldenrodCity_NameRaterSignText, MSGBOX_SIGN
	end

GoldenrodCity_UndergroundSignNorth::
	msgbox GoldenrodCity_UndergroundSignNorthText, MSGBOX_SIGN
	end

GoldenrodCity_UndergroundSignSouth::
	msgbox GoldenrodCity_UndergroundSignSouthText, MSGBOX_SIGN
	end

GoldenrodCity_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

GoldenrodCity_FlowerShopSign::
	msgbox GoldenrodCity_FlowerShopSignText, MSGBOX_SIGN
	end

GoldenrodCity_PokefanMText:
	.string "They built the new RADIO TOWER to\n"
	.string "replace the old, creaky one.$"

GoldenrodCity_Youngster1Text:
	.string "I know there's a new BIKE SHOP, but I\n"
	.string "can't find it anywhere.$"

GoldenrodCity_CooltrainerF1Text_Placeholder:
	.string "Is that man in black dressed up like a\n"
	.string "TEAM ROCKET member? How silly!$"

GoldenrodCity_CooltrainerF2Text_Placeholder:
	.string "The RADIO TOWER in GOLDENROD CITY is a\n"
	.string "landmark.$"

GoldenrodCity_Youngster2Text:
	.string "E-he-he-he…\p"
	.string "I got in trouble for playing in the\n"
	.string "basement of the DEPT.STORE.$"

GoldenrodCity_LassText:
	.string "The man at that house rates your\n"
	.string "POKéMON names.\p"
	.string "He can even rename your POKéMON.$"

GoldenrodCity_GrampsText:
	.string "Whew! This is one big town. I don't know\n"
	.string "where anything is.$"

GoldenrodCity_RocketScoutText1_Placeholder:
	.string "So this is the RADIO TOWER…$"

GoldenrodCity_Rocket1Text:
	.string "Stay out of the way! Beat it!$"

GoldenrodCity_Rocket2Text:
	.string "Take over the RADIO TOWER…\p"
	.string "What? It's none of your business!$"

GoldenrodCity_Rocket3Text:
	.string "POKéMON? They're nothing more than\n"
	.string "tools for making money!$"

GoldenrodCity_Rocket4Text:
	.string "Our dream will soon come true…\p"
	.string "It was such a long struggle…$"

GoldenrodCity_Rocket5Text:
	.string "Hey, brat! You don't belong here! Get\n"
	.string "lost!$"

GoldenrodCity_Rocket6Text:
	.string "Come taste the true terror of TEAM\n"
	.string "ROCKET!$"

GoldenrodCity_MoveTutorAskTeachAMoveText_Placeholder:
	.string "I can teach your POKéMON amazing moves\n"
	.string "if you'd like.$"

GoldenrodCity_StationSignText:
	.string "GOLDENROD CITY STATION$"

GoldenrodCity_RadioTowerSignText:
	.string "GOLDENROD CITY RADIO TOWER$"

GoldenrodCity_GoldenrodDeptStoreSignText:
	.string "Full Selection of POKéMON Goods!\p"
	.string "GOLDENROD CITY DEPT.STORE$"

GoldenrodCity_GoldenrodGymSignText:
	.string "GOLDENROD CITY POKéMON GYM LEADER:\n"
	.string "WHITNEY The Incredibly Pretty Girl!$"

GoldenrodCity_SignText:
	.string "GOLDENROD CITY The Festive City of\n"
	.string "Opulent Charm$"

GoldenrodCity_BikeShopSignText:
	.string "The World is a Cycle Path! BIKE SHOP$"

GoldenrodCity_GameCornerSignText:
	.string "Your Playground!\p"
	.string "GOLDENROD CITY GAME CORNER$"

GoldenrodCity_NameRaterSignText:
	.string "NAME RATER Get Your POKéMON Nicknames\n"
	.string "Rated$"

GoldenrodCity_UndergroundSignNorthText:
	.string "UNDERGROUND ENTRANCE$"

GoldenrodCity_UndergroundSignSouthText:
	.string "UNDERGROUND ENTRANCE$"

GoldenrodCity_FlowerShopSignText:
	.string "Blooming Beautiful FLOWER SHOP$"
@ END ditto:import_crystal_events
