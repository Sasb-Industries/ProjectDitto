@ Project Ditto: Cianwood City, hand-scripted from Crystal (johto_scripting.md, area 5).
@ Suicune and Eusine (scene at (11,16)), then Eusine's real battle. The scene is armed
@ (VAR_JOHTO_CIANWOOD_SCENE 1) when the beasts have been released at the Burned Tower, or by Route 36's
@ Suicune scene; this map arms it itself on arrival once FLAG_JOHTO_STORY_BEASTS_RELEASED is set.
@ Chuck's wife's Fly HM is a substitute (the player already has Fly).

CianwoodCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodCity_OnTransition
	.byte 0

CianwoodCity_OnTransition:
	setflag FLAG_JOHTO_HIDE_EUSINE_IN_BURNED_TOWER
	goto_if_ne VAR_JOHTO_CIANWOOD_SCENE, 0, CianwoodCity_OnTransitionArmed
	goto_if_unset FLAG_JOHTO_STORY_BEASTS_RELEASED, CianwoodCity_OnTransitionDone
	setvar VAR_JOHTO_CIANWOOD_SCENE, 1
CianwoodCity_OnTransitionArmed::
	goto_if_ne VAR_JOHTO_CIANWOOD_SCENE, 1, CianwoodCity_OnTransitionDone
	clearflag FLAG_JOHTO_HIDE_SAW_SUICUNE_AT_CIANWOOD_CITY
CianwoodCity_OnTransitionDone::
	end

CianwoodCity_SuicuneAndEusine::
	lockall
	applymovement LOCALID_PLAYER, CianwoodCity_Movement_PlayerFaceUp
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 15
	playse SE_WARP_OUT
	applymovement LOCALID_CIANWOOD_CITY_SUICUNE, CianwoodCity_Movement_SuicuneApproach
	waitmovement 0
	applymovement LOCALID_PLAYER, CianwoodCity_Movement_PlayerFaceDown
	waitmovement 0
	delay 15
	playse SE_WARP_OUT
	applymovement LOCALID_CIANWOOD_CITY_SUICUNE, CianwoodCity_Movement_SuicuneDepart
	waitmovement 0
	setflag FLAG_JOHTO_HIDE_SAW_SUICUNE_AT_CIANWOOD_CITY
	removeobject LOCALID_CIANWOOD_CITY_SUICUNE
	delay 10
	setvar VAR_JOHTO_CIANWOOD_SCENE, 2
	@ the chase moves on to Route 42 (area 6): Suicune is there now, as in Crystal
	clearflag FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_42
	goto_if_ge VAR_JOHTO_SUICUNE_CHASE, 2, CianwoodCity_ChaseStepKept
	setvar VAR_JOHTO_SUICUNE_CHASE, 2
CianwoodCity_ChaseStepKept::
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_EUSINE, CianwoodCity_SceneDone
	setflag FLAG_JOHTO_STORY_FOUGHT_EUSINE
	playbgm MUS_GSC_MYSTICALMAN_ENCOUNTER, FALSE
	clearflag FLAG_JOHTO_HIDE_CIANWOOD_CITY_EUSINE
	addobject LOCALID_CIANWOOD_CITY_EUSINE
	applymovement LOCALID_CIANWOOD_CITY_EUSINE, CianwoodCity_Movement_EusineApproach
	waitmovement 0
	msgbox CianwoodCity_Text_EusineSuicune, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_MYSTICALMAN_EUSINE, CianwoodCity_Text_EusineBeaten
	playbgm MUS_GSC_MYSTICALMAN_ENCOUNTER, FALSE
	msgbox CianwoodCity_Text_EusineAfter, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CIANWOOD_CITY_EUSINE, CianwoodCity_Movement_EusineDepart
	waitmovement 0
	setflag FLAG_JOHTO_HIDE_CIANWOOD_CITY_EUSINE
	removeobject LOCALID_CIANWOOD_CITY_EUSINE
	delay 20
	fadedefaultbgm
CianwoodCity_SceneDone::
	releaseall
	end

@ Eusine and Suicune are scene objects with no script of their own (Crystal's ObjectEvent).
CianwoodCity_ObjectEvent::
	end

CianwoodCity_ChucksWife::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_FLY_SUBSTITUTE, CianwoodCity_WifeGotGift
	msgbox CianwoodCity_Text_WifeEasierToFly, MSGBOX_DEFAULT
	goto_if_set FLAG_BADGE_JOHTO_5_GET, CianwoodCity_WifeBeatChuck
	msgbox CianwoodCity_Text_WifeBeatChuck, MSGBOX_DEFAULT
	release
	end

CianwoodCity_WifeBeatChuck::
	@ Project Ditto: NEW LINE for Sasha's review (Crystal gives HM02 Fly; the player already has Fly, so she gives a held item)
	msgbox CianwoodCity_Text_WifeGiveGift, MSGBOX_DEFAULT
	checkitemspace ITEM_SCOPE_LENS
	goto_if_eq VAR_RESULT, FALSE, CianwoodCity_WifeNoRoom
	giveitem ITEM_SCOPE_LENS
	setflag FLAG_JOHTO_STORY_GOT_FLY_SUBSTITUTE
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox CianwoodCity_Text_WifeGiftExplained, MSGBOX_DEFAULT
CianwoodCity_WifeGotGift::
	msgbox CianwoodCity_Text_WifeChubby, MSGBOX_DEFAULT
	release
	end

CianwoodCity_WifeNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

CianwoodCity_Movement_PlayerFaceUp:
	face_up
	step_end

CianwoodCity_Movement_PlayerFaceDown:
	face_down
	step_end

@ Crystal's fast_jump_step: Suicune leaps down past the player and away over the sea, two tiles a bound
CianwoodCity_Movement_SuicuneApproach:
	jump_2_down
	jump_2_down
	jump_2_right
	step_end

CianwoodCity_Movement_SuicuneDepart:
	jump_2_right
	jump_2_up
	jump_2_right
	jump_2_right
	step_end

CianwoodCity_Movement_EusineApproach:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

CianwoodCity_Movement_EusineDepart:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ Project Ditto: NEW LINE for Sasha's review (Chuck's wife's gift instead of HM Fly)
CianwoodCity_Text_WifeGiveGift:
	.string "That's CIANWOOD's GYM BADGE!\p"
	.string "Then you should take this.$"

@ Project Ditto: NEW LINE for Sasha's review (Chuck's wife's gift instead of HM Fly)
CianwoodCity_Text_WifeGiftExplained:
	.string "It's a SCOPE LENS.\p"
	.string "Hold it, and your POKéMON will spot\n"
	.string "weak points.$"

CianwoodCity_Text_EusineSuicune:
	.string "EUSINE: Yo, {PLAYER}.\p"
	.string "Wasn't that SUICUNE just now?\p"
	.string "I only caught a quick glimpse, but I\n"
	.string "thought I saw SUICUNE running on the\l"
	.string "waves.\p"
	.string "SUICUNE is beautiful and grand.\p"
	.string "And it races through towns and roads at\n"
	.string "simply awesome speeds.\p"
	.string "It's wonderful…\p"
	.string "I want to see SUICUNE up close…\p"
	.string "I've decided.\p"
	.string "I'll battle you as a trainer to earn\n"
	.string "SUICUNE's respect!\p"
	.string "Come on, {PLAYER}. Let's battle now!$"

CianwoodCity_Text_EusineBeaten:
	.string "I hate to admit it, but you win.$"

CianwoodCity_Text_EusineAfter:
	.string "You're amazing, {PLAYER}!\p"
	.string "No wonder POKéMON gravitate to you.\p"
	.string "I get it now.\p"
	.string "I'm going to keep searching for\n"
	.string "SUICUNE.\p"
	.string "I'm sure we'll see each other again.\p"
	.string "See you around!$"

@ Project Ditto: NEW LINE for Sasha's review
CianwoodCity_Text_WifeEasierToFly:
	.string "You crossed the sea to get here?\p"
	.string "That takes real toughness. Almost as\n"
	.string "tough as my husband!$"

@ Project Ditto: NEW LINE for Sasha's review
CianwoodCity_Text_WifeBeatChuck:
	.string "If you beat the GYM LEADER here, come\n"
	.string "see me.\p"
	.string "I'll have a nice gift for you.$"

CianwoodCity_Text_WifeChubby:
	.string "My husband lost to you, so he needs to\n"
	.string "train harder.\p"
	.string "That's good, since he was getting a\n"
	.string "little chubby.$"

@ Project Ditto: NEW LINE for Sasha's review
CianwoodCity_YoungsterText:
	.string "The waves out there are huge. Did you\n"
	.string "really SURF all the way here? Wow!$"

@ Project Ditto: NEW LINE for Sasha's review (hidden REVIVE and MAX ETHER under the rocks)
CianwoodCity_PokefanMText:
	.string "The boulders north of town might be\n"
	.string "hiding something.\p"
	.string "I dropped a thing or two there once\n"
	.string "and never found it.$"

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

CianwoodCity_LassText:
	.string "CHUCK, the GYM LEADER, spars with his\n"
	.string "fighting POKéMON.$"

CianwoodCity_SignText:
	.string "CIANWOOD CITY\p"
	.string "A Port Surrounded by Rough Seas$"

CianwoodCity_CianwoodGymSignText:
	.string "CIANWOOD CITY\n"
	.string "POKéMON GYM\p"
	.string "LEADER: CHUCK\p"
	.string "His Roaring Fists Do the Talking$"

CianwoodCity_CianwoodPharmacySignText:
	.string "500 Years of Tradition CIANWOOD CITY\n"
	.string "PHARMACY We Await Your Medicinal\l"
	.string "Queries$"

CianwoodCity_CianwoodPhotoStudioSignText:
	.string "CIANWOOD CITY\n"
	.string "PHOTO STUDIO\p"
	.string "Take a Snapshot as a Keepsake!$"

CianwoodCity_CianwoodPokeSeerSignText:
	.string "THE POKé SEER\n"
	.string "AHEAD$"
@ END ditto:import_crystal_events
