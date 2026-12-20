GraniteCave_1F_MapScripts::
	.byte 0

@ Project Ditto: Flash is obtained in Kanto now (docs/ditto/route.md), so this
@ Hiker gives an Escape Rope instead of HM05. FLAG_RECEIVED_HM_FLASH is kept
@ as his "gave the gift" flag; nothing else reads it.
GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedEscapeRope
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_ESCAPE_ROPE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainEscapeRope, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedEscapeRope::
	msgbox GraniteCave_1F_Text_ExplainEscapeRope, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He strode into the dark like he knew\n"
	.string "every rock by heart, but…\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here you go, I'll pass this on to you.$"

GraniteCave_1F_Text_ExplainEscapeRope:
	.string "If you get lost in the dark down\n"
	.string "there, use that ESCAPE ROPE.\p"
	.string "It'll get you back out to the cave's\n"
	.string "entrance in a flash. Heh, heh.$"
