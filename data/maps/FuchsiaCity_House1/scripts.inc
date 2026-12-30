@ Project Ditto: hints at the WARDEN's lost GOLD TEETH (Sasha, 2026-12-30); a second line once he has them back.
FuchsiaCity_House1_EventScript_Woman::
	lock
	faceplayer
	checkitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_House1_EventScript_WomanAfter
	checkpcitem ITEM_HM_STRENGTH
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_House1_EventScript_WomanAfter
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox FuchsiaCity_House1_Text_WardenCameForTea, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_House1_EventScript_WomanAfter::
	msgbox FuchsiaCity_House1_Text_WardenWontStopTalking, MSGBOX_DEFAULT
	release
	end

FuchsiaCity_House1_Text_WardenCameForTea:
	.string "The SAFARI ZONE's WARDEN came by\n"
	.string "for tea this morning.\p"
	.string "He talked for a whole hour, and\n"
	.string "I didn't catch a single word.\p"
	.string "It's a shame. He used to have\n"
	.string "such a dazzling golden smile.$"

FuchsiaCity_House1_Text_WardenWontStopTalking:
	.string "The WARDEN came by for tea again.\p"
	.string "I can understand him now…\n"
	.string "but he never stops talking!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FuchsiaCity_House1, translated by tools/ditto/import_frlg_events.py.

FuchsiaCity_House1_MapScripts::
	.byte 0

FuchsiaCity_House1_EventScript_OldMan::
	lock
	faceplayer
	msgbox FuchsiaCity_House1_Text_BillIsMyGrandson
	release
	end

FuchsiaCity_House1_EventScript_LittleBoy::
	msgbox FuchsiaCity_House1_Text_BillFilesHisOwnMonData, MSGBOX_NPC
	end

FuchsiaCity_House1_Text_BillIsMyGrandson:
	.string "Hmm?\n"
	.string "You've met BILL?\p"
	.string "He's my grandson!\p"
	.string "He always liked collecting things,\n"
	.string "even as a child!$"

FuchsiaCity_House1_Text_BillFilesHisOwnMonData:
	.string "BILL files his own POKéMON data on\n"
	.string "his PC.\p"
	.string "Did he show you?$"
@ END ditto:import_frlg_events
