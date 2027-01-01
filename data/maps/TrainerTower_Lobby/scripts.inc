@ Project Ditto: the tower's reception (data/scripts/ditto_trainer_tower.inc). The nurse, the mart and
@ the two visitors are the importer's.
TrainerTower_Lobby_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, DittoTower_Lobby_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, DittoTower_Lobby_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DittoTower_Lobby_OnFrame
	.byte 0

TrainerTower_Lobby_EventScript_Receptionist::
	goto DittoTower_Lobby_EventScript_Receptionist

TrainerTower_Lobby_EventScript_ShowRecords::
	goto DittoTower_Lobby_EventScript_Records

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TrainerTower_Lobby, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME TrainerTower_Lobby_OnResume; MAP_SCRIPT_ON_RETURN_TO_FIELD TrainerTower_Lobby_OnReturnToField; MAP_SCRIPT_ON_TRANSITION TrainerTower_Lobby_OnTransition; MAP_SCRIPT_ON_LOAD TrainerTower_Lobby_OnLoad; MAP_SCRIPT_ON_FRAME_TABLE TrainerTower_Lobby_OnFrame
@ FireRed trigger not placed: (9, 7) VAR_MAP_SCENE_TRAINER_TOWER == 0 -> TrainerTower_Lobby_EventScript_EntryTrigger

TrainerTower_Lobby_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_TOWER_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

TrainerTower_Lobby_EventScript_MartClerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart TrainerTower_Lobby_Mart_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

TrainerTower_Lobby_EventScript_CooltrainerF::
	msgbox TrainerTower_Lobby_Text_WonderWhatKindsOfTrainers, MSGBOX_NPC
	end

TrainerTower_Lobby_EventScript_BaldingMan::
	msgbox TrainerTower_Lobby_Text_StairsTougherThanAnyBattle, MSGBOX_NPC
	end

	.align 2
TrainerTower_Lobby_Mart_Items:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_ULTRA_REPEL
	pokemartlistend

TrainerTower_Lobby_Text_WonderWhatKindsOfTrainers:
	.string "I'm here to see how good I am.\p"
	.string "I wonder what kinds of TRAINERS\n"
	.string "are waiting for me?\p"
	.string "It's nerve-racking!$"

TrainerTower_Lobby_Text_StairsTougherThanAnyBattle:
	.string "Gasp, gasp…\n"
	.string "Gasp…\p"
	.string "Never mind battling! These stairs…\n"
	.string "They're tougher than any battle…$"
@ END ditto:import_frlg_events
