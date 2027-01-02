
@ ---- Area 2 hand scripts (Project Ditto). Object numbers are Crystal's object order, which the importer keeps.
.set IlexForest_Obj_Farfetchd, 1
.set IlexForest_Obj_Apprentice, 2
.set IlexForest_Obj_CharcoalMaster, 3
.set IlexForest_Obj_Blocker, LOCALID_ILEX_FOREST_BLOCKER

IlexForest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IlexForest_OnTransition
	.byte 0

@ Crystal's IlexForestFarfetchdCallback: the FARFETCH'D stands where the herding left it.
IlexForest_OnTransition::
	goto_if_unset FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED, IlexForest_OnTransition_Done
	goto_if_set FLAG_JOHTO_A2_GOT_CUT_GIFT, IlexForest_OnTransition_Done
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 1, IlexForest_OnTransition_Farfetchd1
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 2, IlexForest_OnTransition_Farfetchd2
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 3, IlexForest_OnTransition_Farfetchd3
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 4, IlexForest_OnTransition_Farfetchd4
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 5, IlexForest_OnTransition_Farfetchd5
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 6, IlexForest_OnTransition_Farfetchd6
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 7, IlexForest_OnTransition_Farfetchd7
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 8, IlexForest_OnTransition_Farfetchd8
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 9, IlexForest_OnTransition_Farfetchd9
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 10, IlexForest_OnTransition_Farfetchd10
IlexForest_OnTransition_Done::
	end

IlexForest_OnTransition_Farfetchd1::
	setobjectxyperm IlexForest_Obj_Farfetchd, 14, 31
	end

IlexForest_OnTransition_Farfetchd2::
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 25
	end

IlexForest_OnTransition_Farfetchd3::
	setobjectxyperm IlexForest_Obj_Farfetchd, 20, 24
	end

IlexForest_OnTransition_Farfetchd4::
	setobjectxyperm IlexForest_Obj_Farfetchd, 29, 22
	end

IlexForest_OnTransition_Farfetchd5::
	setobjectxyperm IlexForest_Obj_Farfetchd, 28, 31
	end

IlexForest_OnTransition_Farfetchd6::
	setobjectxyperm IlexForest_Obj_Farfetchd, 24, 35
	end

IlexForest_OnTransition_Farfetchd7::
	setobjectxyperm IlexForest_Obj_Farfetchd, 22, 31
	end

IlexForest_OnTransition_Farfetchd8::
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 29
	end

IlexForest_OnTransition_Farfetchd9::
	setobjectxyperm IlexForest_Obj_Farfetchd, 10, 35
	end

IlexForest_OnTransition_Farfetchd10::
	setobjectxyperm IlexForest_Obj_Farfetchd, 6, 28
	end

@ Project Ditto: NEW LINE for Sasha's review (the path blocker: Crystal shuts this tree until the Charcoal Master hands out CUT)
IlexForest_BlockerScript::
	lock
	faceplayer
	msgbox IlexForest_Text_BlockerLine, MSGBOX_DEFAULT
	release
	end

IlexForest_CharcoalApprenticeScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_HERDED_FARFETCHD, IlexForest_CharcoalApprenticeScript_Done
	msgbox IlexForest_Text_IlexForestApprenticeIntroText, MSGBOX_DEFAULT
	release
	end

IlexForest_CharcoalApprenticeScript_Done::
	msgbox IlexForest_Text_IlexForestApprenticeAfterText, MSGBOX_DEFAULT
	release
	end

@ Crystal's Farfetch'd puzzle: it flees along ten fixed spots, one step further each time it is talked to, and which
@ way depends on the way the player faces. At spot 9 the right push sends it home to the Charcoal Master at spot 10.
IlexForest_FarfetchdScript::
	lock
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 1, IlexForest_Farfetchd_Position1
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 2, IlexForest_Farfetchd_Position2
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 3, IlexForest_Farfetchd_Position3
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 4, IlexForest_Farfetchd_Position4
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 5, IlexForest_Farfetchd_Position5
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 6, IlexForest_Farfetchd_Position6
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 7, IlexForest_Farfetchd_Position7
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 8, IlexForest_Farfetchd_Position8
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 9, IlexForest_Farfetchd_Position9
	goto_if_eq VAR_JOHTO_A2_FARFETCHD_POS, 10, IlexForest_Farfetchd_Position10
	goto IlexForest_Farfetchd_Position1
	end

IlexForest_Farfetchd_CryAndCheckFacing::
	faceplayer
	message IlexForest_Text_Text_Kwaaaa
	waitmessage
	playmoncry SPECIES_FARFETCHD, CRY_MODE_NORMAL
	waitmoncry
	waitbuttonpress
	closemessage
	return

IlexForest_Farfetchd_Position1::
	faceplayer
	msgbox IlexForest_Text_Text_ItsTheMissingPokemon, MSGBOX_DEFAULT
	message IlexForest_Text_Text_Kwaaaa
	waitmessage
	playmoncry SPECIES_FARFETCHD, CRY_MODE_NORMAL
	waitmoncry
	waitbuttonpress
	closemessage
	call_if_eq VAR_FACING, DIR_SOUTH, IlexForest_Farfetchd_Position1_Around
	call_if_ne VAR_FACING, DIR_SOUTH, IlexForest_Farfetchd_Position1_Straight
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 25
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 2
	release
	end

IlexForest_Farfetchd_Position1_Straight::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos1_Pos2
	return

IlexForest_Farfetchd_Position1_Around::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos1_Pos2_Around
	return

IlexForest_Farfetchd_Position2::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_SOUTH, IlexForest_Farfetchd_Position2_Down
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos2_Pos3
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 20, 24
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 3
	release
	end

IlexForest_Farfetchd_Position2_Down::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos2_Pos8
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 29
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 8
	release
	end

IlexForest_Farfetchd_Position3::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_WEST, IlexForest_Farfetchd_Position3_Left
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos3_Pos4
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 29, 22
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 4
	release
	end

IlexForest_Farfetchd_Position3_Left::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos3_Pos2
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 25
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 2
	release
	end

IlexForest_Farfetchd_Position4::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_NORTH, IlexForest_Farfetchd_Position4_Up
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos4_Pos5
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 28, 31
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 5
	release
	end

IlexForest_Farfetchd_Position4_Up::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos4_Pos3
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 20, 24
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 3
	release
	end

IlexForest_Farfetchd_Position5::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_NORTH, IlexForest_Farfetchd_Position5_Up
	goto_if_eq VAR_FACING, DIR_WEST, IlexForest_Farfetchd_Position5_Left
	goto_if_eq VAR_FACING, DIR_EAST, IlexForest_Farfetchd_Position5_Right
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos5_Pos6
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 24, 35
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 6
	release
	end

IlexForest_Farfetchd_Position5_Left::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetchd_Pos5_Pos7
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 22, 31
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 7
	release
	end

IlexForest_Farfetchd_Position5_Up::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos5_Pos4_Up
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 29, 22
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 4
	release
	end

IlexForest_Farfetchd_Position5_Right::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos5_Pos4_Right
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 29, 22
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 4
	release
	end

IlexForest_Farfetchd_Position6::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_EAST, IlexForest_Farfetchd_Position6_Right
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos6_Pos7
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 22, 31
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 7
	release
	end

IlexForest_Farfetchd_Position6_Right::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos6_Pos5
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 28, 31
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 5
	release
	end

IlexForest_Farfetchd_Position7::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_SOUTH, IlexForest_Farfetchd_Position7_Down
	goto_if_eq VAR_FACING, DIR_WEST, IlexForest_Farfetchd_Position7_Left
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos7_Pos8
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 29
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 8
	release
	end

IlexForest_Farfetchd_Position7_Left::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos7_Pos6
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 24, 35
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 6
	release
	end

IlexForest_Farfetchd_Position7_Down::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos7_Pos5
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 28, 31
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 5
	release
	end

IlexForest_Farfetchd_Position8::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_NORTH, IlexForest_Farfetchd_Position8_Up
	goto_if_eq VAR_FACING, DIR_WEST, IlexForest_Farfetchd_Position8_Left
	goto_if_eq VAR_FACING, DIR_EAST, IlexForest_Farfetchd_Position8_Right
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos8_Pos9
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 10, 35
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 9
	release
	end

IlexForest_Farfetchd_Position8_Right::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos8_Pos7
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 22, 31
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 7
	release
	end

IlexForest_Farfetchd_Position8_Up::
	goto IlexForest_Farfetchd_Position8_Left

IlexForest_Farfetchd_Position8_Left::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos8_Pos2
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 25
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 2
	release
	end

IlexForest_Farfetchd_Position9::
	call IlexForest_Farfetchd_CryAndCheckFacing
	goto_if_eq VAR_FACING, DIR_SOUTH, IlexForest_Farfetchd_Position9_Down
	goto_if_eq VAR_FACING, DIR_EAST, IlexForest_Farfetchd_Position9_Right
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos9_Pos10
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 6, 28
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 10
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_CHARCOAL_MASTER
	addobject IlexForest_Obj_CharcoalMaster
	setflag FLAG_JOHTO_HIDE_CHARCOAL_KILN_BOSS
	setflag FLAG_JOHTO_A2_HERDED_FARFETCHD
	removeobject IlexForest_Obj_Blocker
	release
	end

IlexForest_Farfetchd_Position9_Right::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos9_Pos8_Right
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 29
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 8
	release
	end

IlexForest_Farfetchd_Position9_Down::
	applymovement IlexForest_Obj_Farfetchd, IlexForest_Movement_Farfetched_Pos9_Pos8_Down
	waitmovement 0
	removeobject IlexForest_Obj_Farfetchd
	setobjectxyperm IlexForest_Obj_Farfetchd, 15, 29
	addobject IlexForest_Obj_Farfetchd
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD
	setvar VAR_JOHTO_A2_FARFETCHD_POS, 8
	release
	end

IlexForest_Farfetchd_Position10::
	faceplayer
	message IlexForest_Text_Text_Kwaaaa
	waitmessage
	playmoncry SPECIES_FARFETCHD, CRY_MODE_NORMAL
	waitmoncry
	waitbuttonpress
	closemessage
	release
	end


@ Crystal's IlexForestCharcoalMasterScript. CUT is a substitute (the player has it): a SEA INCENSE, as Kanto's list has it.
IlexForest_CharcoalMasterScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_CUT_GIFT, IlexForest_CharcoalMasterScript_Got
	msgbox IlexForest_Text_Text_CharcoalMasterIntro, MSGBOX_DEFAULT
	checkitemspace ITEM_SEA_INCENSE
	goto_if_eq VAR_RESULT, FALSE, IlexForest_CharcoalMasterScript_NoRoom
	giveitem ITEM_SEA_INCENSE
	setflag FLAG_JOHTO_A2_GOT_CUT_GIFT
	msgbox IlexForest_Text_CharcoalMasterOutro, MSGBOX_DEFAULT
	closemessage
	removeobject IlexForest_Obj_Farfetchd
	removeobject IlexForest_Obj_Apprentice
	removeobject IlexForest_Obj_CharcoalMaster
	clearflag FLAG_JOHTO_HIDE_CHARCOAL_KILN_FARFETCH_D
	clearflag FLAG_JOHTO_HIDE_CHARCOAL_KILN_APPRENTICE
	clearflag FLAG_JOHTO_HIDE_CHARCOAL_KILN_BOSS
	release
	end

IlexForest_CharcoalMasterScript_NoRoom::
	msgbox IlexForest_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

IlexForest_CharcoalMasterScript_Got::
	msgbox IlexForest_Text_Text_CharcoalMasterTalkAfter, MSGBOX_DEFAULT
	release
	end

@ Crystal's IlexForestHeadbuttGuyScript: TM56 Headbutt, once.
IlexForest_HeadbuttGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_HEADBUTT, IlexForest_HeadbuttGuyScript_Got
	msgbox IlexForest_Text_Text_HeadbuttIntro, MSGBOX_DEFAULT
	checkitemspace ITEM_TM56
	goto_if_eq VAR_RESULT, FALSE, IlexForest_CharcoalMasterScript_NoRoom
	giveitem ITEM_TM56
	setflag FLAG_JOHTO_A2_GOT_HEADBUTT
IlexForest_HeadbuttGuyScript_Got::
	msgbox IlexForest_Text_Text_HeadbuttOutro, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
IlexForest_Text_BlockerLine:
	.string "I'm waiting for the CHARCOAL MAN to cut\n"
	.string "this tree. His FARFETCH'D ran off, so\l"
	.string "nobody is going through here today.$"

@ Project Ditto: NEW LINE for Sasha's review (CUT is a SEA INCENSE here)
IlexForest_Text_CharcoalMasterOutro:
	.string "That's SEA INCENSE. It makes water\n"
	.string "POKéMON stronger when they hold it.\p"
	.string "I hear you can CUT trees already, so\n"
	.string "take this instead.$"

@ Project Ditto: NEW LINE for Sasha's review
IlexForest_Text_NoRoom:
	.string "Your BAG is full.\n"
	.string "Make some room and come back.$"

IlexForest_Movement_Farfetchd_Pos1_Pos2:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	step_end

IlexForest_Movement_Farfetchd_Pos1_Pos2_Around:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_Movement_Farfetchd_Pos2_Pos3:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	step_end

IlexForest_Movement_Farfetchd_Pos2_Pos8:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

IlexForest_Movement_Farfetchd_Pos3_Pos2:
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	step_end

IlexForest_Movement_Farfetchd_Pos3_Pos4:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForest_Movement_Farfetchd_Pos4_Pos3:
	walk_fast_left
	jump_2_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForest_Movement_Farfetchd_Pos4_Pos5:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

IlexForest_Movement_Farfetchd_Pos5_Pos6:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForest_Movement_Farfetchd_Pos5_Pos7:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForest_Movement_Farfetched_Pos5_Pos4_Right:
	walk_fast_right
	face_up
	delay_1
	face_down
	delay_1
	face_up
	delay_1
	walk_fast_down
	walk_fast_down
	lock_facing_direction
	jump_2_up
	delay_8
	delay_8
	unlock_facing_direction
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_Movement_Farfetched_Pos5_Pos4_Up:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	step_end

IlexForest_Movement_Farfetched_Pos6_Pos5:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_Movement_Farfetched_Pos6_Pos7:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_Movement_Farfetched_Pos7_Pos5:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForest_Movement_Farfetched_Pos7_Pos6:
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForest_Movement_Farfetched_Pos7_Pos8:
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

IlexForest_Movement_Farfetched_Pos8_Pos2:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

IlexForest_Movement_Farfetched_Pos8_Pos7:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

IlexForest_Movement_Farfetched_Pos8_Pos9:
	walk_fast_down
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

IlexForest_Movement_Farfetched_Pos9_Pos10:
	walk_fast_left
	walk_fast_left
	lock_facing_direction
	jump_2_right
	delay_8
	delay_8
	unlock_facing_direction
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	step_end

IlexForest_Movement_Farfetched_Pos9_Pos8_Down:
	walk_fast_left
	walk_fast_left
	lock_facing_direction
	jump_2_right
	delay_8
	delay_8
	unlock_facing_direction
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	step_end

IlexForest_Movement_Farfetched_Pos9_Pos8_Right:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	step_end

IlexForest_Text_IlexForestApprenticeIntroText:
	.string "Oh, man… My boss is going to be\n"
	.string "steaming…\p"
	.string "The FARFETCH'D that CUTS trees for\n"
	.string "charcoal took off on me.\p"
	.string "I can't go looking for it here in the\n"
	.string "ILEX FOREST.\p"
	.string "It's too big, dark and scary for me…$"

IlexForest_Text_IlexForestApprenticeAfterText:
	.string "Wow! Thanks a whole bunch!\p"
	.string "My boss's POKéMON won't obey me\n"
	.string "because I don't have a BADGE.$"

IlexForest_Text_Text_ItsTheMissingPokemon:
	.string "It's the missing POKéMON!$"

IlexForest_Text_Text_Kwaaaa:
	.string "FARFETCH'D: Kwaa!$"

IlexForest_Text_Text_CharcoalMasterIntro:
	.string "Ah! My FARFETCH'D!\p"
	.string "You found it for us, kid?\p"
	.string "Without it, we wouldn't be able to CUT\n"
	.string "trees for charcoal.\p"
	.string "Thanks, kid!\p"
	.string "Now, how can I thank you…\p"
	.string "I know! Here, take this.$"

IlexForest_Text_Text_CharcoalMasterTalkAfter:
	.string "Do you want to apprentice as a charcoal\n"
	.string "maker with me?\p"
	.string "You'll be first-rate in ten years!$"

IlexForest_Text_Text_HeadbuttIntro:
	.string "What am I doing?\p"
	.string "I'm shaking trees using HEADBUTT.\p"
	.string "It's fun. Here, you try it too!$"

IlexForest_Text_Text_HeadbuttOutro:
	.string "Rattle trees with HEADBUTT. Sometimes,\n"
	.string "sleeping POKéMON fall out.$"

@ ---- Area 9: the shrine takes the GS BALL (Crystal's IlexForestShrineScript). A short scene from the past (new,
@ route.md), then CELEBI, Lv 70 (static levels are multiples of 5). The GS BALL is spent whatever happens.
@ If CELEBI was not caught, the shrine brings it back once the Hoenn league is beaten.
.set IlexForest_Obj_Kurt, 6
.set IlexForest_Obj_Lass, 7

IlexForest_ShrineScript::
	lockall
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 5, IlexForest_Shrine_Again
	goto_if_ne VAR_JOHTO_CELEBI_CHAIN, 4, IlexForest_Shrine_Quiet
	checkitem ITEM_GS_BALL
	goto_if_eq VAR_RESULT, FALSE, IlexForest_Shrine_Quiet
	msgbox IlexForest_Text_ShrineHole, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, IlexForest_Shrine_Leave
	removeitem ITEM_GS_BALL
	setvar VAR_JOHTO_CELEBI_CHAIN, 5
	setflag FLAG_JOHTO_HIDE_AZALEA_TOWN_KURT
	setflag FLAG_JOHTO_HIDE_ILEX_FOREST_LASS
	clearflag FLAG_JOHTO_HIDE_ROUTE_34_ILEX_FOREST_GATE_LASS
	msgbox IlexForest_Text_InsertGsBall, MSGBOX_DEFAULT
	closemessage
	removeobject IlexForest_Obj_Lass
	delay 20
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 0
	applymovement OBJ_EVENT_ID_PLAYER, IlexForest_Movement_StepBack
	waitmovement 0
	delay 30
	fadescreen FADE_TO_BLACK
	delay 30
	msgbox IlexForest_Text_PastScene, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreen FADE_FROM_BLACK
	delay 20
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
	delay 15
	waitmoncry
	setwildbattle SPECIES_CELEBI, 70
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, IlexForest_Shrine_Leave
	setflag FLAG_JOHTO_STORY_CAUGHT_CELEBI
	clearflag FLAG_JOHTO_HIDE_ILEX_FOREST_KURT
	addobject IlexForest_Obj_Kurt
	applymovement IlexForest_Obj_Kurt, IlexForest_Movement_KurtUp
	waitmovement 0
	msgbox IlexForest_Text_KurtCaught, MSGBOX_DEFAULT
	closemessage
	applymovement IlexForest_Obj_Kurt, IlexForest_Movement_KurtDown
	waitmovement 0
	removeobject IlexForest_Obj_Kurt
	setflag FLAG_JOHTO_HIDE_ILEX_FOREST_KURT
	releaseall
	end

IlexForest_Shrine_Again::
	goto_if_set FLAG_JOHTO_STORY_CAUGHT_CELEBI, IlexForest_Shrine_Quiet
	goto_if_unset FLAG_SYS_GAME_CLEAR, IlexForest_Shrine_Quiet
	msgbox IlexForest_Text_ShrineStirs, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
	delay 15
	waitmoncry
	setwildbattle SPECIES_CELEBI, 70
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, IlexForest_Shrine_Leave
	setflag FLAG_JOHTO_STORY_CAUGHT_CELEBI
	releaseall
	end

IlexForest_Shrine_Quiet::
	msgbox IlexForest_Text_Shrine, MSGBOX_DEFAULT
	releaseall
	end

IlexForest_Shrine_Leave::
	releaseall
	end

IlexForest_Movement_StepBack:
	lock_facing_direction
	walk_slow_down
	unlock_facing_direction
	step_end

IlexForest_Movement_KurtUp:
	walk_up
	walk_up
	walk_up
	step_end

IlexForest_Movement_KurtDown:
	walk_down
	walk_down
	walk_down
	step_end

IlexForest_Text_Shrine:
	.string "ILEX FOREST SHRINE…\p"
	.string "It's in honor of the forest's\n"
	.string "protector…$"

IlexForest_Text_ShrineHole:
	.string "ILEX FOREST SHRINE…\p"
	.string "It's in honor of the forest's\n"
	.string "protector…\p"
	.string "Oh? What is this?\p"
	.string "It's a hole. It looks like the GS BALL\n"
	.string "would fit inside it.\p"
	.string "Want to put the GS BALL here?$"

@ Project Ditto: NEW LINE for Sasha's review
IlexForest_Text_ShrineStirs:
	.string "ILEX FOREST SHRINE…\p"
	.string "The SHRINE is stirring again!$"

IlexForest_Text_InsertGsBall:
	.string "{PLAYER} put in the GS BALL.$"

@ Project Ditto: NEW LINE for Sasha's review (the whole scene from the past; route.md's "Giovanni leaving his son")
IlexForest_Text_PastScene:
	.string "The forest fades away…\p"
	.string "A man in a black suit stands at an\n"
	.string "open door. It is GIOVANNI.\p"
	.string "A small boy is holding on to his coat.\p"
	.string "GIOVANNI: Stay here. There is nothing\n"
	.string "for you where I am going.\p"
	.string "He takes the little hand from his coat,\n"
	.string "and does not look back.$"

IlexForest_Text_KurtCaught:
	.string "Whew, wasn't that something!\p"
	.string "{PLAYER}, that was fantastic. Thanks!\p"
	.string "The legends about that SHRINE were\n"
	.string "real after all.\p"
	.string "I feel inspired by what I just saw.\p"
	.string "It motivates me to make better BALLS!\p"
	.string "I'm going!$"

@ Crystal assigns this object's script at run time: it is shown only during cutscenes, when nothing can
@ be talked to (hidden otherwise), so there is no script of its own.
IlexForest_ObjectEvent::
	end


@ Project Ditto: a MOONLIGHT spot (src/data/ditto_moonlight_spots.h).
IlexForest_EventScript_Moonstone::
	goto DittoMoonlight_EventScript_Spot
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for IlexForest, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, IlexForestFarfetchdCallback

IlexForest_Revive::
	finditem ITEM_MAX_REVIVE
	end

IlexForest_LassScript::
	msgbox IlexForest_Text_IlexForestLass, MSGBOX_NPC
	end

IlexForest_TrainerBugCatcherWayne::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_WAYNE, IlexForest_BugCatcherWayneSeenText, IlexForest_BugCatcherWayneBeatenText
	msgbox IlexForest_BugCatcherWayneAfterBattleText, MSGBOX_AUTOCLOSE
	end

IlexForest_XAttack::
	finditem ITEM_BIG_MUSHROOM, 2
	end

IlexForest_Antidote::
	finditem ITEM_CARBOS
	end

IlexForest_Ether::
	finditem ITEM_MAX_ETHER
	end

IlexForest_Signpost::
	msgbox IlexForest_SignpostText, MSGBOX_SIGN
	end

IlexForest_Text_IlexForestLass:
	.string "Did something happen to the forest's\n"
	.string "guardian?$"

IlexForest_BugCatcherWayneSeenText:
	.string "Don't sneak up on me like that!\p"
	.string "You frightened a POKéMON away!$"

IlexForest_BugCatcherWayneBeatenText:
	.string "I hadn't seen that POKéMON before…$"

IlexForest_BugCatcherWayneAfterBattleText:
	.string "A POKéMON I've never seen before fell\n"
	.string "out of the tree when I used HEADBUTT.\p"
	.string "I ought to use HEADBUTT in other places\n"
	.string "too.$"

IlexForest_SignpostText:
	.string "ILEX FOREST is so overgrown with trees\n"
	.string "that you can't see the sky.\p"
	.string "Please watch out for items that may\n"
	.string "have been dropped.$"
@ END ditto:import_crystal_events
