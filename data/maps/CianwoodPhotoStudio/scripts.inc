@ Project Ditto: the Photo Studio, hand-scripted from Crystal (johto_scripting.md, area 5).
@ DittoPhotoStudio (src/ditto_johto_area5.c) shows a framed picture of the player and the lead POKeMON;
@ nothing is saved or printed (Crystal printed it on the Game Boy Printer).
CianwoodPhotoStudio_FishingGuruScript::
	lock
	faceplayer
	msgbox CianwoodPhotoStudio_Text_Question, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CianwoodPhotoStudio_Refused
	msgbox CianwoodPhotoStudio_Text_Yes, MSGBOX_DEFAULT
	closemessage
	special DittoPhotoStudio
	release
	end

CianwoodPhotoStudio_Refused::
	msgbox CianwoodPhotoStudio_Text_No, MSGBOX_DEFAULT
	release
	end

CianwoodPhotoStudio_Text_Question:
	.string "You have magnificent POKéMON with you.\p"
	.string "How about a photo for a souvenir?$"

CianwoodPhotoStudio_Text_Yes:
	.string "OK! Big smile now!$"

CianwoodPhotoStudio_Text_No:
	.string "Oh, that's too bad. I thought it would\n"
	.string "be a great memento…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodPhotoStudio, translated by tools/ditto/import_crystal_events.py.

CianwoodPhotoStudio_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
