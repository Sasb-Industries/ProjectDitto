@ Project Ditto (area 4): tells the elevator which floor the player came from.
CeladonCity_DepartmentStore_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCity_DepartmentStore_4F_OnTransition
	.byte 0

CeladonCity_DepartmentStore_4F_OnTransition::
	setvar VAR_DEPT_STORE_FLOOR, DEPT_STORE_FLOORNUM_4F
	end

@ Project Ditto: FireRed's 4F clerk, also selling the UP-GRADE (Sasha, 2026-12-21; Porygon
@ evolves with it, used like a stone). Its price is the items table's 2100, as the stones'.
CeladonCity_DepartmentStore_4F_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart CeladonCity_DepartmentStore_4F_UpGradeItems
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
CeladonCity_DepartmentStore_4F_UpGradeItems:
	.2byte ITEM_POKE_DOLL
	.2byte ITEM_RETRO_MAIL
	.2byte ITEM_FIRE_STONE
	.2byte ITEM_THUNDER_STONE
	.2byte ITEM_WATER_STONE
	.2byte ITEM_LEAF_STONE
	.2byte ITEM_UP_GRADE
	@ Project Ditto: BLUE SHARD has no other repeatable source (design.md, "Renewable resources").
	.2byte ITEM_BLUE_SHARD
	@ Project Ditto: the MOON and SUN STONE, 2100 each (decided 2026-12-21).
	.2byte ITEM_MOON_STONE
	.2byte ITEM_SUN_STONE
	@ Project Ditto: the BLACK BELT also turns TYROGUE into HITMONTOP (2026-12-22).
	.2byte ITEM_BLACK_BELT
	pokemartlistend

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_DepartmentStore_4F, translated by tools/ditto/import_frlg_events.py.

CeladonCity_DepartmentStore_4F_EventScript_Man::
	msgbox CeladonCity_DepartmentStore_4F_Text_GettingPokeDollAsPresent, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_4F_EventScript_Youngster::
	msgbox CeladonCity_DepartmentStore_4F_Text_CanRunAwayWithPokeDoll, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_4F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_4F_Text_FloorSign, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_4F_Text_GettingPokeDollAsPresent:
	.string "I'm getting a present for my\n"
	.string "girlfriend.\p"
	.string "I guess a POKé DOLL will be it.\n"
	.string "It's the popular thing.$"

CeladonCity_DepartmentStore_4F_Text_CanRunAwayWithPokeDoll:
	.string "I heard something useful.\p"
	.string "If a wild POKéMON appears, you can\n"
	.string "distract it with a POKé DOLL.\p"
	.string "You can run away while the wild\n"
	.string "POKéMON is distracted.$"

CeladonCity_DepartmentStore_4F_Text_FloorSign:
	.string "Express yourself with gifts!\n"
	.string "4F: WISE MAN GIFTS\p"
	.string "Evolution Special!\n"
	.string "Element STONES on sale now!$"
@ END ditto:import_frlg_events
