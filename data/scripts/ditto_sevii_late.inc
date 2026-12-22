@ Project Ditto: shared scripts of Sevii Islands 4-7.

@ FireRed's Tanoby Ruins are dim until the Tanoby Key is solved.
EventScript_DittoTryDarkenRuins::
	goto_if_set FLAG_KANTO_STORY_UNLOCKED_TANOBY, Common_EventScript_NopReturn
	setweather WEATHER_SHADE
	doweather
	return

EventScript_DittoCutDottedDoor::
	lockall
	playse SE_M_CUT
	delay 30
	setflag FLAG_KANTO_STORY_CUT_RUIN_VALLEY_DOOR
	setmetatile 24, 24, 0x358, FALSE  @ METATILE_SeviiIslands67_DottedHoleDoor_Open
	special DrawWholeMapView
	playse SE_BANG
	releaseall
	end

@ FireRed's braille (data/text/braille.inc).
Braille_Text_Up:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "UP$"

Braille_Text_Left:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "LEFT$"

Braille_Text_Right:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "RIGHT$"

Braille_Text_Down:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "DOWN$"

Braille_Text_LetTheTwo:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "LET THE TWO$"

Braille_Text_Glittering:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "GLITTERING$"

Braille_Text_Stones:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "STONES$"

Braille_Text_OneInRed:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "ONE IN RED$"

Braille_Text_OneInBlue:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "ONE IN BLUE$"

Braille_Text_ConnectThe:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "CONNECT THE$"

Braille_Text_Past:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "PAST.$"

Braille_Text_TwoFriends:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "TWO FRIENDS$"

Braille_Text_Sharing:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "SHARING$"

Braille_Text_PowerOpen:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "POWER OPEN$"

Braille_Text_AWindowTo:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "A WINDOW TO$"

Braille_Text_ANewWorld:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "A NEW WORLD$"

Braille_Text_ThatGlows:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "THAT GLOWS.$"

Braille_Text_TheNext:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "THE NEXT$"

Braille_Text_WorldWaits:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "WORLD WAITS$"

Braille_Text_ForYou:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "FOR YOU.$"

Braille_Text_Cut:
	brailleformat 4, 6, 26, 13, 7, 9
	.braille "CUT$"
