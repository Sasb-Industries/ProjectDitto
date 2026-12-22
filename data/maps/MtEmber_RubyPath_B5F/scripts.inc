@ Project Ditto: hand-scripted from FireRed: the RUBY, and the braille on the wall.
MtEmber_RubyPath_B5F_EventScript_Ruby::
	lock
	faceplayer
	giveitem ITEM_RUBY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KANTO_HIDE_RUBY
	removeobject VAR_LAST_TALKED
	release
	end

MtEmber_RubyPath_B5F_EventScript_BrailleMessage::
	lockall
	braillemessage Braille_Text_Everything
	waitbuttonpress
	closebraillemessage
	braillemessage Braille_Text_HasMeaning1
	waitbuttonpress
	closebraillemessage
	braillemessage Braille_Text_Existence
	waitbuttonpress
	closebraillemessage
	braillemessage Braille_Text_HasMeaning2
	waitbuttonpress
	closebraillemessage
	braillemessage Braille_Text_BeingAlive
	waitbuttonpress
	closebraillemessage
	braillemessage Braille_Text_HasMeaning3
	waitbuttonpress
	closebraillemessage
	braillemessage Braille_Text_HaveDreams
	waitbuttonpress
	closebraillemessage
	braillemessage Braille_Text_UsePower
	waitbuttonpress
	closebraillemessage
	releaseall
	end

Braille_Text_Everything:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "EVERYTHING$"

Braille_Text_HasMeaning1:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "HAS MEANING$"

Braille_Text_Existence:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "EXISTENCE$"

Braille_Text_HasMeaning2:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "HAS MEANING$"

Braille_Text_BeingAlive:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "BEING ALIVE$"

Braille_Text_HasMeaning3:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "HAS MEANING$"

Braille_Text_HaveDreams:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "HAVE DREAMS$"

Braille_Text_UsePower:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "USE POWER.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for MtEmber_RubyPath_B5F, translated by tools/ditto/import_frlg_events.py.

MtEmber_RubyPath_B5F_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
