@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SixIsland_DottedHole_SapphireRoom, translated by tools/ditto/import_frlg_events.py.

SixIsland_DottedHole_SapphireRoom_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special ShakeScreen; FireRed SixIsland_DottedHole_SapphireRoom_EventScript_Sapphire)
SixIsland_DottedHole_SapphireRoom_EventScript_Sapphire::
	msgbox SixIsland_DottedHole_SapphireRoom_Text_FoundSapphire_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed SixIsland_DottedHole_SapphireRoom_EventScript_BrailleMessage)
SixIsland_DottedHole_SapphireRoom_EventScript_BrailleMessage::
	end

SixIsland_DottedHole_SapphireRoom_Text_FoundSapphire_Placeholder:
	.string "{PLAYER} found a SAPPHIRE!$"
@ END ditto:import_frlg_events
