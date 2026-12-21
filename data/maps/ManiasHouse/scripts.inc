@ Project Ditto: Mania and his Shuckle, hand-scripted from Crystal (johto_scripting.md, area 5).
@ GiveShuckle and ReturnShuckie are src/ditto_johto_area5.c (specials DittoGiveManiaShuckle and
@ DittoManiaCheckShuckle). SHUCKIE is Lv 63 (this stage's wild band top), not Crystal's Lv 15.
@ Crystal's once-per-day rule is kept: a daily flag is set when it is given, and he only takes it back
@ on a later day. The player may keep it if it is fond of them (friendship 150+).
ManiasHouse_ManiaScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_MANIA_DONE, ManiasHouse_PostEvent
	goto_if_set FLAG_JOHTO_STORY_GOT_SHUCKLE, ManiasHouse_AlreadyHaveShuckie
	msgbox ManiasHouse_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ManiasHouse_Refuse
	special DittoGiveManiaShuckle
	goto_if_eq VAR_RESULT, FALSE, ManiasHouse_PartyFull
	msgbox ManiasHouse_Text_TakeCare, MSGBOX_DEFAULT
	message ManiasHouse_Text_GotShuckle
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setflag FLAG_JOHTO_STORY_GOT_SHUCKLE
	release
	end

ManiasHouse_AlreadyHaveShuckie::
	goto_if_set FLAG_DITTO_GOT_SHUCKIE_TODAY, ManiasHouse_TakeCareToday
	msgbox ManiasHouse_Text_CanIHaveBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ManiasHouse_Robbed
	special ChoosePartyMon
	special DittoManiaCheckShuckle
	goto_if_eq VAR_RESULT, SHUCKIE_WRONG_MON, ManiasHouse_NotThere
	goto_if_eq VAR_RESULT, SHUCKIE_REFUSED, ManiasHouse_Robbed
	goto_if_eq VAR_RESULT, SHUCKIE_HAPPY, ManiasHouse_LikesYou
	goto_if_eq VAR_RESULT, SHUCKIE_FAINTED, ManiasHouse_PostEvent
	msgbox ManiasHouse_Text_ThankYou, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_MANIA_DONE
	release
	end

ManiasHouse_TakeCareToday::
	msgbox ManiasHouse_Text_TakeCare, MSGBOX_DEFAULT
	release
	end

ManiasHouse_PartyFull::
	msgbox ManiasHouse_Text_PartyFull, MSGBOX_DEFAULT
	release
	end

ManiasHouse_Refuse::
	msgbox ManiasHouse_Text_IfHeComesBack, MSGBOX_DEFAULT
	release
	end

ManiasHouse_NotThere::
	msgbox ManiasHouse_Text_NotThere, MSGBOX_DEFAULT
	release
	end

ManiasHouse_LikesYou::
	msgbox ManiasHouse_Text_LikesYou, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_MANIA_DONE
	release
	end

ManiasHouse_Robbed::
	msgbox ManiasHouse_Text_Robbed, MSGBOX_DEFAULT
	release
	end

ManiasHouse_PostEvent::
	msgbox ManiasHouse_Text_Happiness, MSGBOX_DEFAULT
	release
	end

ManiasHouse_Text_Ask:
	.string "I, I'm in shock!\p"
	.string "A guy about your age with piercing eyes\n"
	.string "and long hair came in.\p"
	.string "He scared me into giving him my prized\n"
	.string "POKéMON!\p"
	.string "I still have one left, but what if he\n"
	.string "comes back?\p"
	.string "You look strong. Could you look after my\n"
	.string "POKéMON for a while?$"

ManiasHouse_Text_TakeCare:
	.string "Oh, thank you!\p"
	.string "Take good care of it, please!$"

ManiasHouse_Text_GotShuckle:
	.string "{PLAYER} received a POKéMON.$"

ManiasHouse_Text_PartyFull:
	.string "Your POKéMON party is full.$"

ManiasHouse_Text_IfHeComesBack:
	.string "Oh, no… What'll I do if he comes back?$"

ManiasHouse_Text_CanIHaveBack:
	.string "Hi! How's my POKé MON?\p"
	.string "I think I'm safe now, so may I have it\n"
	.string "back?$"

ManiasHouse_Text_ThankYou:
	.string "Thank you!$"

ManiasHouse_Text_NotThere:
	.string "Hey, you don't have my POKéMON with you.$"

ManiasHouse_Text_LikesYou:
	.string "My POKéMON has come to like you.\p"
	.string "All right, you should keep it.\p"
	.string "But promise to be good to it!$"

ManiasHouse_Text_Robbed:
	.string "Oh, no, no… That's the same as being\n"
	.string "robbed.$"

ManiasHouse_Text_Happiness:
	.string "For POKéMON, happiness is being with a\n"
	.string "person who treats them well.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for ManiasHouse, translated by tools/ditto/import_crystal_events.py.

ManiasHouse_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
