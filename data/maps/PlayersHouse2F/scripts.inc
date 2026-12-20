PlayersHouse2F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PlayersHouse2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, PlayersHouse2FInitializeRoomCallback
@ Crystal map callback not ported: MAPCALLBACK_TILES, PlayersHouse2FSetUpTileDecorationsCallback

@ Project Ditto placeholder: needs hand script (cutscene: playmusic; Crystal PlayersHouseGameConsoleScript)
PlayersHouse2F_PlayersHouseGameConsoleScript::
	msgbox PlayersHouse2F_PlayersRadioText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: playmusic; Crystal PlayersHouseDoll1Script)
PlayersHouse2F_PlayersHouseDoll1Script::
	msgbox PlayersHouse2F_PlayersRadioText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: playmusic; Crystal PlayersHouseDoll2Script)
PlayersHouse2F_PlayersHouseDoll2Script::
	msgbox PlayersHouse2F_PlayersRadioText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: playmusic; Crystal PlayersHouseBigDollScript)
PlayersHouse2F_PlayersHouseBigDollScript::
	msgbox PlayersHouse2F_PlayersRadioText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special PlayersHousePC; Crystal PlayersHousePCScript)
PlayersHouse2F_PlayersHousePCScript::
	end

@ Project Ditto placeholder: needs hand script (cutscene: playmusic; Crystal PlayersHouseRadioScript)
PlayersHouse2F_PlayersHouseRadioScript::
	msgbox PlayersHouse2F_PlayersRadioText1_Placeholder, MSGBOX_SIGN
	end

PlayersHouse2F_PlayersHouseBookshelfScript::
	goto DittoJohto_EventScript_PictureBookshelf

@ Project Ditto placeholder: needs hand script (conditional sign (BGEVENT_IFSET); Crystal PlayersHousePosterScript)
PlayersHouse2F_PlayersHousePosterScript::
	msgbox PlayersHouse2F_PlayersRadioText1_Placeholder, MSGBOX_SIGN
	end

PlayersHouse2F_PlayersRadioText1_Placeholder:
	.string "PROF.OAK'S POKéMON TALK! Please tune in\n"
	.string "next time!$"
@ END ditto:import_crystal_events
