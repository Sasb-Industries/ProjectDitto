@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_B1F_Room3, translated by tools/ditto/import_frlg_events.py.

SSAnne_B1F_Room3_MapScripts::
	.byte 0

SSAnne_B1F_Room3_EventScript_Dylan::
	trainerbattle_single TRAINER_KANTO_SAILOR_DYLAN, SSAnne_B1F_Room3_Text_DylanIntro, SSAnne_B1F_Room3_Text_DylanDefeat
	msgbox SSAnne_B1F_Room3_Text_DylanPostBattle, MSGBOX_AUTOCLOSE
	end

SSAnne_B1F_Room3_EventScript_ItemEther::
	finditem ITEM_ETHER
	end

SSAnne_B1F_Room3_Text_DylanIntro:
	.string "I like feisty kids like you!$"

SSAnne_B1F_Room3_Text_DylanDefeat:
	.string "Argh!\n"
	.string "Lost it!$"

SSAnne_B1F_Room3_Text_DylanPostBattle:
	.string "Sea POKéMON live in deep water.\n"
	.string "You'll need a ROD to fish them up!$"
@ END ditto:import_frlg_events
