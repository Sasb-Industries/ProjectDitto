PlayersNeighborsHouse_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PlayersNeighborsHouse, translated by tools/ditto/import_crystal_events.py.

PlayersNeighborsHouse_PlayersNeighborsDaughterScript::
	msgbox PlayersNeighborsHouse_PlayersNeighborsDaughterText, MSGBOX_NPC
	end

PlayersNeighborsHouse_PlayersNeighborScript::
	msgbox PlayersNeighborsHouse_PlayersNeighborText, MSGBOX_NPC
	end

PlayersNeighborsHouse_BookshelfScript::
	goto DittoJohto_EventScript_MagazineBookshelf

@ Project Ditto placeholder: needs hand script (cutscene: playmusic; Crystal PlayersNeighborsHouseRadioScript)
PlayersNeighborsHouse_RadioScript::
	msgbox PlayersNeighborsHouse_PlayerNeighborRadioText1_Placeholder, MSGBOX_SIGN
	end

PlayersNeighborsHouse_PlayersNeighborsDaughterText:
	.string "PIKACHU is an evolved POKéMON.\p"
	.string "I was amazed by PROF.ELM's find-ings.\p"
	.string "He's so famous for his research on\n"
	.string "POKéMON evolution.\p"
	.string "…sigh…\p"
	.string "I wish I could be a researcher like him…$"

PlayersNeighborsHouse_PlayersNeighborText:
	.string "My daughter is adamant about\p"
	.string "becoming PROF. ELM's assistant.\p"
	.string "She really loves POKéMON!\p"
	.string "But then, so do I!$"

PlayersNeighborsHouse_PlayerNeighborRadioText1_Placeholder:
	.string "PROF.OAK'S POKéMON TALK! Please tune in\n"
	.string "next time!$"
@ END ditto:import_crystal_events
