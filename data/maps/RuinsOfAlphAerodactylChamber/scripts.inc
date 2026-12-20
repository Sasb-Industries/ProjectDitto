@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphAerodactylChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphAerodactylChamberCheckWallScene, SCENE_RUINSOFALPHAERODACTYLCHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphAerodactylChamberNoopScene, SCENE_RUINSOFALPHAERODACTYLCHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphAerodactylChamberHiddenDoorsCallback

RuinsOfAlphAerodactylChamber_MapScripts::
	.byte 0

RuinsOfAlphAerodactylChamber_AncientReplica::
	msgbox RuinsOfAlphAerodactylChamber_AncientReplicaText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special UnownPuzzle; Crystal RuinsOfAlphAerodactylChamberPuzzle)
RuinsOfAlphAerodactylChamber_Puzzle::
	end

RuinsOfAlphAerodactylChamber_DescriptionSign::
	msgbox RuinsOfAlphAerodactylChamber_DescriptionText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphAerodactylChamberWallPatternLeft)
RuinsOfAlphAerodactylChamber_WallPatternLeft::
	msgbox RuinsOfAlphAerodactylChamber_WallPatternLeftText_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphAerodactylChamberWallPatternRight)
RuinsOfAlphAerodactylChamber_WallPatternRight::
	msgbox RuinsOfAlphAerodactylChamber_WallPatternRightText_Placeholder, MSGBOX_SIGN
	end

RuinsOfAlphAerodactylChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"

RuinsOfAlphAerodactylChamber_DescriptionText:
	.string "This flying POKé MON attacked its prey\n"
	.string "with saw-like fangs.$"

RuinsOfAlphAerodactylChamber_WallPatternLeftText_Placeholder:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphAerodactylChamber_WallPatternRightText_Placeholder:
	.string "Patterns appeared on the walls…$"
@ END ditto:import_crystal_events
