
@ ---- Area 2 hand scripts (Project Ditto). Object numbers are Crystal's object order, which the importer keeps.
.set AzaleaTown_Obj_Rival, 10

@ Crystal's AzaleaTownGrampsScript: before and after the Slowpoke Well.
AzaleaTown_GrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED, AzaleaTown_GrampsScript_Cleared
	msgbox AzaleaTown_Text_AzaleaTownGrampsTextBefore, MSGBOX_DEFAULT
	release
	end

AzaleaTown_GrampsScript_Cleared::
	msgbox AzaleaTown_Text_AzaleaTownGrampsTextAfter, MSGBOX_DEFAULT
	release
	end

@ Crystal's AzaleaTownSlowpokeScript: two lines, then its cry.
AzaleaTown_SlowpokeScript::
	lock
	message AzaleaTown_Text_AzaleaTownSlowpokeText1
	waitmessage
	delay 60
	message AzaleaTown_Text_AzaleaTownSlowpokeText2
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	waitmessage
	waitmoncry
	waitbuttonpress
	closemessage
	release
	end

@ The rival object stands in for Crystal's run-time sprite swap; it is only moved by the scenes below.
AzaleaTown_ObjectEvent::
	end

@ Crystal's scene AzaleaTownRivalBattleScene1/2: SILVER meets the player at the west edge of town once the Well is
@ cleared. The trigger tiles are (5, 10) and (5, 11); the scene is VAR_JOHTO_A2_AZALEA_SCENE = 1.
AzaleaTown_EventScript_RivalTriggerUp::
	lockall
	setobjectxyperm AzaleaTown_Obj_Rival, 11, 11
	setvar VAR_TEMP_1, 0
	goto AzaleaTown_EventScript_Rival
	end

AzaleaTown_EventScript_RivalTriggerDown::
	lockall
	setobjectxyperm AzaleaTown_Obj_Rival, 11, 10
	setvar VAR_TEMP_1, 1
	goto AzaleaTown_EventScript_Rival
	end

AzaleaTown_EventScript_Rival::
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTown_Movement_PlayerShocked
	waitmovement 0
	delay 15
	clearflag FLAG_JOHTO_HIDE_RIVAL_AZALEA_TOWN
	addobject AzaleaTown_Obj_Rival
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	applymovement AzaleaTown_Obj_Rival, AzaleaTown_Movement_RivalApproach
	call_if_eq VAR_TEMP_1, 0, AzaleaTown_EventScript_RivalFaceUp
	call_if_eq VAR_TEMP_1, 1, AzaleaTown_EventScript_RivalFaceDown
	waitmovement 0
	msgbox AzaleaTown_Text_AzaleaTownRivalBeforeText, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LAST_TALKED, AzaleaTown_Obj_Rival
	@ SILVER holds the starter strong against the player's (as in Crystal): Totodile -> Chikorita, Chikorita -> Cyndaquil, else Totodile.
	call_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, AzaleaTown_EventScript_BattleChikorita
	call_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, AzaleaTown_EventScript_BattleCyndaquil
	call_if_ne VAR_JOHTO_STARTER, SPECIES_TOTODILE, AzaleaTown_EventScript_BattleTotodileIfCyndaquil
	playbgm MUS_GSC_RIVAL_AFTER, FALSE
	msgbox AzaleaTown_Text_AzaleaTownRivalAfterText, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTown_Movement_PlayerFaceLeft
	applymovement AzaleaTown_Obj_Rival, AzaleaTown_Movement_RivalExit
	waitmovement 0
	playse SE_EXIT
	removeobject AzaleaTown_Obj_Rival
	setflag FLAG_JOHTO_HIDE_RIVAL_AZALEA_TOWN
	setvar VAR_JOHTO_A2_AZALEA_SCENE, 2
	waitse
	fadedefaultbgm
	releaseall
	end

AzaleaTown_EventScript_RivalFaceUp::
	applymovement AzaleaTown_Obj_Rival, AzaleaTown_Movement_RivalFaceUp
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTown_Movement_PlayerFaceDown
	return

AzaleaTown_EventScript_RivalFaceDown::
	applymovement AzaleaTown_Obj_Rival, AzaleaTown_Movement_RivalFaceDown
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTown_Movement_PlayerFaceUp
	return

AzaleaTown_EventScript_BattleChikorita::
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_2_CHIKORITA, AzaleaTown_Text_AzaleaTownRivalWinText
	return

AzaleaTown_EventScript_BattleCyndaquil::
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_2_CYNDAQUIL, AzaleaTown_Text_AzaleaTownRivalWinText
	return

AzaleaTown_EventScript_BattleTotodile::
	trainerbattle_no_intro TRAINER_JOHTO_RIVAL1_2_TOTODILE, AzaleaTown_Text_AzaleaTownRivalWinText
	return

AzaleaTown_EventScript_BattleTotodileIfCyndaquil::
	call_if_ne VAR_JOHTO_STARTER, SPECIES_CHIKORITA, AzaleaTown_EventScript_BattleTotodile
	return

AzaleaTown_Movement_PlayerShocked:
	face_right
	emote_exclamation_mark
	step_end

AzaleaTown_Movement_RivalApproach:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

AzaleaTown_Movement_RivalFaceUp:
	face_up
	step_end

AzaleaTown_Movement_RivalFaceDown:
	face_down
	step_end

AzaleaTown_Movement_PlayerFaceDown:
	face_down
	step_end

AzaleaTown_Movement_PlayerFaceUp:
	face_up
	step_end

AzaleaTown_Movement_PlayerFaceLeft:
	face_left
	step_end

AzaleaTown_Movement_RivalExit:
	walk_left
	walk_left
	walk_left
	step_end

AzaleaTown_Text_AzaleaTownRivalBeforeText:
	.string "…Tell me something.\p"
	.string "Is it true that TEAM ROCKET has\n"
	.string "returned?\p"
	.string "What? You beat them? Hah! Quit lying.\p"
	.string "You're not joking? Then let's see how\n"
	.string "good you are.$"

AzaleaTown_Text_AzaleaTownRivalWinText:
	.string "… Humph! Useless POKéMON!\p"
	.string "Listen, you. You only won because my\n"
	.string "POKéMON were weak.$"

AzaleaTown_Text_AzaleaTownRivalAfterText:
	.string "I hate the weak.\p"
	.string "POKéMON, trainers. It doesn't matter\n"
	.string "who or what.\p"
	.string "I'm going to be strong and wipe out the\n"
	.string "weak.\p"
	.string "That goes for TEAM ROCKET too.\p"
	.string "They act big and tough in a group.\p"
	.string "But get them alone, and they're weak.\p"
	.string "I hate them all.\p"
	.string "You stay out of my way. A weakling like\n"
	.string "you is only a distraction.$"

AzaleaTown_Text_AzaleaTownRivalLossText:
	.string "…Humph! I knew you were lying.$"

AzaleaTown_Text_AzaleaTownGrampsTextBefore:
	.string "The SLOWPOKE have disappeared from\n"
	.string "town…\p"
	.string "I heard their TAILS are being sold\n"
	.string "somewhere.$"

AzaleaTown_Text_AzaleaTownGrampsTextAfter:
	.string "The SLOWPOKE have returned.\p"
	.string "Knowing them, they could've just been\n"
	.string "goofing off somewhere.$"

AzaleaTown_Text_AzaleaTownSlowpokeText1:
	.string "SLOWPOKE: …\p"
	.string "…… …… ……$"

AzaleaTown_Text_AzaleaTownSlowpokeText2:
	.string "…… ……Yawn?$"

@ ---- Area 9: KURT brings the GS BALL back (Crystal's AzaleaTownCelebiScene). The trigger is below his door;
@ stepping out of the door does not fire triggers here, so arriving at the door starts it too.
.set AzaleaTown_Obj_Kurt, 12

AzaleaTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, AzaleaTown_OnFrame
	.byte 0

AzaleaTown_OnTransition:
	goto_if_ne VAR_JOHTO_CELEBI_CHAIN, 3, AzaleaTown_OnTransition_Done
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_TEMP_2, 9, AzaleaTown_OnTransition_Done
	goto_if_ne VAR_TEMP_3, 5, AzaleaTown_OnTransition_Done
	setvar VAR_TEMP_1, 1
AzaleaTown_OnTransition_Done:
	end

AzaleaTown_OnFrame:
	map_script_2 VAR_TEMP_1, 1, AzaleaTown_KurtReturnsFromDoor
	.2byte 0

AzaleaTown_KurtReturnsFromDoor:
	setvar VAR_TEMP_1, 0
	goto AzaleaTown_KurtReturns
	end

AzaleaTown_KurtReturns::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, AzaleaTown_Movement_ToKurt
	waitmovement 0
	goto AzaleaTown_KurtReturnsTalk
	end

AzaleaTown_KurtReturnsTalk::
	msgbox AzaleaTown_Text_KurtRestless, MSGBOX_DEFAULT
	applymovement AzaleaTown_Obj_Kurt, Common_Movement_FaceRight
	waitmovement 0
	msgbox AzaleaTown_Text_KurtHereItIs, MSGBOX_DEFAULT
	msgbox AzaleaTown_Text_KurtGoSee, MSGBOX_DEFAULT
	checkitemspace ITEM_GS_BALL
	goto_if_eq VAR_RESULT, FALSE, AzaleaTown_KurtReturnsNoRoom
	giveitem ITEM_GS_BALL
	setvar VAR_JOHTO_CELEBI_CHAIN, 4
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_LASS
	setflag FLAG_JOHTO_HIDE_ROUTE_34_ILEX_FOREST_GATE_LASS
	applymovement AzaleaTown_Obj_Kurt, Common_Movement_FaceLeft
	waitmovement 0
	releaseall
	end

AzaleaTown_KurtReturnsNoRoom::
	msgbox AzaleaTown_Text_KurtNoRoom, MSGBOX_DEFAULT
	releaseall
	end

@ While he stands outside, KURT still gives the BALL back if it is owed, and still makes BALLS.
AzaleaTown_KurtScript::
	lock
	faceplayer
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 3, AzaleaTown_KurtReturnsTalk
	msgbox AzaleaTown_Text_KurtGoSee, MSGBOX_DEFAULT
	applymovement AzaleaTown_Obj_Kurt, Common_Movement_FaceLeft
	waitmovement 0
	setvar VAR_0x8004, 0
	goto KurtsHouse_Kurt1_Offer_Red
	end

AzaleaTown_Movement_ToKurt:
	walk_left
	walk_left
	walk_up
	face_left
	step_end

AzaleaTown_Text_KurtRestless:
	.string "ILEX FOREST is restless!\p"
	.string "What is going on?$"

AzaleaTown_Text_KurtHereItIs:
	.string "{PLAYER}, here's your GS BALL back!$"

AzaleaTown_Text_KurtGoSee:
	.string "Could you go see why ILEX FOREST is so\n"
	.string "restless?$"

@ Project Ditto: NEW LINE for Sasha's review
AzaleaTown_Text_KurtNoRoom:
	.string "KURT: Your BAG is full.\n"
	.string "Make some room, and I'll hand it over.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaTown, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): AzaleaTownNoop1Scene, SCENE_AZALEATOWN_NOOP
@ Crystal scene script not ported (story state): AzaleaTownNoop2Scene, SCENE_AZALEATOWN_RIVAL_BATTLE
@ Crystal scene script not ported (story state): AzaleaTownNoop3Scene, SCENE_AZALEATOWN_KURT_RETURNS_GS_BALL
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, AzaleaTownFlypointCallback
@ Crystal trigger not placed: (5, 10) SCENE_AZALEATOWN_RIVAL_BATTLE -> AzaleaTownRivalBattleScene1
@ Crystal trigger not placed: (5, 11) SCENE_AZALEATOWN_RIVAL_BATTLE -> AzaleaTownRivalBattleScene2
@ Crystal trigger not placed: (9, 6) SCENE_AZALEATOWN_KURT_RETURNS_GS_BALL -> AzaleaTownCelebiScene

AzaleaTown_Rocket1Script::
	msgbox AzaleaTown_Rocket1Text, MSGBOX_NPC
	end

AzaleaTown_TeacherScript::
	msgbox AzaleaTown_TeacherText, MSGBOX_NPC
	end

AzaleaTown_YoungsterScript::
	msgbox AzaleaTown_YoungsterText, MSGBOX_NPC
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

AzaleaTown_Rocket2Script::
	msgbox AzaleaTown_Rocket2Text, MSGBOX_NPC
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

AzaleaTown_Rocket2Text:
	.string "Do you know about SLOWPOKETAIL? I\n"
	.string "heard it's tasty!\p"
	.string "Aren't you glad I told you that?$"

AzaleaTown_SignText:
	.string "AZALEA TOWN\n"
	.string "Where People and\p"
	.string "POKéMON Live in Happy Harmony$"

AzaleaTown_KurtsHouseSignText:
	.string "KURT'S HOUSE$"

AzaleaTown_AzaleaGymSignText:
	.string "AZALEA TOWN\n"
	.string "POKéMON GYM\l"
	.string "LEADER: BUGSY\p"
	.string "The Walking Bug POKéMON Encyclopedia$"

AzaleaTown_SlowpokeWellSignText:
	.string "SLOWPOKE WELL\p"
	.string "Also known as the RAINMAKER WELL.\p"
	.string "Locals believe that a SLOWPOKE's yawn\n"
	.string "summons rain.\p"
	.string "Records show that a SLOWPOKE's yawn\n"
	.string "ended a drought 400 years ago.$"

AzaleaTown_CharcoalKilnSignText:
	.string "CHARCOAL KILN$"

AzaleaTown_IlexForestSignText:
	.string "ILEX FOREST\p"
	.string "Enter through the gate.$"
@ END ditto:import_crystal_events
