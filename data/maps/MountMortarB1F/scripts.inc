@ Hand script (Project Ditto, Johto area 6). Crystal's MountMortarB1FKiyoScript: the Karate King's fight,
@ then a Tyrogue. Crystal's is Lv 10; here Lv 65: gift levels are multiples of 5 (Pryce stage, wild band 64-67).
@ A full party sends the Tyrogue to the PC, as every gift Pokemon in this game does.
MountMortarB1F_KiyoScript::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_E, MountMortarB1F_KiyoGotTyrogue
	goto_if_set FLAG_JOHTO_A6_GOT_TYROGUE, MountMortarB1F_KiyoMaster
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
	setflag FLAG_TEMP_E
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
	setflag FLAG_TEMP_E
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

@ KIYO's training (docs/ditto/iv_master.md, src/ditto_master.c): from the visit after TYROGUE on.
@ VAR_0x8004 party slot, VAR_0x8005 stat, VAR_0x8006 bout.
MountMortarB1F_KiyoMaster::
	call_if_unset FLAG_DITTO_MASTER_OFFERED, MountMortarB1F_KiyoOffers
	call_if_set FLAG_DITTO_INDIGO_CLEARED, MountMortarB1F_KiyoTakesAll
	msgbox MountMortarB1F_Text_MasterWho, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	special DittoMasterCheckPupil
	switch VAR_RESULT
	case MASTER_PUPIL_NONE, MountMortarB1F_KiyoMasterEnd
	case MASTER_PUPIL_EGG, MountMortarB1F_KiyoEgg
	case MASTER_PUPIL_OTHER, MountMortarB1F_KiyoOther
	case MASTER_PUPIL_TOO_HIGH, MountMortarB1F_KiyoTooHigh
	case MASTER_PUPIL_DONE, MountMortarB1F_KiyoDone
	case MASTER_PUPIL_FIRST, MountMortarB1F_KiyoFirst
	goto MountMortarB1F_KiyoStat

MountMortarB1F_KiyoFirst::
	msgbox MountMortarB1F_Text_MasterFirst, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MountMortarB1F_KiyoMasterEnd
	goto MountMortarB1F_KiyoStat

MountMortarB1F_KiyoStat::
	message MountMortarB1F_Text_MasterWhat
	waitmessage
	multichoice 0, 0, MULTI_DITTO_MASTER_STAT, FALSE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, MountMortarB1F_KiyoMasterEnd
	copyvar VAR_0x8005, VAR_RESULT
	special DittoMasterStatIsPerfect
	goto_if_eq VAR_RESULT, TRUE, MountMortarB1F_KiyoStatPerfect
	msgbox MountMortarB1F_Text_MasterStart, MSGBOX_DEFAULT
	closemessage
	special DittoMasterTakePupil
	setvar VAR_0x8006, 0
	goto MountMortarB1F_KiyoBout

MountMortarB1F_KiyoBout::
	special DittoMasterStartBout
	waitstate
	goto_if_eq VAR_RESULT, FALSE, MountMortarB1F_KiyoLost
	addvar VAR_0x8006, 1
	goto_if_eq VAR_0x8006, 5, MountMortarB1F_KiyoWon
	msgbox MountMortarB1F_Text_MasterAgain, MSGBOX_DEFAULT
	call_if_eq VAR_0x8006, 4, MountMortarB1F_KiyoLastBout
	closemessage
	goto MountMortarB1F_KiyoBout

MountMortarB1F_KiyoLastBout::
	msgbox MountMortarB1F_Text_MasterLast, MSGBOX_DEFAULT
	return

MountMortarB1F_KiyoLost::
	msgbox MountMortarB1F_Text_MasterLost, MSGBOX_DEFAULT
	release
	end

MountMortarB1F_KiyoWon::
	special DittoMasterPerfectStat
	message MountMortarB1F_Text_MasterSilence
	waitmessage
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	msgbox MountMortarB1F_Text_MasterWon, MSGBOX_DEFAULT
	special DittoMasterCheckPupil
	goto_if_eq VAR_RESULT, MASTER_PUPIL_DONE, MountMortarB1F_KiyoDone
	release
	end

MountMortarB1F_KiyoStatPerfect::
	msgbox MountMortarB1F_Text_MasterStatPerfect, MSGBOX_DEFAULT
	goto MountMortarB1F_KiyoStat

MountMortarB1F_KiyoOffers::
	msgbox MountMortarB1F_Text_MasterOffer, MSGBOX_DEFAULT
	setflag FLAG_DITTO_MASTER_OFFERED
	return

MountMortarB1F_KiyoTakesAll::
	goto_if_set FLAG_DITTO_MASTER_TAKES_ALL, MountMortarB1F_KiyoReturn
	msgbox MountMortarB1F_Text_MasterTakesAll, MSGBOX_DEFAULT
	setflag FLAG_DITTO_MASTER_TAKES_ALL
	return

MountMortarB1F_KiyoReturn::
	return

MountMortarB1F_KiyoEgg::
	msgbox MountMortarB1F_Text_MasterEgg, MSGBOX_DEFAULT
	release
	end

MountMortarB1F_KiyoOther::
	msgbox MountMortarB1F_Text_MasterOther, MSGBOX_DEFAULT
	release
	end

MountMortarB1F_KiyoTooHigh::
	msgbox MountMortarB1F_Text_MasterTooHigh, MSGBOX_DEFAULT
	release
	end

MountMortarB1F_KiyoDone::
	msgbox MountMortarB1F_Text_MasterDone, MSGBOX_DEFAULT
	release
	end

MountMortarB1F_KiyoMasterEnd::
	closemessage
	release
	end

@ Project Ditto: NEW LINES, approved by Sasha 2026-12-26 except MasterFirst and MasterEgg (for review)
MountMortarB1F_Text_MasterOffer:
	.string "You again.\n"
	.string "I have thought about our battle.\p"
	.string "You won because your POKéMON\n"
	.string "trusted you.\l"
	.string "That can be sharpened.\p"
	.string "I will train one POKéMON.\n"
	.string "One. I am a poor teacher of crowds.$"

MountMortarB1F_Text_MasterWho:
	.string "Who will it be?$"

MountMortarB1F_Text_MasterFirst:
	.string "{STR_VAR_1}, and no other after it.\n"
	.string "Is that your choice?$"

MountMortarB1F_Text_MasterWhat:
	.string "{STR_VAR_1}. Good eyes.\n"
	.string "What does it lack?$"

MountMortarB1F_Text_MasterStart:
	.string "Five bouts, one against one.\n"
	.string "You stand there and say nothing\l"
	.string "but its moves. No bag.\p"
	.string "Hwaaarggh!$"

MountMortarB1F_Text_MasterAgain:
	.string "Breathe. Again.$"

MountMortarB1F_Text_MasterLast:
	.string "This one beats me, too.$"

MountMortarB1F_Text_MasterLost:
	.string "Enough.\n"
	.string "It knows now where it breaks.\p"
	.string "Come back, and we start over.$"

MountMortarB1F_Text_MasterSilence:
	.string "…$"

MountMortarB1F_Text_MasterWon:
	.string "I have nothing left to show it.\n"
	.string "Nobody has, not in this.$"

MountMortarB1F_Text_MasterStatPerfect:
	.string "I can add nothing to that.$"

MountMortarB1F_Text_MasterOther:
	.string "No. I have a pupil.$"

MountMortarB1F_Text_MasterTooHigh:
	.string "It is past me.\n"
	.string "There is no lesson in that here.$"

MountMortarB1F_Text_MasterDone:
	.string "Look at it.\n"
	.string "I should be asking it for lessons.$"

MountMortarB1F_Text_MasterEgg:
	.string "That one has to hatch first.$"

MountMortarB1F_Text_MasterTakesAll:
	.string "CHAMPION, they tell me.\n"
	.string "Then I will stop holding back.\p"
	.string "Bring me anyone.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MountMortarB1F, translated by tools/ditto/import_crystal_events.py.

MountMortarB1F_MapScripts::
	.byte 0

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
