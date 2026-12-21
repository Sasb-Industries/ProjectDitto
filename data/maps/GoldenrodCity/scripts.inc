@ Hand-written (Project Ditto, Johto area 3).
@ Every time the city loads, OnTransition sets the hide flags from the story flags (not from a one-off event):
@   - Floria stands by the weird tree on Route 36 until the player has met her (Crystal's Fly-point-and-Floria
@     callback; the Fly point itself is the engine's: leave FlypointCallback alone);
@   - the Rocket takeover: while FLAG_JOHTO_STORY_ROCKET_TAKEOVER is set (areas 6 and 7: the base is cleared, the
@     tower is not) the civilians go and all six Rockets stand about; the Radio Tower maps read the same three
@     hide flags (FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS, _GOLDENROD_CITY_ROCKET_TAKEOVER and
@     _RADIO_TOWER_ROCKET_TAKEOVER). Crystal turns the first two Rockets on at six badges and the rest at seven;
@     this game turns them on together, with the base.
@   - the Rocket scout (4,16) stands there until FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED.
GoldenrodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_OnTransition
	.byte 0

GoldenrodCity_OnTransition::
	goto_if_set FLAG_JOHTO_STORY_MET_FLORIA, GoldenrodCity_EventScript_FloriaDone
	clearflag FLAG_JOHTO_HIDE_FLORIA_AT_SUDOWOODO
GoldenrodCity_EventScript_FloriaDone::
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, GoldenrodCity_EventScript_TakeoverOver
	goto_if_unset FLAG_JOHTO_STORY_ROCKET_TAKEOVER, GoldenrodCity_EventScript_TakeoverOver
	setflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_ROCKET_TAKEOVER
	clearflag FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_ROCKET_SCOUT
	end

GoldenrodCity_EventScript_TakeoverOver::
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS
	setflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_ROCKET_TAKEOVER
	setflag FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, GoldenrodCity_EventScript_ScoutGone
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_ROCKET_SCOUT
	end

GoldenrodCity_EventScript_ScoutGone::
	setflag FLAG_JOHTO_HIDE_GOLDENROD_CITY_ROCKET_SCOUT
	end

GoldenrodCity_CooltrainerF1Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, GoldenrodCity_EventScript_CooltrainerF1Cleared
	msgbox GoldenrodCity_Text_CooltrainerF1, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_EventScript_CooltrainerF1Cleared::
	msgbox GoldenrodCity_Text_CooltrainerF1Cleared, MSGBOX_DEFAULT
	release
	end

@ Crystal's woman advertises the Radio Tower's promotion that turns the POKéGEAR into a radio. There is no
@ POKéGEAR in this game (design.md: dropped), so only the landmark and the campaign are kept, and she has
@ no second line for owning a Radio Card.
GoldenrodCity_CooltrainerF2Script::
	msgbox GoldenrodCity_Text_CooltrainerF2, MSGBOX_NPC
	end

GoldenrodCity_RocketScoutScript::
	lock
	msgbox GoldenrodCity_Text_ScoutOne, MSGBOX_DEFAULT
	faceplayer
	msgbox GoldenrodCity_Text_ScoutTwo, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceUp
	waitmovement 0
	release
	end

GoldenrodCity_Text_CooltrainerF1:
	.string "Is that man in black dressed up like a\n"
	.string "TEAM ROCKET member? How silly!$"

GoldenrodCity_Text_CooltrainerF1Cleared:
	.string "Was that man in black really part of\n"
	.string "TEAM ROCKET? I can't believe it!$"

GoldenrodCity_Text_CooltrainerF2:
	.string "The RADIO TOWER in GOLDENROD CITY is a\n"
	.string "landmark.\p"
	.string "They're running a promotional campaign\n"
	.string "right now.$"

GoldenrodCity_Text_ScoutOne:
	.string "So this is the RADIO TOWER…$"

GoldenrodCity_Text_ScoutTwo:
	.string "What do you want, you pest? Scram!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodCityFlypointAndFloriaCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodCityMoveTutorCallback

GoldenrodCity_PokefanMScript::
	msgbox GoldenrodCity_PokefanMText, MSGBOX_NPC
	end

GoldenrodCity_Youngster1Script::
	msgbox GoldenrodCity_Youngster1Text, MSGBOX_NPC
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
