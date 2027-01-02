@ Project Ditto: Cherrygrove City (johto_scripting.md, area 1). SILVER waits at the east end once the
@ MYSTERY EGG is in hand (VAR_JOHTO_A1_PROGRESS 4), as Crystal's SCENE_CHERRYGROVECITY_MEET_RIVAL.
@ He names himself in this scene, so the cop scene in the lab needs no naming screen.
@ The Guide Gent walks the player round town as in Crystal (its `follow` is done by moving both at
@ once, the player one step behind); the MAP CARD gift becomes a MAX REVIVE.

CherrygroveCity_EventScript_RivalSceneNorth::
	lockall
	goto_if_set FLAG_JOHTO_A1_BEAT_CHERRYGROVE_RIVAL, CherrygroveCity_EventScript_RivalNothing
	setvar VAR_0x8004, 0
	goto CherrygroveCity_EventScript_RivalScene
	end

CherrygroveCity_EventScript_RivalSceneSouth::
	lockall
	goto_if_set FLAG_JOHTO_A1_BEAT_CHERRYGROVE_RIVAL, CherrygroveCity_EventScript_RivalNothing
	setvar VAR_0x8004, 1
	goto CherrygroveCity_EventScript_RivalScene
	end

CherrygroveCity_EventScript_GentStepsBack::
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GentStepsBack
	waitmovement 0
	return

CherrygroveCity_EventScript_RivalNothing::
	releaseall
	end

CherrygroveCity_EventScript_RivalScene::
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 1
	delay 15
	@ the rival comes in from the east on the player's row
	call_if_eq VAR_0x8004, 0, CherrygroveCity_EventScript_RivalAppearNorth
	call_if_eq VAR_0x8004, 1, CherrygroveCity_EventScript_RivalAppearSouth
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	msgbox CherrygroveCity_RivalSeen, MSGBOX_DEFAULT
	closemessage
	@ He holds the starter that is strong against the player's (Crystal: RIVAL1_1_<his starter>).
	call_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, CherrygroveCity_EventScript_BattleChikorita
	call_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, CherrygroveCity_EventScript_BattleCyndaquil
	call_if_eq VAR_JOHTO_STARTER, SPECIES_CYNDAQUIL, CherrygroveCity_EventScript_BattleTotodile
	playbgm MUS_GSC_RIVAL_AFTER, FALSE
	msgbox CherrygroveCity_Text_RivalAfter, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JOHTO_A1_BEAT_CHERRYGROVE_RIVAL
	playse SE_M_STRENGTH
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_RivalPushesYou
	waitmovement 0
	@ Row 6 runs through the Guide Gent's spot, if the player never took his tour: he gets out of
	@ SILVER's way
	setvar VAR_0x8005, 0
	goto_if_ne VAR_0x8004, 0, CherrygroveCity_EventScript_RivalLeaves
	goto_if_set FLAG_JOHTO_HIDE_GUIDE_GENT_IN_HIS_HOUSE, CherrygroveCity_EventScript_RivalLeaves
	setvar VAR_0x8005, 1
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GentStandsAside
	waitmovement 0
	goto CherrygroveCity_EventScript_RivalLeaves
	end

CherrygroveCity_EventScript_RivalLeaves::
	applymovement LOCALID_CHERRYGROVE_CITY_RIVAL, CherrygroveCity_Movement_RivalExits
	waitmovement 0
	call_if_eq VAR_0x8005, 1, CherrygroveCity_EventScript_GentStepsBack
	removeobject LOCALID_CHERRYGROVE_CITY_RIVAL
	setflag FLAG_JOHTO_HIDE_RIVAL_CHERRYGROVE_CITY
	special HealPlayerParty
	fadedefaultbgm
	releaseall
	end

CherrygroveCity_EventScript_RivalAppearNorth::
	setobjectxyperm LOCALID_CHERRYGROVE_CITY_RIVAL, 39, 6
	clearflag FLAG_JOHTO_HIDE_RIVAL_CHERRYGROVE_CITY
	addobject LOCALID_CHERRYGROVE_CITY_RIVAL
	applymovement LOCALID_CHERRYGROVE_CITY_RIVAL, CherrygroveCity_Movement_RivalWalksToYou
	waitmovement 0
	return

CherrygroveCity_EventScript_RivalAppearSouth::
	setobjectxyperm LOCALID_CHERRYGROVE_CITY_RIVAL, 39, 7
	clearflag FLAG_JOHTO_HIDE_RIVAL_CHERRYGROVE_CITY
	addobject LOCALID_CHERRYGROVE_CITY_RIVAL
	applymovement LOCALID_CHERRYGROVE_CITY_RIVAL, CherrygroveCity_Movement_RivalWalksToYou
	waitmovement 0
	return

CherrygroveCity_EventScript_BattleChikorita::
	trainerbattle_earlyrival TRAINER_JOHTO_RIVAL1_1_CHIKORITA, RIVAL_BATTLE_HEAL_AFTER, CherrygroveCity_RivalWin, CherrygroveCity_RivalLoss
	return

CherrygroveCity_EventScript_BattleCyndaquil::
	trainerbattle_earlyrival TRAINER_JOHTO_RIVAL1_1_CYNDAQUIL, RIVAL_BATTLE_HEAL_AFTER, CherrygroveCity_RivalWin, CherrygroveCity_RivalLoss
	return

CherrygroveCity_EventScript_BattleTotodile::
	trainerbattle_earlyrival TRAINER_JOHTO_RIVAL1_1_TOTODILE, RIVAL_BATTLE_HEAL_AFTER, CherrygroveCity_RivalWin, CherrygroveCity_RivalLoss
	return

CherrygroveCity_Movement_RivalWalksToYou:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

CherrygroveCity_Movement_RivalPushesYou:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	face_left
	step_end

CherrygroveCity_Movement_RivalExits:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

CherrygroveCity_Movement_GentStandsAside:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	face_up
	step_end

CherrygroveCity_Movement_GentStepsBack:
	walk_up
	face_down
	step_end

@ Crystal's "My name's ???" is "My name's SILVER" here: the name is fixed.
@ Project Ditto: NEW LINE for Sasha's review (the rival gives his name; Crystal prints ??? until the player names him)
CherrygroveCity_Text_RivalAfter:
	.string "…… …… ……\p"
	.string "My name's SILVER.\p"
	.string "I'm going to be the world's greatest\n"
	.string "POKéMON trainer.$"

CherrygroveCity_GuideGent::
	lock
	faceplayer
@ Project Ditto: NEW LINE for Sasha's review (Crystal calls the player a rookie)
	msgbox CherrygroveCity_Text_GGIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CherrygroveCity_EventScript_GGNo
	msgbox CherrygroveCity_Text_GGTour1, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_GSC_SHOW_ME_AROUND, FALSE
	@ He starts at (32, 6). The player takes his place and keeps one step behind; VAR_FACING is the
	@ side they talked from (there is a wall north of him).
	call_if_eq VAR_FACING, DIR_EAST, CherrygroveCity_EventScript_GGStartFromWest
	call_if_eq VAR_FACING, DIR_WEST, CherrygroveCity_EventScript_GGStartFromEast
	call_if_eq VAR_FACING, DIR_NORTH, CherrygroveCity_EventScript_GGStartFromSouth
	msgbox CherrygroveCity_Text_GGCenter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG2
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_GG2Player
	waitmovement 0
	msgbox CherrygroveCity_Text_GGMart, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG3
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_GG3Player
	waitmovement 0
	msgbox CherrygroveCity_Text_GGRoute30, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG4
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_GG4Player
	waitmovement 0
	msgbox CherrygroveCity_Text_GGSea, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG5
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_GG5Player
	waitmovement 0
	delay 30
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, Common_Movement_FaceLeft
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox CherrygroveCity_Text_GGGift, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE
	goto_if_eq VAR_RESULT, FALSE, CherrygroveCity_EventScript_GGGiftNoRoom
	setflag FLAG_JOHTO_A1_GOT_MAP_CARD
@ Project Ditto: NEW LINE for Sasha's review (Crystal's POKeGEAR/MAP CARD gift and farewell)
	msgbox CherrygroveCity_Text_GGFarewell, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	call CherrygroveCity_EventScript_GGGoesIn
	setflag FLAG_JOHTO_HIDE_GUIDE_GENT_IN_HIS_HOUSE
	clearflag FLAG_JOHTO_HIDE_GUIDE_GENT_VISIBLE_IN_CHERRYGROVE
	release
	end

@ He walks to his door, as in Crystal.
CherrygroveCity_EventScript_GGGoesIn::
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG6
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_CHERRYGROVE_CITY_GUIDE_GENT
	return

@ Bag and item PC both full: he goes in, and is back on the street to try again next time.
CherrygroveCity_EventScript_GGGiftNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	closemessage
	fadedefaultbgm
	call CherrygroveCity_EventScript_GGGoesIn
	clearflag FLAG_JOHTO_HIDE_GUIDE_GENT_IN_HIS_HOUSE
	release
	end

CherrygroveCity_EventScript_GGNo::
	msgbox CherrygroveCity_GGNo, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_EventScript_GGNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_EventScript_GGStartFromWest::
	@ the player is where Crystal's path goes first: he steps round below them
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG1Over
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_GG1PlayerWest
	waitmovement 0
	return

CherrygroveCity_EventScript_GGStartFromEast::
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG1
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_GG1PlayerEast
	waitmovement 0
	return

CherrygroveCity_EventScript_GGStartFromSouth::
	applymovement LOCALID_CHERRYGROVE_CITY_GUIDE_GENT, CherrygroveCity_Movement_GG1
	applymovement LOCALID_PLAYER, CherrygroveCity_Movement_GG1PlayerSouth
	waitmovement 0
	return

CherrygroveCity_Movement_GG1:
	walk_left
	walk_left
	walk_up
	walk_left
	face_up
	step_end

CherrygroveCity_Movement_GG1Over:
	walk_down
	walk_left
	walk_left
	walk_up
	walk_up
	walk_left
	face_up
	step_end

CherrygroveCity_Movement_GG1PlayerWest:
	delay_1
	walk_right
	walk_down
	walk_left
	walk_left
	walk_up
	walk_up
	face_up
	step_end

CherrygroveCity_Movement_GG1PlayerEast:
	delay_1
	walk_left
	walk_left
	walk_left
	walk_up
	face_up
	step_end

CherrygroveCity_Movement_GG1PlayerSouth:
	delay_1
	walk_up
	walk_left
	walk_left
	walk_up
	face_up
	step_end

CherrygroveCity_Movement_GG2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

CherrygroveCity_Movement_GG2Player:
	delay_1
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

CherrygroveCity_Movement_GG3:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

CherrygroveCity_Movement_GG3Player:
	delay_1
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	face_up
	step_end

CherrygroveCity_Movement_GG4:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	face_left
	step_end

CherrygroveCity_Movement_GG4Player:
	delay_1
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_left
	walk_left
	walk_left
	face_left
	step_end

CherrygroveCity_Movement_GG5:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

CherrygroveCity_Movement_GG5Player:
	delay_1
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	face_up
	step_end

CherrygroveCity_Movement_GG6:
	walk_up
	walk_up
	step_end

CherrygroveCity_CherrygroveTeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_MAP_CARD, CherrygroveCity_EventScript_TeacherHaveCard
@ Project Ditto: NEW LINE for Sasha's review (Crystal's line is about the POKeGEAR MAP)
	msgbox CherrygroveCity_Text_TeacherNoCard, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_EventScript_TeacherHaveCard::
	msgbox CherrygroveCity_TeacherHaveMapCard, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_CherrygroveYoungsterScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_MYSTERY_EGG, CherrygroveCity_EventScript_YoungsterAfter
	msgbox CherrygroveCity_YoungsterNoDex, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_EventScript_YoungsterAfter::
	msgbox CherrygroveCity_YoungsterHaveDex, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_MysticWaterGuy::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_MYSTIC_WATER, CherrygroveCity_EventScript_MysticAfter
	msgbox CherrygroveCity_MysticBefore, MSGBOX_DEFAULT
	checkitemspace ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, CherrygroveCity_EventScript_GGNoRoom
	giveitem ITEM_MYSTIC_WATER
	setflag FLAG_JOHTO_A1_GOT_MYSTIC_WATER
CherrygroveCity_EventScript_MysticAfter::
	msgbox CherrygroveCity_MysticAfter, MSGBOX_DEFAULT
	release
	end

CherrygroveCity_Text_GGIntro:
	.string "You've come a long way, haven't you?\n"
	.string "I can tell!\p"
	.string "JOHTO will still be new to you, though.\p"
	.string "If you'd like, I can show you around.$"

CherrygroveCity_Text_GGGift:
	.string "Here…\p"
	.string "It's my house! Thanks for your company.\p"
	.string "Let me give you a small gift.$"

CherrygroveCity_Text_GGFarewell:
	.string "I wish you luck on your journey!$"

CherrygroveCity_Text_TeacherNoCard:
	.string "Did you talk to the old man by the\n"
	.string "POKéMON CENTER?\p"
	.string "He gives a lovely tour of town.$"

CherrygroveCity_RivalSeen:
	.string "…… …… ……\p"
	.string "You got a POKéMON at the LAB.\p"
	.string "What a waste. A wimp like you.\p"
	.string "…… …… ……\p"
	.string "Don't you get what I'm saying?\p"
	.string "Well, I too, have a good POKéMON.\p"
	.string "I'll show you what I mean!$"

CherrygroveCity_RivalWin:
	.string "Humph. Are you happy you won?$"

CherrygroveCity_RivalLoss:
	.string "Humph. That was a waste of time.$"

CherrygroveCity_TeacherHaveMapCard:
	.string "When you're with POKéMON, going\n"
	.string "anywhere is fun.$"

CherrygroveCity_YoungsterNoDex:
	.string "MR.POKéMON's house is still farther up\n"
	.string "ahead.$"

CherrygroveCity_YoungsterHaveDex:
	.string "I battled the trainers on the road.\p"
	.string "My POKéMON lost. They're a mess! I must\n"
	.string "take them to a POKéMON CENTER.$"

CherrygroveCity_MysticBefore:
	.string "A POKéMON I caught had an item.\p"
	.string "I think it's MYSTIC WATER.\p"
	.string "I don't need it, so do you want it?$"

CherrygroveCity_MysticAfter:
	.string "Back to fishing for me, then.$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal's tour explains the basics to a beginner)
CherrygroveCity_Text_GGTour1:
	.string "OK, then! Follow me!$"

CherrygroveCity_Text_GGCenter:
	.string "This is our POKéMON CENTER. You've\n"
	.string "seen your share of these, I bet!\p"
	.string "There's a machine in there that keeps\n"
	.string "EGGS warm, too.$"

CherrygroveCity_Text_GGMart:
	.string "And that's the MART.\p"
	.string "ULTRA BALLS, REVIVES…\n"
	.string "They carry the good stuff.$"

CherrygroveCity_Text_GGRoute30:
	.string "ROUTE 30 is out this way.\p"
	.string "The youngsters there love a battle.\n"
	.string "Try not to be too hard on them!$"

CherrygroveCity_Text_GGSea:
	.string "This is the sea, as you can see.\p"
	.string "With a SUPER ROD, you might even hook\n"
	.string "a CORSOLA here by day.$"

CherrygroveCity_GGNo:
	.string "Oh… It's something I enjoy doing…\p"
	.string "Fine. Come see me when you like.$"

@ Crystal assigns this object's script at run time: it is shown only during cutscenes, when nothing can
@ be talked to (hidden otherwise), so there is no script of its own.
CherrygroveCity_ObjectEvent::
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygroveCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): CherrygroveCityNoop1Scene, SCENE_CHERRYGROVECITY_NOOP
@ Crystal scene script not ported (story state): CherrygroveCityNoop2Scene, SCENE_CHERRYGROVECITY_MEET_RIVAL
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, CherrygroveCityFlypointCallback
@ Crystal trigger not placed: (33, 6) SCENE_CHERRYGROVECITY_MEET_RIVAL -> CherrygroveRivalSceneNorth
@ Crystal trigger not placed: (33, 7) SCENE_CHERRYGROVECITY_MEET_RIVAL -> CherrygroveRivalSceneSouth

CherrygroveCity_MapScripts::
	.byte 0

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

CherrygroveCity_SignText:
	.string "CHERRYGROVE CITY\n"
	.string "The City of Cute, Fragrant Flowers$"

CherrygroveCity_GuideGentsHouseSignText:
	.string "GUIDE GENT'S HOUSE$"
@ END ditto:import_crystal_events
