@ Project Ditto: Blackthorn City, hand-scripted from Crystal (johto_scripting.md, area 8).
@ The nerd blocks the gym until the Radio Tower is cleared; once Clair is beaten the grandfather
@ at the Den steps aside. Santos of Saturday stands about on Saturdays.
BlackthornCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BlackthornCity_OnTransition
	.byte 0

BlackthornCity_OnTransition:
	call_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, BlackthornCity_UnblockGym
	call_if_set FLAG_JOHTO_A8_BEAT_CLAIR, BlackthornCity_UnblockDen
	getweekday
	setflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SANTOS_OF_SATURDAY
	goto_if_ne VAR_RESULT, WEEKDAY_SATURDAY, BlackthornCity_OnTransition_Done
	clearflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SANTOS_OF_SATURDAY
BlackthornCity_OnTransition_Done::
	end

BlackthornCity_UnblockGym::
	setflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SUPER_NERD_BLOCKS_GYM
	clearflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_SUPER_NERD_DOES_NOT_BLOCK_GYM
	return

BlackthornCity_UnblockDen::
	setflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_GRAMPS_BLOCKS_DRAGONS_DEN
	clearflag FLAG_JOHTO_HIDE_BLACKTHORN_CITY_GRAMPS_NOT_BLOCKING_DRAGONS_DEN
	return

BlackthornCity_BlackthornSuperNerdScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A8_BEAT_CLAIR, BlackthornCity_NerdBeaten
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, BlackthornCity_NerdIn
	msgbox BlackthornCity_Text_ClairIsOut, MSGBOX_DEFAULT
	release
	end

BlackthornCity_NerdIn::
	msgbox BlackthornCity_Text_ClairIsIn, MSGBOX_DEFAULT
	release
	end

BlackthornCity_NerdBeaten::
	msgbox BlackthornCity_Text_ClairIsBeaten, MSGBOX_DEFAULT
	release
	end

BlackthornCity_BlackthornBlackBeltScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, BlackthornCity_Voices
	msgbox BlackthornCity_Text_WeirdRadio, MSGBOX_DEFAULT
	release
	end

BlackthornCity_Voices::
	msgbox BlackthornCity_Text_Voices, MSGBOX_DEFAULT
	release
	end

BlackthornCity_SantosScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A8_GOT_SPELL_TAG, BlackthornCity_SantosDone
	getweekday
	goto_if_ne VAR_RESULT, WEEKDAY_SATURDAY, BlackthornCity_SantosNotToday
	goto_if_set FLAG_JOHTO_A8_MET_SANTOS, BlackthornCity_SantosGift
	msgbox BlackthornCity_Text_MeetSantos, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A8_MET_SANTOS
BlackthornCity_SantosGift::
	msgbox BlackthornCity_Text_SantosGives, MSGBOX_DEFAULT
	checkitemspace ITEM_SPELL_TAG
	goto_if_eq VAR_RESULT, FALSE, BlackthornCity_NoRoom
	giveitem ITEM_SPELL_TAG
	setflag FLAG_JOHTO_A8_GOT_SPELL_TAG
	msgbox BlackthornCity_Text_SantosGave, MSGBOX_DEFAULT
	release
	end

BlackthornCity_SantosDone::
	msgbox BlackthornCity_Text_SantosSaturday, MSGBOX_DEFAULT
	release
	end

BlackthornCity_SantosNotToday::
	msgbox BlackthornCity_Text_SantosNotSaturday, MSGBOX_DEFAULT
	release
	end

BlackthornCity_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

BlackthornCity_Text_ClairIsOut:
	.string "I am sorry.\p"
	.string "CLAIR, our GYM LEADER, entered the\n"
	.string "DRAGON'S DEN behind the GYM.\p"
	.string "I have no idea when our LEADER will\n"
	.string "return.$"

BlackthornCity_Text_ClairIsIn:
	.string "CLAIR, our GYM LEADER, is waiting for\n"
	.string "you.\p"
	.string "However, it would be impossible for a\n"
	.string "run-of-the-mill trainer to win.$"

BlackthornCity_Text_ClairIsBeaten:
	.string "You defeated CLAIR?\p"
	.string "That's amazing!\p"
	.string "I've never heard of her losing to\n"
	.string "anyone other than LANCE.$"

BlackthornCity_Text_WeirdRadio:
	.string "My radio's busted? Lately, I only get\n"
	.string "this weird signal.$"

BlackthornCity_Text_Voices:
	.string "Arooo! Voices in my head!\p"
	.string "Huh? I'm listening to my radio!$"

BlackthornCity_Text_MeetSantos:
	.string "SANTOS: …\p"
	.string "It's Saturday…\p"
	.string "I'm SANTOS of Saturday…$"

BlackthornCity_Text_SantosGives:
	.string "You can have this…$"

BlackthornCity_Text_SantosGave:
	.string "SANTOS: …\p"
	.string "SPELL TAG…\p"
	.string "Ghost-type moves get stronger…\p"
	.string "It will frighten you…$"

BlackthornCity_Text_SantosSaturday:
	.string "SANTOS: …\p"
	.string "See you again on another Saturday…\p"
	.string "I won't have any more gifts…$"

BlackthornCity_Text_SantosNotSaturday:
	.string "SANTOS: Today's not Saturday…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, BlackthornCityFlypointCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, BlackthornCitySantosCallback

BlackthornCity_BlackthornGramps1Script::
	msgbox BlackthornCity_BlackthornGrampsRefusesEntryText, MSGBOX_NPC
	end

BlackthornCity_BlackthornGramps2Script::
	msgbox BlackthornCity_BlackthornGrampsGrantsEntryText, MSGBOX_NPC
	end

BlackthornCity_BlackthornCooltrainerF1Script::
	msgbox BlackthornCity_BlackthornCooltrainerF1Text, MSGBOX_NPC
	end

BlackthornCity_BlackthornYoungsterScript::
	msgbox BlackthornCity_BlackthornYoungsterText, MSGBOX_NPC
	end

BlackthornCity_BlackthornCooltrainerF2Script::
	msgbox BlackthornCity_BlackthornCooltrainerF2Text, MSGBOX_NPC
	end

BlackthornCity_Sign::
	msgbox BlackthornCity_SignText, MSGBOX_SIGN
	end

BlackthornCity_BlackthornGymSign::
	msgbox BlackthornCity_BlackthornGymSignText, MSGBOX_SIGN
	end

BlackthornCity_MoveDeletersHouseSign::
	msgbox BlackthornCity_MoveDeletersHouseSignText, MSGBOX_SIGN
	end

BlackthornCity_DragonDensSign::
	msgbox BlackthornCity_DragonDensSignText, MSGBOX_SIGN
	end

BlackthornCity_TrainerTips::
	msgbox BlackthornCity_TrainerTipsText, MSGBOX_SIGN
	end

BlackthornCity_MartSign::
	goto DittoJohto_EventScript_MartSign

BlackthornCity_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

BlackthornCity_BlackthornGrampsRefusesEntryText:
	.string "No. Only chosen trainers may train here.\n"
	.string "Please leave.$"

BlackthornCity_BlackthornGrampsGrantsEntryText:
	.string "If CLAIR allows it, her\n"
	.string "grandfather--our MASTER --will also.\p"
	.string "You may enter.$"

BlackthornCity_BlackthornCooltrainerF1Text:
	.string "Are you going to make your POKéMON\n"
	.string "forget some moves?$"

BlackthornCity_BlackthornYoungsterText:
	.string "Dragon masters all come from the city\n"
	.string "of BLACKTHORN.$"

BlackthornCity_BlackthornCooltrainerF2Text:
	.string "Wow, you came through the ICE PATH?\p"
	.string "You must be a real hotshot trainer!$"

BlackthornCity_SignText:
	.string "BLACKTHORN CITY\p"
	.string "A Quiet Mountain Retreat$"

BlackthornCity_BlackthornGymSignText:
	.string "BLACKTHORN CITY\n"
	.string "POKéMON GYM\l"
	.string "LEADER: CLAIR\p"
	.string "The Blessed User of Dragon POKéMON$"

BlackthornCity_MoveDeletersHouseSignText:
	.string "MOVE DELETER'S\n"
	.string "HOUSE$"

BlackthornCity_DragonDensSignText:
	.string "DRAGON'S DEN\n"
	.string "AHEAD$"

BlackthornCity_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "A POKéMON holding a MIRACLEBERRY\p"
	.string "will cure itself of any status problem.$"
@ END ditto:import_crystal_events
