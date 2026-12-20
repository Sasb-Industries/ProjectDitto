@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCave_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION CeruleanCave_1F_OnTransition

CeruleanCave_1F_MapScripts::
	.byte 0

CeruleanCave_1F_EventScript_ItemNugget::
	finditem ITEM_NUGGET
	end

CeruleanCave_1F_EventScript_ItemFullRestore::
	finditem ITEM_FULL_RESTORE
	end

CeruleanCave_1F_EventScript_ItemMaxElixir::
	finditem ITEM_MAX_ELIXIR
	end
@ END ditto:import_frlg_events
