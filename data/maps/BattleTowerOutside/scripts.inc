@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BattleTowerOutside, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, BattleTowerOutsideNoopCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, BattleTowerOutsideShowCiviliansCallback

BattleTowerOutside_MapScripts::
	.byte 0

BattleTowerOutside_YoungsterScript::
	msgbox BattleTowerOutside_YoungsterText, MSGBOX_NPC
	end

BattleTowerOutside_BeautyScript::
	msgbox BattleTowerOutside_BeautyText, MSGBOX_NPC
	end

BattleTowerOutside_SailorScript::
	msgbox BattleTowerOutside_SailorText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
BattleTowerOutside_ObjectEvent::
	end

BattleTowerOutside_Sign::
	msgbox BattleTowerOutside_SignText, MSGBOX_SIGN
	end

BattleTowerOutside_YoungsterText:
	.string "Wow, the BATTLE TOWER is huge!\p"
	.string "There must be many kinds of POKéMON in\n"
	.string "there!$"

BattleTowerOutside_BeautyText:
	.string "You can use only three POKéMON.\p"
	.string "It's so hard to decide which three\n"
	.string "should go into battle…$"

BattleTowerOutside_SailorText:
	.string "Hehehe, I snuck out from work.\p"
	.string "I can't bail out until I've won!\p"
	.string "I have to win it all. That I must!$"

BattleTowerOutside_SignText:
	.string "BATTLE TOWER Take the Ultimate Trainer\n"
	.string "Challenge!$"
@ END ditto:import_crystal_events
