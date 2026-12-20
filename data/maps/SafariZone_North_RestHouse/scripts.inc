@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SafariZone_North_RestHouse, translated by tools/ditto/import_frlg_events.py.

SafariZone_North_RestHouse_MapScripts::
	.byte 0

SafariZone_North_RestHouse_EventScript_Gentleman::
	msgbox SafariZone_East_Text_MyEeveeEvolvedIntoFlareon, MSGBOX_NPC
	end

SafariZone_North_RestHouse_EventScript_Scientist::
	msgbox SafariZone_East_Text_KeepAnyItemFoundOnSafari, MSGBOX_NPC
	end

SafariZone_North_RestHouse_EventScript_Fisher::
	msgbox SafariZone_East_Text_PrizeInDeepestPartOfSafariZone, MSGBOX_NPC
	end

SafariZone_North_RestHouse_EventScript_BaldingMan::
	lock
	faceplayer
	msgbox SafariZone_West_Text_KogaPatrolsSafariEverySoOften
	release
	end
@ END ditto:import_frlg_events
