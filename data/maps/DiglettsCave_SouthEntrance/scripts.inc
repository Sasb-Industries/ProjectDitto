DiglettsCave_SouthEntrance_MapScripts::
	.byte 0

@ Project Ditto placeholder: HM11 Dig is handed out here on the return through
@ Kanto, once the player has Johto's eighth badge. The real scene comes with
@ Kanto's content.
DiglettsCave_SouthEntrance_EventScript_Digger::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, DiglettsCave_SouthEntrance_EventScript_DiggerNotYet
	goto_if_set FLAG_DITTO_RECEIVED_HM11, DiglettsCave_SouthEntrance_EventScript_DiggerAlreadyGave
	msgbox DiglettsCave_SouthEntrance_Text_TakeDig, MSGBOX_DEFAULT
	giveitem ITEM_HM11
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DITTO_RECEIVED_HM11
	msgbox DiglettsCave_SouthEntrance_Text_ExplainDig, MSGBOX_DEFAULT
	release
	end

DiglettsCave_SouthEntrance_EventScript_DiggerNotYet::
	msgbox DiglettsCave_SouthEntrance_Text_StillLearning, MSGBOX_DEFAULT
	release
	end

DiglettsCave_SouthEntrance_EventScript_DiggerAlreadyGave::
	msgbox DiglettsCave_SouthEntrance_Text_ExplainDig, MSGBOX_DEFAULT
	release
	end

DiglettsCave_SouthEntrance_Text_StillLearning:
	.string "I've been watching the DIGLETT here\n"
	.string "for years, trying to learn how\l"
	.string "they tunnel so far.\p"
	.string "I haven't cracked it yet. Come back\n"
	.string "once you've seen more of the world.$"

DiglettsCave_SouthEntrance_Text_TakeDig:
	.string "I finally worked out how the\n"
	.string "DIGLETT do it! Here, take this.$"

DiglettsCave_SouthEntrance_Text_ExplainDig:
	.string "That HM teaches DIG.\p"
	.string "Where the ground is soft, a POKéMON\n"
	.string "can tunnel under whatever is in the\l"
	.string "way and come up on the far side.\p"
	.string "It works even when the road has been\n"
	.string "buried by a landslide.$"
