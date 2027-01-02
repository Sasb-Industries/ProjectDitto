
@ Hand scripts (Project Ditto, Johto area 6). Crystal's LakeOfRageMagikarpHouse.asm. The fishing
@ guru measures the player's Magikarp; a new record earns an Elixir (Crystal's ELIXER).
LakeOfRageMagikarpHouse_MagikarpLengthRaterScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A6_MAGIKARP_PRIZE_WAITING, LakeOfRageMagikarpHouse_GetReward
	goto_if_set FLAG_JOHTO_A6_MAGIKARP_ASKED, LakeOfRageMagikarpHouse_AskedForMagikarp
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, LakeOfRageMagikarpHouse_ClearedRocketHideout
	goto_if_set FLAG_JOHTO_A6_MAGIKARP_EXPLAINED, LakeOfRageMagikarpHouse_ExplainedHistory
	msgbox LakeOfRageMagikarpHouse_Text_LakeOfRageHistory, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A6_MAGIKARP_EXPLAINED
	release
	end

LakeOfRageMagikarpHouse_ExplainedHistory::
	msgbox LakeOfRageMagikarpHouse_Text_MenInBlack, MSGBOX_DEFAULT
	release
	end

LakeOfRageMagikarpHouse_ClearedRocketHideout::
	msgbox LakeOfRageMagikarpHouse_Text_WorldsLargestMagikarp, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A6_MAGIKARP_ASKED
	release
	end

LakeOfRageMagikarpHouse_AskedForMagikarp::
	specialvar VAR_RESULT, DittoPartyHasMagikarp
	goto_if_eq VAR_RESULT, FALSE, LakeOfRageMagikarpHouse_ClearedRocketHideout
	msgbox LakeOfRageMagikarpHouse_Text_YouHaveAMagikarp, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	special DittoCheckMagikarpLength
	goto_if_eq VAR_RESULT, 0, LakeOfRageMagikarpHouse_NotMagikarp
	goto_if_eq VAR_RESULT, 1, LakeOfRageMagikarpHouse_Refused
	goto_if_eq VAR_RESULT, 2, LakeOfRageMagikarpHouse_TooShort
	msgbox LakeOfRageMagikarpHouse_Text_MagikarpGuruMeasureText, MSGBOX_DEFAULT
	goto LakeOfRageMagikarpHouse_GetReward

LakeOfRageMagikarpHouse_GetReward::
	msgbox LakeOfRageMagikarpHouse_Text_Memento, MSGBOX_DEFAULT
	giveitem ITEM_ELIXIR
	goto_if_eq VAR_RESULT, FALSE, LakeOfRageMagikarpHouse_NoRoom
	msgbox LakeOfRageMagikarpHouse_Text_Bonus, MSGBOX_DEFAULT
	clearflag FLAG_JOHTO_A6_MAGIKARP_PRIZE_WAITING
	release
	end

LakeOfRageMagikarpHouse_NoRoom::
	setflag FLAG_JOHTO_A6_MAGIKARP_PRIZE_WAITING
	release
	end

LakeOfRageMagikarpHouse_TooShort::
	msgbox LakeOfRageMagikarpHouse_Text_MagikarpGuruMeasureText, MSGBOX_DEFAULT
	msgbox LakeOfRageMagikarpHouse_Text_TooShort, MSGBOX_DEFAULT
	release
	end

LakeOfRageMagikarpHouse_NotMagikarp::
	msgbox LakeOfRageMagikarpHouse_Text_NotMagikarp, MSGBOX_DEFAULT
	release
	end

LakeOfRageMagikarpHouse_Refused::
	msgbox LakeOfRageMagikarpHouse_Text_Refused, MSGBOX_DEFAULT
	release
	end

@ Crystal's "Let me measure that MAGIKARP. ...Hm, it measures X." (engine/events/magikarp.asm)
LakeOfRageMagikarpHouse_Text_MagikarpGuruMeasureText:
	.string "Let me measure that MAGIKARP.\p"
	.string "…Hm, it measures {STR_VAR_1}.$"

LakeOfRageMagikarpHouse_Text_LakeOfRageHistory:
	.string "LAKE OF RAGE is actually a crater made\n"
	.string "by rampaging GYARADOS.\p"
	.string "The crater filled up with rainwater and\n"
	.string "the LAKE was formed.\p"
	.string "That's the story passed on from my\n"
	.string "Grandpa's great-great-grandpa.\p"
	.string "It used to be that you could catch\n"
	.string "lively MAGIKARP there, but…\p"
	.string "I don't understand what's happening.$"

LakeOfRageMagikarpHouse_Text_MenInBlack:
	.string "The LAKE hasn't been normal since those\n"
	.string "men wearing black arrived.$"

LakeOfRageMagikarpHouse_Text_WorldsLargestMagikarp:
	.string "LAKE OF RAGE is back to normal.\p"
	.string "The MAGIKARP have returned.\p"
	.string "I may yet realize my dream of seeing the\n"
	.string "world's largest MAGIKARP.\p"
	.string "Do you have a ROD? Please help me if you\n"
	.string "do.$"

LakeOfRageMagikarpHouse_Text_YouHaveAMagikarp:
	.string "Ah, you have a MAGIKARP! Let's see how\n"
	.string "big that baby is.$"

LakeOfRageMagikarpHouse_Text_Memento:
	.string "Wow! This one is outstanding!\p"
	.string "I tip my hat to you!\p"
	.string "Take this as a memento!$"

LakeOfRageMagikarpHouse_Text_Bonus:
	.string "The record is the important thing.\p"
	.string "Think of that as a bonus!$"

LakeOfRageMagikarpHouse_Text_TooShort:
	.string "Wow! This one is outstanding!\p"
	.string "…I wish I could say that, but I've seen\n"
	.string "a bigger one before.$"

LakeOfRageMagikarpHouse_Text_NotMagikarp:
	.string "What? That's not a MAGIKARP!$"

LakeOfRageMagikarpHouse_Text_Refused:
	.string "Oh… So you didn't get one good enough\n"
	.string "to show me? Maybe next time.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for LakeOfRageMagikarpHouse, translated by tools/ditto/import_crystal_events.py.

LakeOfRageMagikarpHouse_MapScripts::
	.byte 0

LakeOfRageMagikarpHouse_MagikarpHouseBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf
@ END ditto:import_crystal_events
