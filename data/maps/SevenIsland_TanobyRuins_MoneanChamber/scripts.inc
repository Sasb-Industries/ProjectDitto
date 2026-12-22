@ Project Ditto: as FireRed, the ruins stay dim, with no Unown, until the Tanoby Key is solved.
SevenIsland_TanobyRuins_MoneanChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TanobyRuins_MoneanChamber_OnTransition
	.byte 0

SevenIsland_TanobyRuins_MoneanChamber_OnTransition::
	call EventScript_DittoTryDarkenRuins
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_TanobyRuins_MoneanChamber, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SevenIsland_TanobyRuins_MoneanChamber_OnTransition
@ END ditto:import_frlg_events
