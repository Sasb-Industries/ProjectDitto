@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphOmanyteChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphOmanyteChamberCheckWallScene, SCENE_RUINSOFALPHOMANYTECHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphOmanyteChamberNoopScene, SCENE_RUINSOFALPHOMANYTECHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphOmanyteChamberHiddenDoorsCallback

RuinsOfAlphOmanyteChamber_MapScripts::
	.byte 0

RuinsOfAlphOmanyteChamber_AncientReplica::
	msgbox RuinsOfAlphOmanyteChamber_AncientReplicaText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special UnownPuzzle; Crystal RuinsOfAlphOmanyteChamberPuzzle)
RuinsOfAlphOmanyteChamber_Puzzle::
	end

RuinsOfAlphOmanyteChamber_DescriptionSign::
	msgbox RuinsOfAlphOmanyteChamber_DescriptionText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphOmanyteChamberWallPatternLeft)
RuinsOfAlphOmanyteChamber_WallPatternLeft::
	msgbox RuinsOfAlphOmanyteChamber_WallPatternLeftText_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphOmanyteChamberWallPatternRight)
RuinsOfAlphOmanyteChamber_WallPatternRight::
	msgbox RuinsOfAlphOmanyteChamber_WallPatternRightText_Placeholder, MSGBOX_SIGN
	end

RuinsOfAlphOmanyteChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"

RuinsOfAlphOmanyteChamber_DescriptionText:
	.string "This POKéMON drifted in the sea by\n"
	.string "twisting its ten tentacles.$"

RuinsOfAlphOmanyteChamber_WallPatternLeftText_Placeholder:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphOmanyteChamber_WallPatternRightText_Placeholder:
	.string "Patterns appeared on the walls…$"
@ END ditto:import_crystal_events
