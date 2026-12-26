@ Project Ditto: the parcel scene, hand-scripted from FireRed (kanto_scripting.md, area 1).
@ It plays once the rival has been beaten in Oak's lab (VAR_KANTO_OAKS_LAB_SCENE 4).
ViridianCity_Mart_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ViridianCity_Mart_OnFrame
	.byte 0

ViridianCity_Mart_OnFrame::
	map_script_2 VAR_KANTO_OAKS_LAB_SCENE, 4, ViridianCity_Mart_EventScript_ParcelScene
	.2byte 0

ViridianCity_Mart_EventScript_ParcelScene::
	lockall
	applymovement LOCALID_VIRIDIAN_MART_CLERK, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox ViridianCity_Mart_Text_YouCameFromPallet
	closemessage
	applymovement LOCALID_VIRIDIAN_MART_CLERK, ViridianCity_Mart_Movement_FacePlayer
	applymovement LOCALID_PLAYER, ViridianCity_Mart_Movement_ApproachCounter
	waitmovement 0
	msgbox ViridianCity_Mart_Text_TakeThisToProfOak
	setvar VAR_KANTO_OAKS_LAB_SCENE, 5
	giveitem ITEM_OAKS_PARCEL
	releaseall
	end

ViridianCity_Mart_Movement_ApproachCounter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_left
	step_end

ViridianCity_Mart_Movement_FacePlayer:
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

ViridianCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	goto_if_eq VAR_KANTO_OAKS_LAB_SCENE, 5, ViridianCity_Mart_EventScript_SayHiToOak
	message gText_HowMayIServeYou
	waitmessage
	pokemart ViridianCity_Mart_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

ViridianCity_Mart_EventScript_SayHiToOak::
	msgbox ViridianCity_Mart_Text_SayHiToOakForMe
	release
	end

	.align 2
ViridianCity_Mart_Items:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POKE_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_SUPER_REPEL
	pokemartlistend

ViridianCity_Mart_Text_YouCameFromPallet:
	.string "Hey!\n"
	.string "You came from PALLET TOWN?$"

ViridianCity_Mart_Text_TakeThisToProfOak:
	.string "You know PROF. OAK, right?\p"
	.string "His order came in.\n"
	.string "Can I get you to take it to him?$"

ViridianCity_Mart_Text_SayHiToOakForMe:
	.string "Okay, thanks! Please say hi to\n"
	.string "PROF. OAK for me, too.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ViridianCity_Mart, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD ViridianCity_Mart_OnLoad; MAP_SCRIPT_ON_FRAME_TABLE ViridianCity_Mart_OnFrame

ViridianCity_Mart_EventScript_Youngster::
	msgbox ViridianCity_Mart_Text_GotToBuySomePotions, MSGBOX_NPC
	end

ViridianCity_Mart_EventScript_Woman::
	msgbox ViridianCity_Mart_Text_ShopDoesGoodBusinessInAntidotes, MSGBOX_NPC
	end

ViridianCity_Mart_Text_GotToBuySomePotions:
	.string "I've got to buy some POTIONS.\p"
	.string "You never know when your POKéMON\n"
	.string "will need quick healing.$"

ViridianCity_Mart_Text_ShopDoesGoodBusinessInAntidotes:
	.string "This shop does good business in\n"
	.string "ANTIDOTES, I've heard.$"
@ END ditto:import_frlg_events
