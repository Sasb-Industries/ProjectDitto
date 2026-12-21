
@ ---- Area 2 (Project Ditto): the sliding-tile puzzles are NOT built (see the Puzzle stubs in this map), so the scientist
@ can only say his "puzzle not solved" line.
RuinsOfAlphKabutoChamber_ScientistScript::
	lock
	faceplayer
	msgbox RuinsOfAlphKabutoChamber_Text_RuinsOfAlphKabutoChamberScientistCrypticText, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphKabutoChamber_Text_RuinsOfAlphKabutoChamberScientistCrypticText:
	.string "Recently, strange, cryptic patterns\n"
	.string "have appeared.\p"
	.string "It's odd. They weren't here a little\n"
	.string "while ago…\p"
	.string "You should take a look at the walls.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphKabutoChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphKabutoChamberCheckWallScene, SCENE_RUINSOFALPHKABUTOCHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphKabutoChamberNoopScene, SCENE_RUINSOFALPHKABUTOCHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphKabutoChamberHiddenDoorsCallback

RuinsOfAlphKabutoChamber_MapScripts::
	.byte 0

RuinsOfAlphKabutoChamber_ReceptionistScript::
	msgbox RuinsOfAlphKabutoChamber_ReceptionistText, MSGBOX_NPC
	end

RuinsOfAlphKabutoChamber_AncientReplica::
	msgbox RuinsOfAlphKabutoChamber_AncientReplicaText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special UnownPuzzle; Crystal RuinsOfAlphKabutoChamberPuzzle)
RuinsOfAlphKabutoChamber_Puzzle::
	end

RuinsOfAlphKabutoChamber_DescriptionSign::
	msgbox RuinsOfAlphKabutoChamber_DescriptionText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphKabutoChamberWallPatternLeft)
RuinsOfAlphKabutoChamber_WallPatternLeft::
	msgbox RuinsOfAlphKabutoChamber_WallPatternLeftText_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DisplayUnownWords; Crystal RuinsOfAlphKabutoChamberWallPatternRight)
RuinsOfAlphKabutoChamber_WallPatternRight::
	msgbox RuinsOfAlphKabutoChamber_WallPatternRightText_Placeholder, MSGBOX_SIGN
	end

RuinsOfAlphKabutoChamber_ReceptionistText:
	.string "Welcome to this chamber.\p"
	.string "There are sliding panels that depict a\n"
	.string "POKéMON drawn by the ancients.\p"
	.string "Slide the panels around to form the\n"
	.string "picture.\p"
	.string "To the right is a description of the\n"
	.string "POKéMON.\p"
	.string "Scientists in the back are examining\n"
	.string "some newly found patterns.$"

RuinsOfAlphKabutoChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKé MON.$"

RuinsOfAlphKabutoChamber_DescriptionText:
	.string "A POKéMON that hid on the sea floor.\p"
	.string "Eyes on its back scanned the area.$"

RuinsOfAlphKabutoChamber_WallPatternLeftText_Placeholder:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphKabutoChamber_WallPatternRightText_Placeholder:
	.string "Patterns appeared on the walls…$"
@ END ditto:import_crystal_events
