@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CharcoalKiln, translated by tools/ditto/import_crystal_events.py.

CharcoalKiln_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal CharcoalKilnBoss)
CharcoalKiln_Boss::
	msgbox CharcoalKiln_BossText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal CharcoalKilnApprentice)
CharcoalKiln_Apprentice::
	msgbox CharcoalKiln_ApprenticeText1_Placeholder, MSGBOX_NPC
	end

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

@ Project Ditto placeholder: needs hand script (standard script Radio2Script; Crystal CharcoalKilnRadio)
CharcoalKiln_Radio::
	end

CharcoalKiln_BossText1_Placeholder:
	.string "All the SLOWPOKE have disappeared from\n"
	.string "the town.$"

CharcoalKiln_ApprenticeText1_Placeholder:
	.string "Where have all the SLOWPOKE gone?$"

CharcoalKiln_FarfetchdText:
	.string "FARFETCH'D: Kwaa!$"
@ END ditto:import_crystal_events
