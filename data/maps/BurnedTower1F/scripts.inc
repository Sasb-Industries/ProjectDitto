BurnedTower1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BurnedTower1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): BurnedTower1FMeetEusineScene, SCENE_BURNEDTOWER1F_MEET_EUSINE
@ Crystal scene script not ported (story state): BurnedTower1FNoop1Scene, SCENE_BURNEDTOWER1F_RIVAL_BATTLE
@ Crystal scene script not ported (story state): BurnedTower1FNoop2Scene, SCENE_BURNEDTOWER1F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, BurnedTower1FHoleAndLadderCallback
@ Crystal trigger not placed: (11, 9) SCENE_BURNEDTOWER1F_RIVAL_BATTLE -> BurnedTowerRivalBattleScript

BurnedTower1F_EusineScript::
	msgbox BurnedTower1F_EusineText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal ObjectEvent)
BurnedTower1F_ObjectEvent::
	end

BurnedTower1F_MortyScript::
	msgbox BurnedTower1F_MortyText, MSGBOX_NPC
	end

BurnedTower1F_HPUp::
	finditem ITEM_HP_UP
	end

BurnedTower1F_EusineText:
	.string "EUSINE: I heard that SUICUNE is in\p"
	.string "this BURNED TOWER, so I came to look.\p"
	.string "But where exactly could it be?$"

BurnedTower1F_MortyText:
	.string "MORTY: ECRUTEAK's GYM LEADER has to\p"
	.string "study what are said to be the\p"
	.string "legendary POKéMON --SUICUNE, ENTEI\n"
	.string "and RAIKOU.\p"
	.string "EUSINE is here, so I've decided to\p"
	.string "investigate the TOWER with him.$"
@ END ditto:import_crystal_events
