@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakTinTowerEntrance, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): EcruteakTinTowerEntranceNoop1Scene, SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS
@ Crystal scene script not ported (story state): EcruteakTinTowerEntranceNoop2Scene, SCENE_ECRUTEAKTINTOWERENTRANCE_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, EcruteakTinTowerEntranceInitializeSagesCallback
@ Crystal trigger not placed: (4, 7) SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS -> EcruteakTinTowerEntranceSageBlocksLeft
@ Crystal trigger not placed: (5, 7) SCENE_ECRUTEAKTINTOWERENTRANCE_SAGE_BLOCKS -> EcruteakTinTowerEntranceSageBlocksRight

EcruteakTinTowerEntrance_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: checkitem; Crystal EcruteakTinTowerEntranceSageScript)
EcruteakTinTowerEntrance_SageScript::
	msgbox EcruteakTinTowerEntrance_SageText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal EcruteakTinTowerEntranceWanderingSageScript)
EcruteakTinTowerEntrance_WanderingSageScript::
	msgbox EcruteakTinTowerEntrance_WanderingSageText_Placeholder, MSGBOX_NPC
	end

EcruteakTinTowerEntrance_GrampsScript::
	msgbox EcruteakTinTowerEntrance_GrampsText, MSGBOX_NPC
	end

EcruteakTinTowerEntrance_SageText_Placeholder:
	.string "TIN TOWER is off limits to anyone\n"
	.string "without ECRUTEAK GYM's BADGE.$"

EcruteakTinTowerEntrance_WanderingSageText_Placeholder:
	.string "The TIN TOWER ahead is a nine- tier\n"
	.string "tower of divine beauty.$"

EcruteakTinTowerEntrance_GrampsText:
	.string "Two towers… Two POKéMON…\p"
	.string "But when one burned down, both POKéMON\n"
	.string "flew away, never to return.$"
@ END ditto:import_crystal_events
