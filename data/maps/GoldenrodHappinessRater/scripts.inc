@ Hand-written (Project Ditto, Johto area 3): Crystal's six-step friendship rating on Emerald's seven-step
@ score of the lead Pokémon (200+ "loves you a lot", 150+ "really trusts", 100+ "sort of happy", 50+
@ "quite cute", 1-49 "not used to you", none "looks mean"; the thresholds are Emerald's, not Crystal's).
GoldenrodHappinessRater_TeacherScript::
	lock
	faceplayer
	msgbox GoldenrodHappinessRater_Text_Teacher, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_eq VAR_RESULT, FRIENDSHIP_MAX, GoldenrodHappinessRater_Loves
	goto_if_eq VAR_RESULT, FRIENDSHIP_200_TO_254, GoldenrodHappinessRater_Trusts
	goto_if_eq VAR_RESULT, FRIENDSHIP_150_TO_199, GoldenrodHappinessRater_Happy
	goto_if_eq VAR_RESULT, FRIENDSHIP_100_TO_149, GoldenrodHappinessRater_Cute
	goto_if_eq VAR_RESULT, FRIENDSHIP_50_TO_99, GoldenrodHappinessRater_NotUsed
	goto_if_eq VAR_RESULT, FRIENDSHIP_1_TO_49, GoldenrodHappinessRater_NotUsed
	msgbox GoldenrodHappinessRater_Text_Mean, MSGBOX_DEFAULT
	release
	end

GoldenrodHappinessRater_Loves::
	msgbox GoldenrodHappinessRater_Text_Loves, MSGBOX_DEFAULT
	release
	end

GoldenrodHappinessRater_Trusts::
	msgbox GoldenrodHappinessRater_Text_Trusts, MSGBOX_DEFAULT
	release
	end

GoldenrodHappinessRater_Happy::
	msgbox GoldenrodHappinessRater_Text_Happy, MSGBOX_DEFAULT
	release
	end

GoldenrodHappinessRater_Cute::
	msgbox GoldenrodHappinessRater_Text_Cute, MSGBOX_DEFAULT
	release
	end

GoldenrodHappinessRater_NotUsed::
	msgbox GoldenrodHappinessRater_Text_NotUsed, MSGBOX_DEFAULT
	release
	end

@ The radio: there is no radio here, so it is a plain line.
GoldenrodHappinessRater_HappinessRatersHouseRadio::
	@ Project Ditto: NEW LINE for Sasha's review (Crystal's radio shows a live broadcast; this game has no radio)
	msgbox GoldenrodHappinessRater_Text_Radio, MSGBOX_SIGN
	end

GoldenrodHappinessRater_Text_Radio:
	.string "It's a radio. It's only playing static.$"

GoldenrodHappinessRater_Text_Teacher:
	.string "If you treat your POKéMON nicely, they\n"
	.string "will love you in return.\p"
	.string "Oh? Let me see your POKéMON…$"

GoldenrodHappinessRater_Text_Loves:
	.string "It looks really happy! It must love you\n"
	.string "a lot.$"

GoldenrodHappinessRater_Text_Trusts:
	.string "I get the feeling that it really trusts\n"
	.string "you.$"

GoldenrodHappinessRater_Text_Happy:
	.string "It's friendly toward you. It looks sort\n"
	.string "of happy.$"

GoldenrodHappinessRater_Text_Cute:
	.string "It's quite cute.$"

GoldenrodHappinessRater_Text_NotUsed:
	.string "You should treat it better. It's not\n"
	.string "used to you.$"

GoldenrodHappinessRater_Text_Mean:
	.string "It doesn't seem to like you at all. It\n"
	.string "looks mean.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodHappinessRater, translated by tools/ditto/import_crystal_events.py.

GoldenrodHappinessRater_MapScripts::
	.byte 0

GoldenrodHappinessRater_PokefanMScript::
	msgbox GoldenrodHappinessRater_PokefanMText, MSGBOX_NPC
	end

GoldenrodHappinessRater_TwinScript::
	msgbox GoldenrodHappinessRater_TwinText, MSGBOX_NPC
	end

GoldenrodHappinessRater_HappinessRatersHouseBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

GoldenrodHappinessRater_PokefanMText:
	.string "I keep losing in battles, and my POKéMON\n"
	.string "end up fainting…\p"
	.string "Maybe that's why my POKéMON don't like\n"
	.string "me much…$"

GoldenrodHappinessRater_TwinText:
	.string "When I use an item on my POKéMON, it\n"
	.string "acts really glad!$"
@ END ditto:import_crystal_events
