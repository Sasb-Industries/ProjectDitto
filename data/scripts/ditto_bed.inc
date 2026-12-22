@ Project Ditto: the beds in the player's three homes (Littleroot, Pallet, New Bark). From 18:00 to
@ 3:59 the player may sleep until 8:00 the next morning; the party is healed (src/ditto_clock.c).

DittoBed_EventScript_Bed::
	goto_if_unset FLAG_SYS_CLOCK_SET, DittoBed_EventScript_Nothing
	lockall
	specialvar VAR_RESULT, DittoCanSleep
	goto_if_eq VAR_RESULT, FALSE, DittoBed_EventScript_TooEarly
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoBed_Text_GoToBed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoBed_EventScript_Release
	closemessage
	fadescreen FADE_TO_BLACK
	playfanfare MUS_HEAL
	special HealPlayerParty
	special DittoSleep
	waitfanfare
	fadescreen FADE_FROM_BLACK
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoBed_Text_GoodMorning, MSGBOX_DEFAULT
	releaseall
	end

DittoBed_EventScript_TooEarly::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoBed_Text_NotTired, MSGBOX_DEFAULT
DittoBed_EventScript_Release::
	releaseall
DittoBed_EventScript_Nothing::
	end

DittoBed_Text_GoToBed:
	.string "It's a soft, comfy bed.\p"
	.string "Go to sleep until morning?$"

DittoBed_Text_GoodMorning:
	.string "{PLAYER} woke up feeling refreshed!$"

DittoBed_Text_NotTired:
	.string "It's a soft, comfy bed.\p"
	.string "…But it's too early to sleep.$"
