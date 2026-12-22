@ Project Ditto: offers another Repel from the bag.
EventScript_RepelWoreOff::
	special DittoFindRepel
	goto_if_eq VAR_RESULT, ITEM_NONE, EventScript_RepelWoreOffOnly
	lockall
	copyvar VAR_0x8004, VAR_RESULT
	bufferitemname STR_VAR_1, VAR_0x8004
	msgbox Text_RepelUseAnother, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_RepelEnd
	special DittoUseRepel
	playse SE_REPEL
	msgbox Text_RepelUsedAnother, MSGBOX_DEFAULT

EventScript_RepelEnd::
	releaseall
	end

EventScript_RepelWoreOffOnly::
	msgbox Text_RepelWoreOff, MSGBOX_SIGN
	end

Text_RepelWoreOff:
	.string "REPEL's effect wore off…$"

@ Project Ditto: NEW LINE for Sasha's review
Text_RepelUseAnother:
	.string "REPEL's effect wore off…\p"
	.string "Use another {STR_VAR_1}?$"

@ Project Ditto: NEW LINE for Sasha's review
Text_RepelUsedAnother:
	.string "{PLAYER} used the {STR_VAR_1}.$"
