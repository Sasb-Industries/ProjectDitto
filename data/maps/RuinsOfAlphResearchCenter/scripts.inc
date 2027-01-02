
@ ---- Area 2 hand scripts (Project Ditto). The Unown Dex has no engine effect here (Emerald's Pokedex has no Unown
@ page); the scene and its flag are kept as Crystal has them. Crystal's "all UNOWN caught" lines need a count of
@ UNOWN kinds that Emerald does not keep, so they are not reachable. The printer is removed (design.md): its tile
@ answers "doesn't work yet".
.set RuinsOfAlphResearchCenter_Obj_Scientist3, 3

RuinsOfAlphResearchCenter_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlphResearchCenter_OnFrame
	.byte 0

RuinsOfAlphResearchCenter_OnFrame::
	map_script_2 VAR_JOHTO_A2_RUINS_SCENE, 1, RuinsOfAlphResearchCenter_GetUnownDexScene
	.2byte 0

RuinsOfAlphResearchCenter_GetUnownDexScene::
	lockall
	setvar VAR_JOHTO_A2_RUINS_SCENE, 0
	setobjectxyperm RuinsOfAlphResearchCenter_Obj_Scientist3, 3, 7
	clearflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_RESEARCH_CENTER_SCIENTIST
	addobject RuinsOfAlphResearchCenter_Obj_Scientist3
	delay 30
	applymovement RuinsOfAlphResearchCenter_Obj_Scientist3, RuinsOfAlphResearchCenter_Movement_ApproachesComputer
	waitmovement 0
	playse SE_PC_ON
	delay 60
	playse SE_PC_LOGIN
	delay 30
	playse SE_PC_OFF
	delay 30
	applymovement RuinsOfAlphResearchCenter_Obj_Scientist3, Common_Movement_FaceDown
	waitmovement 0
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterModifiedDexText, MSGBOX_DEFAULT
	applymovement RuinsOfAlphResearchCenter_Obj_Scientist3, RuinsOfAlphResearchCenter_Movement_ApproachesPlayer
	waitmovement 0
	playfanfare MUS_OBTAIN_ITEM
	message RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterDexUpgradedText
	waitfanfare
	setflag FLAG_JOHTO_A2_GOT_UNOWN_DEX
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist3Text, MSGBOX_DEFAULT
	closemessage
	applymovement RuinsOfAlphResearchCenter_Obj_Scientist3, RuinsOfAlphResearchCenter_Movement_LeavesPlayer
	waitmovement 0
	fadedefaultbgm
	releaseall
	end

RuinsOfAlphResearchCenter_Movement_ApproachesComputer:
	walk_up
	walk_up
	walk_left
	face_up
	step_end

RuinsOfAlphResearchCenter_Movement_ApproachesPlayer:
	walk_down
	step_end

RuinsOfAlphResearchCenter_Movement_LeavesPlayer:
	walk_up
	step_end

RuinsOfAlphResearchCenter_Scientist3Script::
	lock
	faceplayer
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist3Text, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphResearchCenter_Scientist1Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_UNOWN_DEX, RuinsOfAlphResearchCenter_Scientist1Script_GotDex
	goto_if_set FLAG_JOHTO_A2_MADE_UNOWN_APPEAR, RuinsOfAlphResearchCenter_Scientist1Script_Appeared
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist1Text, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphResearchCenter_Scientist1Script_Appeared::
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist1Text_UnownAppeared, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphResearchCenter_Scientist1Script_GotDex::
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist1Text_GotUnownDex, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphResearchCenter_Scientist2Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_MADE_UNOWN_APPEAR, RuinsOfAlphResearchCenter_Scientist2Script_Appeared
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist2Text, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphResearchCenter_Scientist2Script_Appeared::
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist2Text_UnownAppeared, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphResearchCenter_Computer::
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterComputerText, MSGBOX_SIGN
	end

RuinsOfAlphResearchCenter_Printer::
	msgbox RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterPrinterText_DoesntWork, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review
RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterModifiedDexText:
	.string "Done!\p"
	.string "I marked your POKéDEX, so what it learns\n"
	.string "about UNOWN helps our research.\p"
	.string "The drawings on the walls were only\n"
	.string "the beginning!$"

@ Project Ditto: NEW LINE for Sasha's review
RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterDexUpgradedText:
	.string "{PLAYER} joined the UNOWN research.$"

@ Project Ditto: NEW LINE for Sasha's review
RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist3Text:
	.string "UNOWN come in many shapes, and we don't\n"
	.string "think we've seen them all.\p"
	.string "See how many different ones you can\n"
	.string "find down there.$"

RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist1Text:
	.string "The RUINS are about 1500 years old.\p"
	.string "But it's not known why they were\n"
	.string "built--or by whom.$"

RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist1Text_GotUnownDex:
	.string "I wonder how many kinds of POKéMON are\n"
	.string "in the RUINS?$"

RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist1Text_UnownAppeared:
	.string "POKéMON appeared in the RUINS?\p"
	.string "That's incredible news!\p"
	.string "We'll need to investigate this.$"

RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist2Text:
	.string "There are odd patterns drawn on the\n"
	.string "walls of the RUINS.\p"
	.string "They must be the keys for unraveling\n"
	.string "the mystery of the RUINS.$"

RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterScientist2Text_UnownAppeared:
	.string "The strange POKéMON you saw in the\n"
	.string "RUINS?\p"
	.string "They appear to be very much like the\n"
	.string "drawings on the walls there.\p"
	.string "Hmm…\p"
	.string "That must mean there are many kinds of\n"
	.string "them…$"

RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterComputerText:
	.string "RUINS OF ALPH Exploration Year 10$"

RuinsOfAlphResearchCenter_Text_RuinsOfAlphResearchCenterPrinterText_DoesntWork:
	.string "This doesn't seem to work yet.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphResearchCenter, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphResearchCenterNoopScene, SCENE_RUINSOFALPHRESEARCHCENTER_NOOP
@ Crystal scene script not ported (story state): RuinsOfAlphResearchCenterGetUnownDexScene, SCENE_RUINSOFALPHRESEARCHCENTER_GET_UNOWN_DEX
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, RuinsOfAlphResearchCenterScientistCallback

RuinsOfAlphResearchCenter_Bookshelf::
	msgbox RuinsOfAlphResearchCenter_AcademicBooksText, MSGBOX_SIGN
	end

RuinsOfAlphResearchCenter_AcademicBooksText:
	.string "There are many academic books.\p"
	.string "Ancient Ruins… Mysteries of the\n"
	.string "Ancients…$"
@ END ditto:import_crystal_events
