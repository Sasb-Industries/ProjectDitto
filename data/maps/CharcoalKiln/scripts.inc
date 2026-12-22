
@ ---- Area 2 hand scripts (Project Ditto).
@ Crystal's CharcoalKilnBoss: his three lines follow the Slowpoke Well and the CUT gift.
CharcoalKiln_Boss::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_CUT_GIFT, CharcoalKiln_Boss_GotCut
	goto_if_set FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED, CharcoalKiln_Boss_Saved
	msgbox CharcoalKiln_Text_CharcoalKilnBossText1, MSGBOX_DEFAULT
	release
	end

CharcoalKiln_Boss_Saved::
	msgbox CharcoalKiln_Text_CharcoalKilnBossText2, MSGBOX_DEFAULT
	release
	end

CharcoalKiln_Boss_GotCut::
	msgbox CharcoalKiln_Text_CharcoalKilnBossText3, MSGBOX_DEFAULT
	release
	end

@ Crystal's CharcoalKilnApprentice: once the Charcoal Master has been thanked, he gives CHARCOAL.
CharcoalKiln_Apprentice::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_CHARCOAL, CharcoalKiln_Apprentice_Coolest
	goto_if_set FLAG_JOHTO_A2_GOT_CUT_GIFT, CharcoalKiln_Apprentice_Thanks
	msgbox CharcoalKiln_Text_CharcoalKilnApprenticeText1, MSGBOX_DEFAULT
	release
	end

CharcoalKiln_Apprentice_Thanks::
	msgbox CharcoalKiln_Text_CharcoalKilnApprenticeText2, MSGBOX_DEFAULT
	checkitemspace ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, FALSE, CharcoalKiln_Apprentice_NoRoom
	giveitem ITEM_CHARCOAL
	setflag FLAG_JOHTO_A2_GOT_CHARCOAL
	release
	end

CharcoalKiln_Apprentice_NoRoom::
	msgbox CharcoalKiln_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

CharcoalKiln_Apprentice_Coolest::
	msgbox CharcoalKiln_Text_CharcoalKilnApprenticeText3, MSGBOX_DEFAULT
	release
	end

@ Crystal's CharcoalKilnRadio: the radio is dropped, so it is a line of text.
CharcoalKiln_Radio::
	msgbox CharcoalKiln_Text_Radio, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review
CharcoalKiln_Text_Radio:
	.string "A radio is playing soft music.$"

@ Project Ditto: NEW LINE for Sasha's review
CharcoalKiln_Text_NoRoom:
	.string "Your BAG is full.\n"
	.string "Make some room and come back.$"

CharcoalKiln_Text_CharcoalKilnBossText1:
	.string "All the SLOWPOKE have disappeared from\n"
	.string "the town.\p"
	.string "The forest's protector may be angry\n"
	.string "with us…\p"
	.string "It may be a bad omen. We should stay in.$"

CharcoalKiln_Text_CharcoalKilnBossText2:
	.string "The SLOWPOKE have returned…\p"
	.string "But my APPRENTICE hasn't come back\n"
	.string "from ILEX FOREST.\p"
	.string "Where in the world is that lazy guy?$"

CharcoalKiln_Text_CharcoalKilnBossText3:
	.string "You chased off TEAM ROCKET and went to\n"
	.string "ILEX FOREST alone?\p"
	.string "That takes guts! I like that. Come train\n"
	.string "with us.$"

CharcoalKiln_Text_CharcoalKilnApprenticeText1:
	.string "Where have all the SLOWPOKE gone?\p"
	.string "Are they out playing somewhere?$"

CharcoalKiln_Text_CharcoalKilnApprenticeText2:
	.string "I'm sorry--I forgot to thank you.\p"
	.string "This is CHARCOAL that I made.\p"
	.string "Fire-type POKéMON would be happy to\n"
	.string "hold that.$"

CharcoalKiln_Text_CharcoalKilnApprenticeText3:
	.string "The SLOWPOKE came back, and you even\n"
	.string "found FARFETCH'D.\p"
	.string "You're the coolest, man!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CharcoalKiln, translated by tools/ditto/import_crystal_events.py.

CharcoalKiln_MapScripts::
	.byte 0

CharcoalKiln_Farfetchd::
	lock
	faceplayer
	playmoncry SPECIES_FARFETCHD, CRY_MODE_NORMAL
	msgbox CharcoalKiln_FarfetchdText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CharcoalKiln_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

CharcoalKiln_FarfetchdText:
	.string "FARFETCH'D: Kwaa!$"
@ END ditto:import_crystal_events
