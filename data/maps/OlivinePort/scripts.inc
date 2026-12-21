@ Project Ditto: Olivine Port, hand-scripted from Crystal (johto_scripting.md, area 5).
@ The Fast Ship stays shut (no ship is built here): both port sailors say so, and the walk-up trigger at
@ (7, 15) is not placed. Port talkers use Crystal's full text; they stay facing the player afterwards
@ (Crystal turns them back).
OlivinePort_SailorAtGangwayScript::
	@ Project Ditto: NEW LINE for Sasha's review (no ship is built; this sailor is not reachable anyway)
	msgbox OlivinePort_Text_ShipNotSailing, MSGBOX_NPC
	end

OlivinePort_SailorAfterHOFScript::
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox OlivinePort_Text_ShipNotSailing, MSGBOX_NPC
	end

OlivinePort_FishingGuru1Script::
	msgbox OlivinePort_Text_FishingGuru1, MSGBOX_NPC
	end

OlivinePort_FishingGuru2Script::
	msgbox OlivinePort_Text_FishingGuru2, MSGBOX_NPC
	end

OlivinePort_YoungsterScript::
	msgbox OlivinePort_Text_Youngster, MSGBOX_NPC
	end

OlivinePort_CooltrainerFScript::
	msgbox OlivinePort_Text_CooltrainerF, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
OlivinePort_Text_ShipNotSailing:
	.string "Sorry. The FAST SHIP isn't sailing\n"
	.string "right now.$"

OlivinePort_Text_FishingGuru1:
	.string "SHELLDER are easy to catch here.\p"
	.string "They're kind of rare elsewhere.$"

OlivinePort_Text_FishingGuru2:
	.string "How many RODS do you have?\p"
	.string "Different RODS catch different\n"
	.string "POKéMON.$"

OlivinePort_Text_Youngster:
	.string "S.S.AQUA uses jets to skim over the\n"
	.string "waves!$"

OlivinePort_Text_CooltrainerF:
	.string "There are lots of POKéMON in KANTO.\p"
	.string "I wish I could go…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivinePort, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): OlivinePortNoopScene, SCENE_OLIVINEPORT_ASK_ENTER_SHIP
@ Crystal scene script not ported (story state): OlivinePortLeaveShipScene, SCENE_OLIVINEPORT_LEAVE_SHIP
@ Crystal trigger not placed: (7, 15) SCENE_OLIVINEPORT_ASK_ENTER_SHIP -> OlivinePortWalkUpToShipScript

OlivinePort_MapScripts::
	.byte 0

OlivinePort_SailorBeforeHOFScript::
	msgbox OlivinePort_SailorBeforeHOFText, MSGBOX_NPC
	end

OlivinePort_SailorBeforeHOFText:
	.string "We don't want you to fall into the sea,\n"
	.string "so you're not allowed in.$"
@ END ditto:import_crystal_events
