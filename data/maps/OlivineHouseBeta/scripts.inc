@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineHouseBeta, translated by tools/ditto/import_crystal_events.py.

OlivineHouseBeta_MapScripts::
	.byte 0

OlivineHouseBeta_TeacherScript::
	msgbox OlivineHouseBeta_TeacherText, MSGBOX_NPC
	end

OlivineHouseBeta_RhydonScript::
	lock
	playmoncry SPECIES_RHYDON, CRY_MODE_NORMAL
	msgbox OlivineHouseBeta_RhydonText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

OlivineHouseBeta_Bookshelf1::
	goto DittoJohto_EventScript_PictureBookshelf

OlivineHouseBeta_Bookshelf2::
	goto DittoJohto_EventScript_MagazineBookshelf

OlivineHouseBeta_TeacherText:
	.string "When my POKéMON got sick, the\p"
	.string "PHARMACIST in ECRUTEAK made some\n"
	.string "medicine for me.$"

OlivineHouseBeta_RhydonText:
	.string "RHYDON: Gugooh!$"
@ END ditto:import_crystal_events
