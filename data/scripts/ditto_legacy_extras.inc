@ Project Ditto: small extras taken from Emerald Legacy (docs/ditto/legacy_audit.md): the berry
@ seller, the egg-move teacher, and prize Pokemon for contest paintings and the Trick House.
@ Tests: kleg_xt_*.

@ ---- The berry seller in the PRETTY PETAL flower shop: SITRUS and LUM once NORMAN is beaten ----

DittoLegacy_EventScript_BerrySeller::
	lock
	faceplayer
	message DittoLegacy_Text_BerrySeller
	waitmessage
	goto_if_set FLAG_BADGE05_GET, DittoLegacy_EventScript_BerrySellerAll
	pokemart DittoLegacy_Mart_Berries
	goto DittoLegacy_EventScript_BerrySellerBye

DittoLegacy_EventScript_BerrySellerAll::
	pokemart DittoLegacy_Mart_BerriesAll
DittoLegacy_EventScript_BerrySellerBye::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
DittoLegacy_Mart_Berries:
	.2byte ITEM_ORAN_BERRY
	.2byte ITEM_CHERI_BERRY
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_PECHA_BERRY
	.2byte ITEM_RAWST_BERRY
	.2byte ITEM_ASPEAR_BERRY
	.2byte ITEM_PERSIM_BERRY
	.2byte ITEM_LEPPA_BERRY
	pokemartlistend

	.align 2
DittoLegacy_Mart_BerriesAll:
	.2byte ITEM_SITRUS_BERRY
	.2byte ITEM_LUM_BERRY
	.2byte ITEM_ORAN_BERRY
	.2byte ITEM_CHERI_BERRY
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_PECHA_BERRY
	.2byte ITEM_RAWST_BERRY
	.2byte ITEM_ASPEAR_BERRY
	.2byte ITEM_PERSIM_BERRY
	.2byte ITEM_LEPPA_BERRY
	pokemartlistend

DittoLegacy_Text_BerrySeller:
	.string "We pick BERRIES every morning.\n"
	.string "Would you like some?$"

@ ---- The egg-move teacher in the MOVE TUTOR's house, FALLARBOR ----

DittoLegacy_EventScript_EggMoveTeacher::
	lock
	faceplayer
	msgbox DittoLegacy_Text_EggTeacherIntro, MSGBOX_DEFAULT
	checkitem ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, DittoLegacy_EventScript_EggTeacherNoScale
	msgbox DittoLegacy_Text_EggTeacherAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoLegacy_EventScript_EggTeacherNoScale
	special DittoEggMoveTeacherOn
DittoLegacy_EventScript_EggTeacherChooseMon::
	msgbox DittoLegacy_Text_EggTeacherWhichMon, MSGBOX_DEFAULT
	special ChooseMonForMoveRelearner
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, DittoLegacy_EventScript_EggTeacherStop
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, DittoLegacy_EventScript_EggTeacherIsEgg
	goto_if_eq VAR_0x8005, 0, DittoLegacy_EventScript_EggTeacherNoMove
	msgbox DittoLegacy_Text_EggTeacherWhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_0x8004, 0, DittoLegacy_EventScript_EggTeacherChooseMon
	special DittoEggMoveTeacherOff
	removeitem ITEM_HEART_SCALE
	msgbox DittoLegacy_Text_EggTeacherDone, MSGBOX_DEFAULT
	release
	end

DittoLegacy_EventScript_EggTeacherIsEgg::
	msgbox DittoLegacy_Text_EggTeacherIsEgg, MSGBOX_DEFAULT
	goto DittoLegacy_EventScript_EggTeacherChooseMon

DittoLegacy_EventScript_EggTeacherNoMove::
	msgbox DittoLegacy_Text_EggTeacherNoMove, MSGBOX_DEFAULT
	goto DittoLegacy_EventScript_EggTeacherChooseMon

DittoLegacy_EventScript_EggTeacherStop::
	special DittoEggMoveTeacherOff
DittoLegacy_EventScript_EggTeacherNoScale::
	msgbox DittoLegacy_Text_EggTeacherComeBack, MSGBOX_DEFAULT
	release
	end

DittoLegacy_Text_EggTeacherIntro:
	.string "My husband knows what POKéMON\n"
	.string "forget. I know what they could have\l"
	.string "been born with!$"

DittoLegacy_Text_EggTeacherAsk:
	.string "For one HEART SCALE, I'll teach\n"
	.string "a POKéMON a move that is usually\l"
	.string "passed on in the EGG. Shall I?$"

DittoLegacy_Text_EggTeacherWhichMon:
	.string "Which POKéMON shall I teach?$"

DittoLegacy_Text_EggTeacherWhichMove:
	.string "Which move would you like?$"

DittoLegacy_Text_EggTeacherDone:
	.string "There! As if it had hatched with it.\p"
	.string "And a lovely HEART SCALE for me.$"

DittoLegacy_Text_EggTeacherIsEgg:
	.string "That one hasn't hatched yet, dear.$"

DittoLegacy_Text_EggTeacherNoMove:
	.string "There's no EGG move left that\n"
	.string "I could teach that POKéMON.$"

DittoLegacy_Text_EggTeacherComeBack:
	.string "Come back with a HEART SCALE\n"
	.string "if you change your mind.$"

@ ---- Prizes ----

DittoLegacy_EventScript_Return::
	return

@ Gives the species in VAR_0x8009 at level 80. VAR_0x800A: what givemon answered.
DittoLegacy_EventScript_GiveMon::
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8009
	givemon VAR_0x8009, 80
	copyvar VAR_0x800A, VAR_RESULT
	goto_if_eq VAR_0x800A, MON_CANT_GIVE, DittoLegacy_EventScript_NoRoom
	playfanfare MUS_OBTAIN_ITEM
	bufferspeciesname STR_VAR_2, VAR_0x8009
	message DittoLegacy_Text_ObtainedMon
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_0x800A, MON_GIVEN_TO_PC, DittoLegacy_EventScript_GaveToPC
	goto_if_eq VAR_RESULT, NO, DittoLegacy_EventScript_Return
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	return

DittoLegacy_EventScript_GaveToPC::
	call_if_eq VAR_RESULT, YES, Common_EventScript_NameReceivedBoxMon
	call Common_EventScript_TransferredToPC
	return

DittoLegacy_EventScript_NoRoom::
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	return

DittoLegacy_Text_ObtainedMon:
	.string "{PLAYER} obtained a {STR_VAR_2}!$"

@ The LILYCOVE MUSEUM's curator: a Pokemon for each painting (a MASTER RANK win of 800 or more).
DittoLegacy_EventScript_ContestPrizes::
	call_if_set FLAG_COOL_PAINTING_MADE, DittoLegacy_EventScript_PrizeCool
	call_if_set FLAG_BEAUTY_PAINTING_MADE, DittoLegacy_EventScript_PrizeBeauty
	call_if_set FLAG_CUTE_PAINTING_MADE, DittoLegacy_EventScript_PrizeCute
	call_if_set FLAG_SMART_PAINTING_MADE, DittoLegacy_EventScript_PrizeSmart
	call_if_set FLAG_TOUGH_PAINTING_MADE, DittoLegacy_EventScript_PrizeTough
	return

DittoLegacy_EventScript_PrizeCool::
	goto_if_set FLAG_DITTO_PRIZE_COOL, DittoLegacy_EventScript_Return
	setvar VAR_0x8009, SPECIES_SLAKING
	bufferspeciesname STR_VAR_1, SPECIES_SLAKING
	msgbox DittoLegacy_Text_PrizeCool, MSGBOX_DEFAULT
	call DittoLegacy_EventScript_GiveMon
	goto_if_eq VAR_0x800A, MON_CANT_GIVE, DittoLegacy_EventScript_Return
	setflag FLAG_DITTO_PRIZE_COOL
	return

DittoLegacy_EventScript_PrizeBeauty::
	goto_if_set FLAG_DITTO_PRIZE_BEAUTY, DittoLegacy_EventScript_Return
	setvar VAR_0x8009, SPECIES_MILOTIC
	bufferspeciesname STR_VAR_1, SPECIES_MILOTIC
	msgbox DittoLegacy_Text_PrizeBeauty, MSGBOX_DEFAULT
	call DittoLegacy_EventScript_GiveMon
	goto_if_eq VAR_0x800A, MON_CANT_GIVE, DittoLegacy_EventScript_Return
	setflag FLAG_DITTO_PRIZE_BEAUTY
	return

DittoLegacy_EventScript_PrizeCute::
	goto_if_set FLAG_DITTO_PRIZE_CUTE, DittoLegacy_EventScript_Return
	setvar VAR_0x8009, SPECIES_DELCATTY
	bufferspeciesname STR_VAR_1, SPECIES_DELCATTY
	msgbox DittoLegacy_Text_PrizeCute, MSGBOX_DEFAULT
	call DittoLegacy_EventScript_GiveMon
	goto_if_eq VAR_0x800A, MON_CANT_GIVE, DittoLegacy_EventScript_Return
	setflag FLAG_DITTO_PRIZE_CUTE
	return

DittoLegacy_EventScript_PrizeSmart::
	goto_if_set FLAG_DITTO_PRIZE_SMART, DittoLegacy_EventScript_Return
	setvar VAR_0x8009, SPECIES_GARDEVOIR
	bufferspeciesname STR_VAR_1, SPECIES_GARDEVOIR
	msgbox DittoLegacy_Text_PrizeSmart, MSGBOX_DEFAULT
	call DittoLegacy_EventScript_GiveMon
	goto_if_eq VAR_0x800A, MON_CANT_GIVE, DittoLegacy_EventScript_Return
	setflag FLAG_DITTO_PRIZE_SMART
	return

DittoLegacy_EventScript_PrizeTough::
	goto_if_set FLAG_DITTO_PRIZE_TOUGH, DittoLegacy_EventScript_Return
	setvar VAR_0x8009, SPECIES_AGGRON
	bufferspeciesname STR_VAR_1, SPECIES_AGGRON
	msgbox DittoLegacy_Text_PrizeTough, MSGBOX_DEFAULT
	call DittoLegacy_EventScript_GiveMon
	goto_if_eq VAR_0x800A, MON_CANT_GIVE, DittoLegacy_EventScript_Return
	setflag FLAG_DITTO_PRIZE_TOUGH
	return

DittoLegacy_Text_PrizeCool:
	.string "Your painting of true COOLNESS hangs\n"
	.string "here for all to see!\p"
	.string "An admirer left this {STR_VAR_1} for\n"
	.string "the TRAINER who won it. Please!$"

DittoLegacy_Text_PrizeBeauty:
	.string "Your painting of true BEAUTY hangs\n"
	.string "here for all to see!\p"
	.string "An admirer left this {STR_VAR_1} for\n"
	.string "the TRAINER who won it. Please!$"

DittoLegacy_Text_PrizeCute:
	.string "Your painting of true CUTENESS hangs\n"
	.string "here for all to see!\p"
	.string "An admirer left this {STR_VAR_1} for\n"
	.string "the TRAINER who won it. Please!$"

DittoLegacy_Text_PrizeSmart:
	.string "Your painting of true SMARTNESS hangs\n"
	.string "here for all to see!\p"
	.string "An admirer left this {STR_VAR_1} for\n"
	.string "the TRAINER who won it. Please!$"

DittoLegacy_Text_PrizeTough:
	.string "Your painting of true TOUGHNESS hangs\n"
	.string "here for all to see!\p"
	.string "An admirer left this {STR_VAR_1} for\n"
	.string "the TRAINER who won it. Please!$"

@ The TRICK MASTER's last puzzle: an EEVEE besides the tent.
DittoLegacy_EventScript_TrickMasterEevee::
	msgbox DittoLegacy_Text_TrickMasterEevee, MSGBOX_DEFAULT
	setvar VAR_0x8009, SPECIES_EEVEE
	call DittoLegacy_EventScript_GiveMon
	return

DittoLegacy_Text_TrickMasterEevee:
	.string "One thing more! My assistant finds\n"
	.string "every trick I set. It would be happier\l"
	.string "with you. Take good care of EEVEE!$"
