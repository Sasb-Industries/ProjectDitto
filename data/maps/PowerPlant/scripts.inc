@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PowerPlant, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PowerPlant_OnResume; MAP_SCRIPT_ON_TRANSITION PowerPlant_OnTransition

PowerPlant_MapScripts::
	.byte 0

PowerPlant_EventScript_ItemMaxPotion::
	finditem ITEM_MAX_POTION
	end

PowerPlant_EventScript_ItemTM17::
	finditem ITEM_TM17
	end

PowerPlant_EventScript_ItemTM25::
	finditem ITEM_TM25
	end

PowerPlant_EventScript_ItemThunderStone::
	finditem ITEM_THUNDER_STONE
	end

PowerPlant_EventScript_ItemElixir::
	finditem ITEM_ELIXIR
	end

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed PowerPlant_EventScript_Zapdos)
PowerPlant_EventScript_Zapdos::
	msgbox PowerPlant_Text_Gyaoo_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed PowerPlant_EventScript_Electrode2)
PowerPlant_EventScript_Electrode2::
	end

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed PowerPlant_EventScript_Electrode1)
PowerPlant_EventScript_Electrode1::
	end

PowerPlant_Text_Gyaoo_Placeholder:
	.string "Gyaoo!$"
@ END ditto:import_frlg_events
