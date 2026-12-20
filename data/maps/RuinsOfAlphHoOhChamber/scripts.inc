@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphHoOhChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphHoOhChamberCheckWallScene, SCENE_RUINSOFALPHHOOHCHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphHoOhChamberNoopScene, SCENE_RUINSOFALPHHOOHCHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphHoOhChamberHiddenDoorsCallback

RuinsOfAlphHoOhChamber_MapScripts::
	.byte 0

RuinsOfAlphHoOhChamber_AncientReplica::
	msgbox RuinsOfAlphHoOhChamber_AncientReplicaText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special UnownPuzzle; Crystal RuinsOfAlphHoOhChamberPuzzle)
RuinsOfAlphHoOhChamber_Puzzle::
	end

RuinsOfAlphHoOhChamber_DescriptionSign::
	msgbox RuinsOfAlphHoOhChamber_DescriptionText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphHoOhChamberWallPatternLeft)
RuinsOfAlphHoOhChamber_WallPatternLeft::
	msgbox RuinsOfAlphHoOhChamber_WallPatternLeftText_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphHoOhChamberWallPatternRight)
RuinsOfAlphHoOhChamber_WallPatternRight::
	msgbox RuinsOfAlphHoOhChamber_WallPatternRightText_Placeholder, MSGBOX_SIGN
	end

RuinsOfAlphHoOhChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"

RuinsOfAlphHoOhChamber_DescriptionText:
	.string "A POKéMON that flew gracefully on\n"
	.string "rainbow-colored wings.$"

RuinsOfAlphHoOhChamber_WallPatternLeftText_Placeholder:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphHoOhChamber_WallPatternRightText_Placeholder:
	.string "Patterns appeared on the walls…$"
@ END ditto:import_crystal_events
