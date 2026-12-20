@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_1F_Room7, translated by tools/ditto/import_frlg_events.py.

SSAnne_1F_Room7_MapScripts::
	.byte 0

SSAnne_1F_Room7_EventScript_Thomas::
	trainerbattle_single TRAINER_KANTO_GENTLEMAN_THOMAS, SSAnne_1F_Room7_Text_ThomasIntro, SSAnne_1F_Room7_Text_ThomasDefeat
	msgbox SSAnne_1F_Room7_Text_ThomasPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_1F_Room7_Text_ThomasIntro:
	.string "I am but a solitary traveler…\p"
	.string "My sole companions and friends are\n"
	.string "POKéMON I caught on my journeys…$"

SSAnne_1F_Room7_Text_ThomasDefeat:
	.string "My, my friends…$"

SSAnne_1F_Room7_Text_ThomasPostBattle:
	.string "You should be nice to friends!$"
@ END ditto:import_frlg_events
