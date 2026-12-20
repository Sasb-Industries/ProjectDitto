@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivinePort, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): OlivinePortNoopScene, SCENE_OLIVINEPORT_ASK_ENTER_SHIP
@ Crystal scene script not ported (story state): OlivinePortLeaveShipScene, SCENE_OLIVINEPORT_LEAVE_SHIP
@ Crystal trigger not placed: (7, 15) SCENE_OLIVINEPORT_ASK_ENTER_SHIP -> OlivinePortWalkUpToShipScript

OlivinePort_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special FadeOutToWhite; Crystal OlivinePortSailorAtGangwayScript)
OlivinePort_SailorAtGangwayScript::
	msgbox OlivinePort_SailorGetOnBoardText_Placeholder, MSGBOX_NPC
	end

OlivinePort_SailorBeforeHOFScript::
	msgbox OlivinePort_SailorBeforeHOFText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special FadeOutToWhite; Crystal OlivinePortSailorAfterHOFScript)
OlivinePort_SailorAfterHOFScript::
	msgbox OlivinePort_CantBoardText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal OlivinePortFishingGuru1Script)
OlivinePort_FishingGuru1Script::
	msgbox OlivinePort_FishingGuru1Text_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal OlivinePortFishingGuru2Script)
OlivinePort_FishingGuru2Script::
	msgbox OlivinePort_FishingGuru2Text_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal OlivinePortYoungsterScript)
OlivinePort_YoungsterScript::
	msgbox OlivinePort_YoungsterText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal OlivinePortCooltrainerFScript)
OlivinePort_CooltrainerFScript::
	msgbox OlivinePort_CooltrainerFText_Placeholder, MSGBOX_NPC
	end

OlivinePort_SailorGetOnBoardText_Placeholder:
	.string "We're departing soon. Please get on\n"
	.string "board.$"

OlivinePort_SailorBeforeHOFText:
	.string "We don't want you to fall into the sea,\n"
	.string "so you're not allowed in.$"

OlivinePort_CantBoardText_Placeholder:
	.string "Sorry. You can't board now.$"

OlivinePort_FishingGuru1Text_Placeholder:
	.string "SHELLDER are easy to catch here.$"

OlivinePort_FishingGuru2Text_Placeholder:
	.string "How many RODS do you have?$"

OlivinePort_YoungsterText_Placeholder:
	.string "S.S.AQUA uses jets to skim over the\n"
	.string "waves!$"

OlivinePort_CooltrainerFText_Placeholder:
	.string "There are lots of POKéMON in KANTO.$"
@ END ditto:import_crystal_events
