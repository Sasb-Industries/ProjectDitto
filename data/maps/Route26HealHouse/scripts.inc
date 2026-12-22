@ Project Ditto: the teacher heals the party (Crystal: special FadeOutToBlack, HealParty).
Route26HealHouse_TeacherScript::
	lock
	faceplayer
	msgbox Route26HealHouse_RestAWhile, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox Route26HealHouse_KeepAtIt, MSGBOX_DEFAULT
	release
	end

Route26HealHouse_RestAWhile:
	.string "Your POKéMON look a little tired.\p"
	.string "You should rest them a while.$"

Route26HealHouse_KeepAtIt:
	.string "There!\p"
	.string "Your POKéMON are looking good!\p"
	.string "Keep at it!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route26HealHouse, translated by tools/ditto/import_crystal_events.py.

Route26HealHouse_MapScripts::
	.byte 0

Route26HealHouse_Bookshelf::
	goto DittoJohto_EventScript_PictureBookshelf
@ END ditto:import_crystal_events
