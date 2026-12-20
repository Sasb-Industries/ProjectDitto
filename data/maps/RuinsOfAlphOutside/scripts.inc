@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphOutside, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphOutsideNoop1Scene, SCENE_RUINSOFALPHOUTSIDE_NOOP
@ Crystal scene script not ported (story state): RuinsOfAlphOutsideNoop2Scene, SCENE_RUINSOFALPHOUTSIDE_GET_UNOWN_DEX
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, RuinsOfAlphOutsideScientistCallback
@ Crystal trigger not placed: (11, 14) SCENE_RUINSOFALPHOUTSIDE_GET_UNOWN_DEX -> RuinsOfAlphOutsideScientistScene1
@ Crystal trigger not placed: (10, 15) SCENE_RUINSOFALPHOUTSIDE_GET_UNOWN_DEX -> RuinsOfAlphOutsideScientistScene2

RuinsOfAlphOutside_MapScripts::
	.byte 0

RuinsOfAlphOutside_TrainerPsychicNathan::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_NATHAN, RuinsOfAlphOutside_PsychicNathanSeenText, RuinsOfAlphOutside_PsychicNathanBeatenText
	msgbox RuinsOfAlphOutside_PsychicNathanAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; Crystal RuinsOfAlphOutsideScientistScript)
RuinsOfAlphOutside_ScientistScript::
	msgbox RuinsOfAlphOutside_ScientistText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (sets story state: setevent; Crystal RuinsOfAlphOutsideFisherScript)
RuinsOfAlphOutside_FisherScript::
	msgbox RuinsOfAlphOutside_FisherText1_Placeholder, MSGBOX_NPC
	end

RuinsOfAlphOutside_Youngster1Script::
	lock
	faceplayer
	msgbox RuinsOfAlphOutside_Youngster1Text, MSGBOX_DEFAULT
	release
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal RuinsOfAlphOutsideYoungster2Script)
RuinsOfAlphOutside_Youngster2Script::
	msgbox RuinsOfAlphOutside_Youngster2Text_Placeholder, MSGBOX_NPC
	end

RuinsOfAlphOutside_MysteryChamberSign::
	msgbox RuinsOfAlphOutside_MysteryChamberSignText, MSGBOX_SIGN
	end

RuinsOfAlphOutside_RuinsOfAlphSign::
	msgbox RuinsOfAlphOutside_RuinsOfAlphSignText, MSGBOX_SIGN
	end

RuinsOfAlphOutside_RuinsOfAlphResearchCenterSign::
	msgbox RuinsOfAlphOutside_RuinsOfAlphResearchCenterSignText, MSGBOX_SIGN
	end

RuinsOfAlphOutside_PsychicNathanSeenText:
	.string "Hmmm… This is a strange place.$"

RuinsOfAlphOutside_PsychicNathanBeatenText:
	.string "…$"

RuinsOfAlphOutside_PsychicNathanAfterBattleText:
	.string "I like thinking here.$"

RuinsOfAlphOutside_ScientistText_Placeholder:
	.string "Hm? That's a POKé DEX, isn't it? May I\n"
	.string "see it?$"

RuinsOfAlphOutside_FisherText1_Placeholder:
	.string "While exploring the RUINS, we suddenly\n"
	.string "noticed an odd presence.$"

RuinsOfAlphOutside_Youngster1Text:
	.string "There are many kinds of UNOWN, so we\n"
	.string "use them for our secret codes.$"

RuinsOfAlphOutside_Youngster2Text_Placeholder:
	.string "A… H… E… A… D… Hmm…$"

RuinsOfAlphOutside_MysteryChamberSignText:
	.string "MYSTERY STONE PANEL CHAMBER$"

RuinsOfAlphOutside_RuinsOfAlphSignText:
	.string "RUINS OF ALPH VISITORS WELCOME$"

RuinsOfAlphOutside_RuinsOfAlphResearchCenterSignText:
	.string "RUINS OF ALPH RESEARCH CENTER THE\n"
	.string "AUTHORITY ON THE RUINS OF ALPH$"
@ END ditto:import_crystal_events
