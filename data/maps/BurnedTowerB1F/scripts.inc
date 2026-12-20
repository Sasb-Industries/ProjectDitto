BurnedTowerB1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BurnedTowerB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): BurnedTowerB1FNoop1Scene, SCENE_BURNEDTOWERB1F_RELEASE_THE_BEASTS
@ Crystal scene script not ported (story state): BurnedTowerB1FNoop2Scene, SCENE_BURNEDTOWERB1F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, BurnedTowerB1FLadderCallback
@ Crystal trigger not placed: (10, 6) SCENE_BURNEDTOWERB1F_RELEASE_THE_BEASTS -> ReleaseTheBeasts

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
BurnedTowerB1F_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal BurnedTowerB1FEusine)
BurnedTowerB1F_Eusine::
	msgbox BurnedTowerB1F_EusineText_Placeholder, MSGBOX_NPC
	end

BurnedTowerB1F_EusineText_Placeholder:
	.string "EUSINE: I dug a hole here, too…$"
@ END ditto:import_crystal_events
