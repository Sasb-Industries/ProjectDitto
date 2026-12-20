@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for NewBarkTown, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): NewBarkTownNoop1Scene, SCENE_NEWBARKTOWN_TEACHER_STOPS_YOU
@ Crystal scene script not ported (story state): NewBarkTownNoop2Scene, SCENE_NEWBARKTOWN_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, NewBarkTownFlypointCallback
@ Crystal trigger not placed: (1, 8) SCENE_NEWBARKTOWN_TEACHER_STOPS_YOU -> NewBarkTown_TeacherStopsYouScene1
@ Crystal trigger not placed: (1, 9) SCENE_NEWBARKTOWN_TEACHER_STOPS_YOU -> NewBarkTown_TeacherStopsYouScene2

NewBarkTown_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal NewBarkTownTeacherScript)
NewBarkTown_TeacherScript::
	msgbox NewBarkTown_Text_GearIsImpressive_Placeholder, MSGBOX_NPC
	end

NewBarkTown_FisherScript::
	msgbox NewBarkTown_Text_ElmDiscoveredNewMon, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; Crystal NewBarkTownRivalScript)
NewBarkTown_RivalScript::
	msgbox NewBarkTown_RivalText1_Placeholder, MSGBOX_NPC
	end

NewBarkTown_Sign::
	msgbox NewBarkTown_SignText, MSGBOX_SIGN
	end

NewBarkTown_PlayersHouseSign::
	msgbox NewBarkTown_PlayersHouseSignText, MSGBOX_SIGN
	end

NewBarkTown_ElmsLabSign::
	msgbox NewBarkTown_ElmsLabSignText, MSGBOX_SIGN
	end

NewBarkTown_ElmsHouseSign::
	msgbox NewBarkTown_ElmsHouseSignText, MSGBOX_SIGN
	end

NewBarkTown_Text_GearIsImpressive_Placeholder:
	.string "Wow, your POKéGEAR is impressive!$"

NewBarkTown_Text_ElmDiscoveredNewMon:
	.string "Yo, {PLAYER}!\p"
	.string "I hear PROF.ELM discovered some new\n"
	.string "POKéMON.$"

NewBarkTown_RivalText1_Placeholder:
	.string "……$"

NewBarkTown_SignText:
	.string "NEW BARK TOWN\p"
	.string "The Town Where the Winds of a New\n"
	.string "Beginning Blow$"

NewBarkTown_PlayersHouseSignText:
	.string "{PLAYER}'s House$"

NewBarkTown_ElmsLabSignText:
	.string "ELM POKéMON LAB$"

NewBarkTown_ElmsHouseSignText:
	.string "ELM'S HOUSE$"
@ END ditto:import_crystal_events
