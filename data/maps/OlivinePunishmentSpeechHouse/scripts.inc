OlivinePunishmentSpeechHouse_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivinePunishmentSpeechHouse, translated by tools/ditto/import_crystal_events.py.

OlivinePunishmentSpeechHouse_Dad::
	msgbox OlivinePunishmentSpeechHouse_DadText, MSGBOX_NPC
	end

OlivinePunishmentSpeechHouse_Daughter::
	msgbox OlivinePunishmentSpeechHouse_DaughterText, MSGBOX_NPC
	end

OlivinePunishmentSpeechHouse_Bookshelf1::
	goto DittoJohto_EventScript_MagazineBookshelf

OlivinePunishmentSpeechHouse_Bookshelf2::
	goto DittoJohto_EventScript_PictureBookshelf

OlivinePunishmentSpeechHouse_DadText:
	.string "Along the way to CIANWOOD, there\p"
	.string "are four deserted islands.\p"
	.string "Bad kids are taken to the islands as\n"
	.string "punishment!$"

OlivinePunishmentSpeechHouse_DaughterText:
	.string "Whenever I get in trouble, Daddy always\n"
	.string "scares me.$"
@ END ditto:import_crystal_events
