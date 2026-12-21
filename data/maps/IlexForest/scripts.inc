@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for IlexForest, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, IlexForestFarfetchdCallback

IlexForest_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal IlexForestFarfetchdScript)
IlexForest_FarfetchdScript::
	msgbox IlexForest_Text_ItsTheMissingPokemon_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal IlexForestCharcoalApprenticeScript)
IlexForest_CharcoalApprenticeScript::
	msgbox IlexForest_ApprenticeIntroText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal IlexForestCharcoalMasterScript)
IlexForest_CharcoalMasterScript::
	msgbox IlexForest_Text_CharcoalMasterIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal IlexForestHeadbuttGuyScript)
IlexForest_HeadbuttGuyScript::
	msgbox IlexForest_Text_HeadbuttIntro_Placeholder, MSGBOX_NPC
	end

IlexForest_Revive::
	finditem ITEM_REVIVE
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
IlexForest_ObjectEvent::
	end

IlexForest_LassScript::
	msgbox IlexForest_Text_IlexForestLass, MSGBOX_NPC
	end

IlexForest_TrainerBugCatcherWayne::
	trainerbattle_single TRAINER_JOHTO_BUG_CATCHER_WAYNE, IlexForest_BugCatcherWayneSeenText, IlexForest_BugCatcherWayneBeatenText
	msgbox IlexForest_BugCatcherWayneAfterBattleText, MSGBOX_AUTOCLOSE
	end

IlexForest_XAttack::
	finditem ITEM_X_ATTACK
	end

IlexForest_Antidote::
	finditem ITEM_ANTIDOTE
	end

IlexForest_Ether::
	finditem ITEM_ETHER
	end

IlexForest_Signpost::
	msgbox IlexForest_SignpostText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal IlexForestShrineScript)
IlexForest_ShrineScript::
	msgbox IlexForest_Text_IlexForestShrine_Placeholder, MSGBOX_SIGN
	end

IlexForest_Text_ItsTheMissingPokemon_Placeholder:
	.string "It's the missing POKéMON!$"

IlexForest_ApprenticeIntroText_Placeholder:
	.string "Oh, man… My boss is going to be\n"
	.string "steaming…$"

IlexForest_Text_CharcoalMasterIntro_Placeholder:
	.string "Ah! My FARFETCH'D!$"

IlexForest_Text_HeadbuttIntro_Placeholder:
	.string "What am I doing?$"

IlexForest_Text_IlexForestLass:
	.string "Did something happen to the forest's\n"
	.string "guardian?$"

IlexForest_BugCatcherWayneSeenText:
	.string "Don't sneak up on me like that!\p"
	.string "You frightened a POKéMON away!$"

IlexForest_BugCatcherWayneBeatenText:
	.string "I hadn't seen that POKéMON before…$"

IlexForest_BugCatcherWayneAfterBattleText:
	.string "A POKéMON I've never seen before fell\n"
	.string "out of the tree when I used HEADBUTT.\p"
	.string "I ought to use HEADBUTT in other places\n"
	.string "too.$"

IlexForest_SignpostText:
	.string "ILEX FOREST is so overgrown with trees\n"
	.string "that you can't see the sky.\p"
	.string "Please watch out for items that may\n"
	.string "have been dropped.$"

IlexForest_Text_IlexForestShrine_Placeholder:
	.string "ILEX FOREST SHRINE…$"
@ END ditto:import_crystal_events
