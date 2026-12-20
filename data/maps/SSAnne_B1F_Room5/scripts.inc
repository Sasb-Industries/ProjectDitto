@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_B1F_Room5, translated by tools/ditto/import_frlg_events.py.

SSAnne_B1F_Room5_MapScripts::
	.byte 0

SSAnne_B1F_Room5_EventScript_Boy::
	msgbox SSAnne_B1F_Room5_Text_MachokeHasStrengthToMoveRocks, MSGBOX_NPC
	end

SSAnne_B1F_Room5_EventScript_Machoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOKE, CRY_MODE_NORMAL
	msgbox SSAnne_B1F_Room5_Text_Machoke
	waitmoncry
	release
	end

SSAnne_B1F_Room5_EventScript_ItemSuperPotion::
	finditem ITEM_SUPER_POTION
	end

SSAnne_B1F_Room5_Text_MachokeHasStrengthToMoveRocks:
	.string "My buddy MACHOKE is super strong!\p"
	.string "He has enough STRENGTH to move\n"
	.string "big rocks!$"

SSAnne_B1F_Room5_Text_Machoke:
	.string "MACHOKE: Gwoh! Goggoh!$"
@ END ditto:import_frlg_events
