@ Project Ditto: hand-scripted from FireRed: the braille alphabet on the wall.
MtEmber_RubyPath_B4F_EventScript_BrailleABC::
	lockall
	braillemessage Braille_Text_ABC
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BrailleDEF::
	lockall
	braillemessage Braille_Text_DEF
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BrailleGHI::
	lockall
	braillemessage Braille_Text_GHI
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BrailleJKL::
	lockall
	braillemessage Braille_Text_JKL
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BrailleMNO::
	lockall
	braillemessage Braille_Text_MNO
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BraillePQRS::
	lockall
	braillemessage Braille_Text_PQRS
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BrailleTUV::
	lockall
	braillemessage Braille_Text_TUV
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BrailleWXYZ::
	lockall
	braillemessage Braille_Text_WXYZ
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BraillePeriod::
	lockall
	braillemessage Braille_Text_Period
	waitbuttonpress
	closebraillemessage
	releaseall
	end

MtEmber_RubyPath_B4F_EventScript_BrailleComma::
	lockall
	braillemessage Braille_Text_Comma
	waitbuttonpress
	closebraillemessage
	releaseall
	end

Braille_Text_ABC:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "ABC$"

Braille_Text_DEF:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "DEF$"

Braille_Text_GHI:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "GHI$"

Braille_Text_JKL:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "JKL$"

Braille_Text_MNO:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "MNO$"

Braille_Text_PQRS:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "PQRS$"

Braille_Text_TUV:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "TUV$"

Braille_Text_WXYZ:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "WXYZ$"

Braille_Text_Period:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille ".$"

Braille_Text_Comma:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille ",$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for MtEmber_RubyPath_B4F, translated by tools/ditto/import_frlg_events.py.

MtEmber_RubyPath_B4F_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
