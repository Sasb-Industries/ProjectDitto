@ Project Ditto: Olivine City, hand-scripted from Crystal (johto_scripting.md, area 5).
@ The rival (SILVER) scene: stepping on (13,12) or (13,13) while VAR_JOHTO_OLIVINE_RIVAL_SCENE is 0 plays
@ Crystal's scene (he leaves the gym door, talks, walks off; no battle). It plays once.
@ The standing youngster only has Crystal's POKéDEX line (the POKéGEAR line is dropped with the Pokégear).

OlivineCity_RivalSceneTop::
	lockall
	setvar VAR_TEMP_1, 0
	goto OlivineCity_RivalScene
	end

OlivineCity_RivalSceneBottom::
	lockall
	setvar VAR_TEMP_1, 1
	goto OlivineCity_RivalScene
	end

OlivineCity_RivalScene::
	applymovement LOCALID_PLAYER, OlivineCity_Movement_PlayerFaceLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 0
	delay 15
	playse SE_DOOR
	clearflag FLAG_JOHTO_HIDE_RIVAL_OLIVINE_CITY
	addobject LOCALID_OLIVINE_CITY_RIVAL
	waitse
	call_if_eq VAR_TEMP_1, 0, OlivineCity_RivalApproachesTop
	call_if_eq VAR_TEMP_1, 1, OlivineCity_RivalApproachesBottom
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	msgbox OlivineCity_Text_RivalScene, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 0, OlivineCity_RivalLeavesTop
	call_if_eq VAR_TEMP_1, 1, OlivineCity_RivalLeavesBottom
	setflag FLAG_JOHTO_HIDE_RIVAL_OLIVINE_CITY
	removeobject LOCALID_OLIVINE_CITY_RIVAL
	setvar VAR_JOHTO_OLIVINE_RIVAL_SCENE, 1
	fadedefaultbgm
	releaseall
	end

OlivineCity_RivalApproachesTop::
	applymovement LOCALID_OLIVINE_CITY_RIVAL, OlivineCity_Movement_RivalApproachesTop
	waitmovement 0
	return

OlivineCity_RivalApproachesBottom::
	applymovement LOCALID_OLIVINE_CITY_RIVAL, OlivineCity_Movement_RivalApproachesBottom
	waitmovement 0
	return

OlivineCity_RivalLeavesTop::
	applymovement LOCALID_PLAYER, OlivineCity_Movement_PlayerStepsAsideTop
	waitmovement 0
	applymovement LOCALID_OLIVINE_CITY_RIVAL, OlivineCity_Movement_RivalLeavesTop
	waitmovement 0
	return

OlivineCity_RivalLeavesBottom::
	applymovement LOCALID_PLAYER, OlivineCity_Movement_PlayerStepsAsideBottom
	waitmovement 0
	applymovement LOCALID_OLIVINE_CITY_RIVAL, OlivineCity_Movement_RivalLeaves
	waitmovement 0
	return

OlivineCity_Movement_PlayerFaceLeft:
	face_left
	step_end

OlivineCity_Movement_RivalApproachesTop:
	walk_down
	walk_right
	walk_right
	face_right
	step_end

OlivineCity_Movement_RivalApproachesBottom:
	walk_down
	walk_down
	walk_right
	walk_right
	face_right
	step_end

OlivineCity_Movement_PlayerStepsAsideTop:
	walk_down
	face_right
	step_end

OlivineCity_Movement_PlayerStepsAsideBottom:
	walk_up
	face_right
	step_end

OlivineCity_Movement_RivalLeavesTop:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OlivineCity_Movement_RivalLeaves:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ The rival object has no script of its own (Crystal's ObjectEvent).
OlivineCity_ObjectEvent::
	end

OlivineCity_StandingYoungsterScript::
	msgbox OlivineCity_Text_YoungsterPokedex, MSGBOX_NPC
	end

OlivineCity_Text_RivalScene:
	.string "…\p"
	.string "You again?\p"
	.string "There's no need to panic. I don't bother\n"
	.string "with wimps like you.\p"
	.string "Speaking of weaklings, the city's GYM\n"
	.string "LEADER isn't here.\p"
	.string "Supposedly taking care of a sick\n"
	.string "POKéMON at the LIGHTHOUSE.\p"
	.string "Humph! Boo-hoo! Just let sick POKéMON\n"
	.string "go!\p"
	.string "A POKéMON that can't battle is\n"
	.string "worthless!\p"
	.string "Why don't you go train at the\n"
	.string "LIGHTHOUSE?\p"
	.string "Who knows. It may make you a bit less\n"
	.string "weak!$"

OlivineCity_Text_YoungsterPokedex:
	.string "Wow, you have a POKéDEX!\p"
	.string "That is just so awesome.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): OlivineCityNoop1Scene, SCENE_OLIVINECITY_RIVAL_ENCOUNTER
@ Crystal scene script not ported (story state): OlivineCityNoop2Scene, SCENE_OLIVINECITY_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, OlivineCityFlypointCallback
@ Crystal trigger not placed: (13, 12) SCENE_OLIVINECITY_RIVAL_ENCOUNTER -> OlivineCityRivalSceneTop
@ Crystal trigger not placed: (13, 13) SCENE_OLIVINECITY_RIVAL_ENCOUNTER -> OlivineCityRivalSceneBottom

OlivineCity_MapScripts::
	.byte 0

OlivineCity_Sailor1Script::
	msgbox OlivineCity_Sailor1Text, MSGBOX_NPC
	end

OlivineCity_Sailor2Script::
	msgbox OlivineCity_Sailor2Text, MSGBOX_NPC
	end

OlivineCity_Sign::
	msgbox OlivineCity_SignText, MSGBOX_SIGN
	end

OlivineCity_PortSign::
	msgbox OlivineCity_PortSignText, MSGBOX_SIGN
	end

OlivineCity_OlivineGymSign::
	msgbox OlivineCity_OlivineGymSignText, MSGBOX_SIGN
	end

OlivineCity_OlivineLighthouseSign::
	msgbox OlivineCity_OlivineLighthouseSignText, MSGBOX_SIGN
	end

OlivineCity_BattleTowerSign::
	msgbox OlivineCity_BattleTowerSignText, MSGBOX_SIGN
	end

OlivineCity_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

OlivineCity_MartSign::
	goto DittoJohto_EventScript_MartSign

OlivineCity_Sailor1Text:
	.string "Dark roads are dangerous at night.\p"
	.string "But in the pitch-black of night, the sea\n"
	.string "is even more treacherous!\p"
	.string "Without the beacon of the LIGHTHOUSE\n"
	.string "to guide it, no ship can sail.$"

OlivineCity_Sailor2Text:
	.string "The sea is sweet!\p"
	.string "Sunsets on the sea are marvelous!\p"
	.string "Sing with me! Yo-ho! Blow the man down!…$"

OlivineCity_SignText:
	.string "OLIVINE CITY\n"
	.string "The Port Closest to Foreign Lands$"

OlivineCity_PortSignText:
	.string "OLIVINE PORT FAST SHIP PIER$"

OlivineCity_OlivineGymSignText:
	.string "OLIVINE CITY POKéMON GYM LEADER:\n"
	.string "JASMINE The Steel-Clad Defense Girl$"

OlivineCity_OlivineLighthouseSignText:
	.string "OLIVINE LIGHTHOUSE Also known as the\n"
	.string "GLITTER LIGHTHOUSE$"

OlivineCity_BattleTowerSignText:
	.string "BATTLE TOWER AHEAD Opening Now!$"
@ END ditto:import_crystal_events
