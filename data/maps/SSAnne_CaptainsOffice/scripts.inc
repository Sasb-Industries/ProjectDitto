@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_CaptainsOffice, translated by tools/ditto/import_frlg_events.py.

SSAnne_CaptainsOffice_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed SSAnne_CaptainsOffice_EventScript_Captain)
SSAnne_CaptainsOffice_EventScript_Captain::
	msgbox SSAnne_CaptainsOffice_Text_CaptainIFeelSeasick_Placeholder, MSGBOX_NPC
	end

SSAnne_CaptainsOffice_EventScript_Book::
	msgbox SSAnne_CaptainsOffice_Text_HowToConquerSeasickness, MSGBOX_SIGN
	end

SSAnne_CaptainsOffice_EventScript_TrashCan::
	msgbox SSAnne_CaptainsOffice_Text_YuckShouldntHaveLooked, MSGBOX_SIGN
	end

SSAnne_CaptainsOffice_Text_CaptainIFeelSeasick_Placeholder:
	.string "CAPTAIN: Ooargh…\n"
	.string "I feel hideous…\l"
	.string "Urrp! Seasick…$"

SSAnne_CaptainsOffice_Text_HowToConquerSeasickness:
	.string "How to Conquer Seasickness…\n"
	.string "The CAPTAIN's reading this!$"

SSAnne_CaptainsOffice_Text_YuckShouldntHaveLooked:
	.string "Yuck!\n"
	.string "Shouldn't have looked!$"
@ END ditto:import_frlg_events
