@ Project Ditto: the player's bedroom (johto_scripting.md, area 1). The console, dolls and poster are
@ flavour text only (no decoration system); the PC is the ordinary storage PC; the radio is text.

PlayersHouse2F_PlayersHouseGameConsoleScript::
	msgbox PlayersHouse2F_Text_Console, MSGBOX_NPC
	end

PlayersHouse2F_PlayersHouseDoll1Script::
	msgbox PlayersHouse2F_Text_Doll1, MSGBOX_NPC
	end

PlayersHouse2F_PlayersHouseDoll2Script::
	msgbox PlayersHouse2F_Text_Doll2, MSGBOX_NPC
	end

PlayersHouse2F_PlayersHouseBigDollScript::
	msgbox PlayersHouse2F_Text_BigDoll, MSGBOX_NPC
	end

PlayersHouse2F_PlayersHousePCScript::
	goto EventScript_PC
	end

PlayersHouse2F_PlayersHousePosterScript::
	msgbox PlayersHouse2F_Text_Poster, MSGBOX_SIGN
	end

PlayersHouse2F_PlayersHouseRadioScript::
	lockall
	msgbox PlayersHouse2F_Radio1, MSGBOX_DEFAULT
	msgbox PlayersHouse2F_Radio2, MSGBOX_DEFAULT
	msgbox PlayersHouse2F_Radio3, MSGBOX_DEFAULT
	msgbox PlayersHouse2F_Radio4, MSGBOX_DEFAULT
	releaseall
	end

PlayersHouse2F_Text_Console:
	.string "{PLAYER} is playing the Game Boy.\p"
	.string "…Better get going!$"

PlayersHouse2F_Text_Doll1:
	.string "A cute CHIKORITA doll.$"

PlayersHouse2F_Text_Doll2:
	.string "A cute CLEFAIRY doll.$"

PlayersHouse2F_Text_BigDoll:
	.string "A big SNORLAX doll. It is soft and\n"
	.string "squishy.$"

PlayersHouse2F_Text_Poster:
	.string "A poster of a POKéMON CENTER hangs on\n"
	.string "the wall.$"

PlayersHouse2F_Radio1:
	.string "PROF.OAK'S POKéMON TALK! Please tune in\n"
	.string "next time!$"

PlayersHouse2F_Radio2:
	.string "POKéMON CHANNEL!$"

PlayersHouse2F_Radio3:
	.string "This is DJ MARY, your co-host!$"

PlayersHouse2F_Radio4:
	.string "POKéMON! POKéMON CHANNEL…$"

PlayersHouse2F_EventScript_Bed::
	goto DittoBed_EventScript_Bed
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PlayersHouse2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, PlayersHouse2FInitializeRoomCallback
@ Crystal map callback not ported: MAPCALLBACK_TILES, PlayersHouse2FSetUpTileDecorationsCallback

PlayersHouse2F_MapScripts::
	.byte 0

PlayersHouse2F_PlayersHouseBookshelfScript::
	goto DittoJohto_EventScript_PictureBookshelf
@ END ditto:import_crystal_events
