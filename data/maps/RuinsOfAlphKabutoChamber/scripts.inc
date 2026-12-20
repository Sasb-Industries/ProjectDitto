RuinsOfAlphKabutoChamber_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphKabutoChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphKabutoChamberCheckWallScene, SCENE_RUINSOFALPHKABUTOCHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphKabutoChamberNoopScene, SCENE_RUINSOFALPHKABUTOCHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphKabutoChamberHiddenDoorsCallback

RuinsOfAlphKabutoChamber_ReceptionistScript::
	msgbox RuinsOfAlphKabutoChamber_ReceptionistText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal RuinsOfAlphKabutoChamberScientistScript)
RuinsOfAlphKabutoChamber_ScientistScript::
	msgbox RuinsOfAlphKabutoChamber_ScientistTremorText_Placeholder, MSGBOX_NPC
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
	.string "There are sliding panels that depict\p"
	.string "a POKéMON drawn by the ancients.\p"
	.string "Slide the panels around to form the\n"
	.string "picture.\p"
	.string "To the right is a description of the\n"
	.string "POKéMON.\p"
	.string "Scientists in the back are examining\p"
	.string "some newly found patterns.$"

RuinsOfAlphKabutoChamber_ScientistTremorText_Placeholder:
	.string "That tremor was pretty scary!$"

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
