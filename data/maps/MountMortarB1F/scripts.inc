@ Hand script (Project Ditto, Johto area 6). Crystal's MountMortarB1FKiyoScript: the Karate King's fight,
@ then a Tyrogue. Crystal's is Lv 10; here Lv 65: gift levels are multiples of 5 (Pryce stage, wild band 64-67).
@ A full party sends the Tyrogue to the PC, as every gift Pokemon in this game does.
MountMortarB1F_KiyoScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A6_GOT_TYROGUE, MountMortarB1F_KiyoGotTyrogue
	goto_if_defeated TRAINER_JOHTO_BLACKBELT_T_KIYO, MountMortarB1F_KiyoBeaten
	msgbox MountMortarB1F_Text_KiyoIntro, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, 4
	trainerbattle_no_intro TRAINER_JOHTO_BLACKBELT_T_KIYO, MountMortarB1F_Text_KiyoWin
	goto MountMortarB1F_KiyoBeaten

MountMortarB1F_KiyoBeaten::
	msgbox MountMortarB1F_Text_TyrogueReward, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TYROGUE
	givemon SPECIES_TYROGUE, 65
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, MountMortarB1F_KiyoTyrogueParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, MountMortarB1F_KiyoTyroguePC
	msgbox MountMortarB1F_Text_KiyoFullParty, MSGBOX_DEFAULT
	release
	end

MountMortarB1F_KiyoTyrogueParty::
	msgbox MountMortarB1F_Text_ReceiveMon, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_JOHTO_A6_GOT_TYROGUE
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MountMortarB1F_KiyoGotTyrogue
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto MountMortarB1F_KiyoGotTyrogue

MountMortarB1F_KiyoTyroguePC::
	msgbox MountMortarB1F_Text_ReceiveMon, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_JOHTO_A6_GOT_TYROGUE
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MountMortarB1F_KiyoTransferred
	call Common_EventScript_NameReceivedBoxMon
	goto MountMortarB1F_KiyoTransferred

MountMortarB1F_KiyoTransferred::
	call Common_EventScript_TransferredToPC
	goto MountMortarB1F_KiyoGotTyrogue

MountMortarB1F_KiyoGotTyrogue::
	msgbox MountMortarB1F_Text_KiyoGotTyrogue, MSGBOX_DEFAULT
	release
	end


MountMortarB1F_Text_KiyoIntro:
	.string "Hey!\p"
	.string "I am the KARATE KING!\p"
	.string "I train alone here in the dark!\p"
	.string "You! Battle with me!\p"
	.string "Hwaaarggh!$"

MountMortarB1F_Text_KiyoWin:
	.string "Waaaarggh! I'm beaten!$"

MountMortarB1F_Text_TyrogueReward:
	.string "I… I'm crushed…\p"
	.string "My training is still not enough…\p"
	.string "But a loss is a loss. I admit it.\p"
	.string "As proof that you defeated me, I'll give\n"
	.string "you a rare fighting POKéMON.$"

MountMortarB1F_Text_ReceiveMon:
	.string "{PLAYER} received TYROGUE.$"

MountMortarB1F_Text_KiyoGotTyrogue:
	.string "TYROGUE is a fighting-type.\p"
	.string "It evolves into a tougher POKéMON.\p"
	.string "Keep up the hard work. I'll keep training\n"
	.string "too.\p"
	.string "Farewell!$"

MountMortarB1F_Text_KiyoFullParty:
	.string "You have no room in your party!$"

@ Project Ditto: RAIKOU, deep in Mt. Mortar (Sasha, 2026-12-21); SURF is needed to reach it.
MountMortarB1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MountMortarB1F_OnTransition
	.byte 0

MountMortarB1F_OnTransition::
	call MountMortarB1F_ShowRaikou
	end

@ RAIKOU is here once SUICUNE's battle at the Tin Tower is over, until it has been met; if it was not caught it
@ is back after the Hoenn league, as often as it takes.
MountMortarB1F_ShowRaikou::
	setflag FLAG_JOHTO_STORY_HIDE_RAIKOU
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_SUICUNE, MountMortarB1F_ShowRaikouDone
	goto_if_set FLAG_JOHTO_STORY_CAUGHT_RAIKOU, MountMortarB1F_ShowRaikouDone
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_RAIKOU, MountMortarB1F_ShowRaikouHere
	goto_if_unset FLAG_SYS_GAME_CLEAR, MountMortarB1F_ShowRaikouDone
MountMortarB1F_ShowRaikouHere::
	clearflag FLAG_JOHTO_STORY_HIDE_RAIKOU
MountMortarB1F_ShowRaikouDone::
	return

MountMortarB1F_Raikou::
	lock
	faceplayer
	playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
	delay 15
	waitmoncry
	setwildbattle SPECIES_RAIKOU, 75
	dowildbattle
	setflag FLAG_JOHTO_STORY_FOUGHT_RAIKOU  @ a blackout ends the script first, so it is still there
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, MountMortarB1F_RaikouGone
	setflag FLAG_JOHTO_STORY_CAUGHT_RAIKOU
MountMortarB1F_RaikouGone::
	removeobject LOCALID_MOUNT_MORTAR_RAIKOU
	release
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MountMortarB1F, translated by tools/ditto/import_crystal_events.py.

MountMortarB1F_HyperPotion::
	finditem ITEM_HYPER_POTION
	end

MountMortarB1F_Carbos::
	finditem ITEM_CARBOS
	end

MountMortarB1F_FullRestore::
	finditem ITEM_FULL_RESTORE
	end

MountMortarB1F_MaxEther::
	finditem ITEM_MAX_ETHER
	end

MountMortarB1F_PPUp::
	finditem ITEM_PP_UP
	end
@ END ditto:import_crystal_events
