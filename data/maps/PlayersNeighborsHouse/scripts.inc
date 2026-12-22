@ Project Ditto: the neighbour's house. The radio is text.
PlayersNeighborsHouse_RadioScript::
	lockall
	msgbox PlayersNeighborsHouse_Radio1, MSGBOX_DEFAULT
	msgbox PlayersNeighborsHouse_Radio2, MSGBOX_DEFAULT
	msgbox PlayersNeighborsHouse_Radio3, MSGBOX_DEFAULT
	msgbox PlayersNeighborsHouse_Radio4, MSGBOX_DEFAULT
	releaseall
	end

PlayersNeighborsHouse_Radio1:
	.string "PROF.OAK'S POKéMON TALK! Please tune in\n"
	.string "next time!$"

PlayersNeighborsHouse_Radio2:
	.string "POKéMON CHANNEL!$"

PlayersNeighborsHouse_Radio3:
	.string "This is DJ MARY, your co-host!$"

PlayersNeighborsHouse_Radio4:
	.string "POKéMON! POKéMON CHANNEL…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PlayersNeighborsHouse, translated by tools/ditto/import_crystal_events.py.

PlayersNeighborsHouse_MapScripts::
	.byte 0

PlayersNeighborsHouse_PlayersNeighborsDaughterScript::
	msgbox PlayersNeighborsHouse_PlayersNeighborsDaughterText, MSGBOX_NPC
	end

PlayersNeighborsHouse_PlayersNeighborScript::
	msgbox PlayersNeighborsHouse_PlayersNeighborText, MSGBOX_NPC
	end

PlayersNeighborsHouse_BookshelfScript::
	goto DittoJohto_EventScript_MagazineBookshelf

PlayersNeighborsHouse_PlayersNeighborsDaughterText:
	.string "PIKACHU is an evolved POKéMON.\p"
	.string "I was amazed by PROF.ELM's findings.\p"
	.string "He's so famous for his research on\n"
	.string "POKéMON evolution.\p"
	.string "…sigh…\p"
	.string "I wish I could be a researcher like him…$"

PlayersNeighborsHouse_PlayersNeighborText:
	.string "My daughter is adamant about becoming\n"
	.string "PROF. ELM's assistant.\p"
	.string "She really loves POKéMON!\p"
	.string "But then, so do I!$"
@ END ditto:import_crystal_events
