@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphInnerChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphInnerChamberNoopScene, SCENE_RUINSOFALPHINNERCHAMBER_NOOP
@ Crystal scene script not ported (story state): RuinsOfAlphInnerChamberStrangePresenceScene, SCENE_RUINSOFALPHINNERCHAMBER_STRANGE_PRESENCE

RuinsOfAlphInnerChamber_MapScripts::
	.byte 0

RuinsOfAlphInnerChamber_FisherScript::
	msgbox RuinsOfAlphInnerChamber_FisherText, MSGBOX_NPC
	end

RuinsOfAlphInnerChamber_TeacherScript::
	msgbox RuinsOfAlphInnerChamber_TeacherText, MSGBOX_NPC
	end

RuinsOfAlphInnerChamber_GrampsScript::
	msgbox RuinsOfAlphInnerChamber_GrampsText, MSGBOX_NPC
	end

RuinsOfAlphInnerChamber_Statue::
	msgbox RuinsOfAlphInnerChamber_StatueText, MSGBOX_SIGN
	end

RuinsOfAlphInnerChamber_FisherText:
	.string "This is a big room, but there's nothing\n"
	.string "here.$"

RuinsOfAlphInnerChamber_TeacherText:
	.string "This place has a mystical quality to it.\p"
	.string "It feels sort of ethereal even.$"

RuinsOfAlphInnerChamber_GrampsText:
	.string "Ancient buildings are often tombs of\n"
	.string "kings.\p"
	.string "Like the pyramids, for instance.$"

RuinsOfAlphInnerChamber_StatueText:
	.string "It's a replica of an ancient POKé MON.$"
@ END ditto:import_crystal_events
