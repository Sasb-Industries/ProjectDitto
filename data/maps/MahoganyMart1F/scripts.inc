
@ Hand scripts (Project Ditto, Johto area 6). Crystal's MahoganyMart1F.asm. Local ids are
@ object order: 1 pharmacist, 2 black belt, 3 Lance, 4 Dragonite, 5 granny.
MahoganyMart1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MahoganyMart1F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MahoganyMart1F_OnFrame
	.byte 0

MahoganyMart1F_OnLoad::
	goto_if_set FLAG_JOHTO_A6_STAIRS_UNCOVERED, MahoganyMart1F_OnLoadStairs
	end

MahoganyMart1F_OnLoadStairs::
	call MahoganyMart1F_ShowStairs
	end

MahoganyMart1F_ShowStairs::
	setmetatile 6, 2, METATILE_Johto_TradShops_STAIR_SIDE, FALSE
	setmetatile 7, 2, METATILE_Johto_TradShops_STAIRWELL, TRUE
	setmetatile 6, 3, METATILE_Johto_TradShops_TATAMI_RIGHT, FALSE
	setmetatile 7, 3, METATILE_Johto_TradShops_STAIRS, FALSE
	return

MahoganyMart1F_OnFrame:
	map_script_2 VAR_JOHTO_A6_MART_SCENE, 1, MahoganyMart1F_LanceUncoversStairsScene
	.2byte 0

MahoganyMart1F_PharmacistScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A6_LANCE_AGREED, MahoganyMart1F_PharmacistLanceEntered
	message gText_HowMayIServeYou
	waitmessage
	pokemart MahoganyMart1F_Items_Mahogany1
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

MahoganyMart1F_PharmacistLanceEntered::
	msgbox MahoganyMart1F_Text_PharmacistTextLanceEntered, MSGBOX_DEFAULT
	release
	end

MahoganyMart1F_BlackBeltScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A6_LANCE_AGREED, MahoganyMart1F_BlackBeltLanceEntered
	msgbox MahoganyMart1F_Text_BlackBeltText, MSGBOX_DEFAULT
	release
	end

MahoganyMart1F_BlackBeltLanceEntered::
	msgbox MahoganyMart1F_Text_BlackBeltTextLanceEntered, MSGBOX_DEFAULT
	release
	end

@ Crystal's MART_MAHOGANY_1 (Tiny Mushroom, Poke Ball, Potion; Slowpoke Tail does not exist here), with balls
@ and potions fit for the levels here (design.md, "Marts").
	.align 2
MahoganyMart1F_Items_Mahogany1:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_TINY_MUSHROOM
	pokemartlistend

@ Lance has come in from the Lake of Rage (the hide flag was cleared there), and shows the player
@ the stairs the Rockets' fake pharmacist and black belt were guarding.
MahoganyMart1F_LanceUncoversStairsScene::
	lockall
	delay 15
	msgbox MahoganyMart1F_Text_LanceDragoniteHyperBeamText, MSGBOX_DEFAULT
	closemessage
	delay 15
	playse SE_M_STRENGTH
	applymovement 4, MahoganyMart1F_Movement_DragoniteTackle
	waitmovement 0
	applymovement 2, MahoganyMart1F_Movement_BlackBeltKnockedBack
	waitmovement 0
	delay 15
	removeobject 4
	delay 15
	applymovement 3, MahoganyMart1F_Movement_LanceApproachPlayer
	waitmovement 3
	msgbox MahoganyMart1F_Text_LanceRadioText, MSGBOX_DEFAULT
	closemessage
	@ Crystal's follow: the player walks behind him, a frame later so each tile is free
	applymovement 3, MahoganyMart1F_Movement_LanceApproachPharmacist
	applymovement OBJ_EVENT_ID_PLAYER, MahoganyMart1F_Movement_PlayerFollowsToPharmacist
	waitmovement 0
	applymovement 1, MahoganyMart1F_Movement_PharmacistShovedAside
	waitmovement 0
	applymovement 3, MahoganyMart1F_Movement_LanceApproachHiddenStairs
	applymovement OBJ_EVENT_ID_PLAYER, MahoganyMart1F_Movement_PlayerFollowsToStairs
	waitmovement 0
	msgbox MahoganyMart1F_Text_LanceStairsText, MSGBOX_DEFAULT
	closemessage
	applymovement 1, Common_Movement_ExclamationMark
	playse SE_PIN
	call MahoganyMart1F_ShowStairs
	special DrawWholeMapView
	waitmovement 1
	setflag FLAG_JOHTO_A6_STAIRS_UNCOVERED
	applymovement 3, Common_Movement_FaceLeft
	waitmovement 3
	msgbox MahoganyMart1F_Text_LanceSplitUpText, MSGBOX_DEFAULT
	closemessage
	applymovement 3, MahoganyMart1F_Movement_LanceGoDownStairs
	waitmovement 3
	playse SE_EXIT
	removeobject 3
	setflag FLAG_JOHTO_HIDE_MAHOGANY_MART_LANCE_AND_DRAGONITE
	setvar VAR_JOHTO_A6_MART_SCENE, 0
	releaseall
	end

MahoganyMart1F_Movement_DragoniteTackle:
	lock_facing_direction
	walk_fast_left
	walk_fast_right
	unlock_facing_direction
	step_end

MahoganyMart1F_Movement_BlackBeltKnockedBack:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_down
	face_left
	face_up
	face_right
	step_end

MahoganyMart1F_Movement_PharmacistShovedAside:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	step_end

MahoganyMart1F_Movement_LanceApproachPlayer:
	walk_slow_left
	face_down
	step_end

MahoganyMart1F_Movement_LanceApproachPharmacist:
	walk_slow_right
	walk_slow_up
	walk_slow_up
	step_end

MahoganyMart1F_Movement_LanceApproachHiddenStairs:
	walk_slow_up
	walk_slow_right
	walk_slow_right
	step_end

MahoganyMart1F_Movement_PlayerFollowsToPharmacist:
	delay_1
	walk_slow_up
	walk_slow_right
	walk_slow_up
	step_end

MahoganyMart1F_Movement_PlayerFollowsToStairs:
	delay_1
	walk_slow_up
	walk_slow_up
	walk_slow_right
	step_end

MahoganyMart1F_Movement_LanceGoDownStairs:
	walk_slow_right
	step_end

MahoganyMart1F_Text_PharmacistTextLanceEntered:
	.string "Arrgh… You found the secret stairway…$"

MahoganyMart1F_Text_BlackBeltText:
	.string "Heheh! The experiment worked like a\n"
	.string "charm.\p"
	.string "MAGIKARP are just worthless, but\n"
	.string "GYARADOS are big moneymakers.$"

MahoganyMart1F_Text_BlackBeltTextLanceEntered:
	.string "Urrgh…\p"
	.string "That guy's dragon POKéMON are tough…$"

MahoganyMart1F_Text_LanceDragoniteHyperBeamText:
	.string "LANCE: DRAGONITE, HYPER BEAM.$"

MahoganyMart1F_Text_LanceRadioText:
	.string "What took you, {PLAYER}?\p"
	.string "Just as I thought, that strange radio\n"
	.string "signal is coming from here.$"

MahoganyMart1F_Text_LanceStairsText:
	.string "The stairs are right here.$"

MahoganyMart1F_Text_LanceSplitUpText:
	.string "LANCE: {PLAYER}, we should split up to\n"
	.string "check this place. I'll go first.$"

@ Crystal assigns this object's script at run time: it is shown only during cutscenes, when nothing can
@ be talked to (hidden otherwise), so there is no script of its own.
MahoganyMart1F_ObjectEvent::
	end

@ Project Ditto: stock fits the levels here, not the original game's (design.md, "Marts").
MahoganyMart1F_GrannyScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart MahoganyMart1F_Items_Mahogany2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
MahoganyMart1F_Items_Mahogany2:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_MAX_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	pokemartlistend

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyMart1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): MahoganyMart1FNoopScene, SCENE_MAHOGANYMART1F_NOOP
@ Crystal scene script not ported (story state): MahoganyMart1FLanceUncoversStairsScene, SCENE_MAHOGANYMART1F_LANCE_UNCOVERS_STAIRS
@ Crystal map callback not ported: MAPCALLBACK_TILES, MahoganyMart1FStaircaseCallback
@ END ditto:import_crystal_events
