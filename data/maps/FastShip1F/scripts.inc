FastShip1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShip1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): FastShip1FNoop1Scene, SCENE_FASTSHIP1F_NOOP
@ Crystal scene script not ported (story state): FastShip1FEnterShipScene, SCENE_FASTSHIP1F_ENTER_SHIP
@ Crystal scene script not ported (story state): FastShip1FNoop2Scene, SCENE_FASTSHIP1F_MEET_GRANDPA
@ Crystal trigger not placed: (24, 6) SCENE_FASTSHIP1F_MEET_GRANDPA -> WorriedGrandpaSceneLeft
@ Crystal trigger not placed: (25, 6) SCENE_FASTSHIP1F_MEET_GRANDPA -> WorriedGrandpaSceneRight

@ Project Ditto placeholder: needs hand script (Crystal special: special FadeOutToWhite; Crystal FastShip1FSailor1Script)
FastShip1F_Sailor1Script::
	msgbox FastShip1F_Sailor1Text_ToVermilion_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal FastShip1FSailor2Script)
FastShip1F_Sailor2Script::
	msgbox FastShip1F_Sailor2Text_FirstTime_Placeholder, MSGBOX_NPC
	end

FastShip1F_Sailor3Script::
	msgbox FastShip1F_Sailor3Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
FastShip1F_ObjectEvent::
	end

FastShip1F_Sailor1Text_ToVermilion_Placeholder:
	.string "FAST SHIP S.S.AQUA is en route to\n"
	.string "VERMILION CITY.$"

FastShip1F_Sailor2Text_FirstTime_Placeholder:
	.string "Here's your cabin.$"

FastShip1F_Sailor3Text:
	.string "The passengers are all trainers.\p"
	.string "They're all itch-ing to battle in their\n"
	.string "cabins.$"
@ END ditto:import_crystal_events
