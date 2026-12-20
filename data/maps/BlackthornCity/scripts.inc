BlackthornCity_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, BlackthornCityFlypointCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, BlackthornCitySantosCallback

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BlackthornSuperNerdScript)
BlackthornCity_BlackthornSuperNerdScript::
	msgbox BlackthornCity_Text_ClairIsOut_Placeholder, MSGBOX_NPC
	end

BlackthornCity_BlackthornGramps1Script::
	msgbox BlackthornCity_BlackthornGrampsRefusesEntryText, MSGBOX_NPC
	end

BlackthornCity_BlackthornGramps2Script::
	msgbox BlackthornCity_BlackthornGrampsGrantsEntryText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BlackthornBlackBeltScript)
BlackthornCity_BlackthornBlackBeltScript::
	msgbox BlackthornCity_BlackBeltText_WeirdRadio_Placeholder, MSGBOX_NPC
	end

BlackthornCity_BlackthornCooltrainerF1Script::
	msgbox BlackthornCity_BlackthornCooltrainerF1Text, MSGBOX_NPC
	end

BlackthornCity_BlackthornYoungsterScript::
	msgbox BlackthornCity_BlackthornYoungsterText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal SantosScript)
BlackthornCity_SantosScript::
	msgbox BlackthornCity_MeetSantosText_Placeholder, MSGBOX_NPC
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

BlackthornCity_Text_ClairIsOut_Placeholder:
	.string "I am sorry.$"

BlackthornCity_BlackthornGrampsRefusesEntryText:
	.string "No. Only chosen trainers may train\p"
	.string "here. Please leave.$"

BlackthornCity_BlackthornGrampsGrantsEntryText:
	.string "If CLAIR allows it, her\n"
	.string "grand-father--our MASTER --will also.\p"
	.string "You may enter.$"

BlackthornCity_BlackBeltText_WeirdRadio_Placeholder:
	.string "My radio's busted? Lately, I only get\n"
	.string "this weird signal.$"

BlackthornCity_BlackthornCooltrainerF1Text:
	.string "Are you going to make your POKéMON\n"
	.string "forget some moves?$"

BlackthornCity_BlackthornYoungsterText:
	.string "Dragon masters all come from the city\n"
	.string "of BLACKTHORN.$"

BlackthornCity_MeetSantosText_Placeholder:
	.string "SANTOS: …$"

BlackthornCity_BlackthornCooltrainerF2Text:
	.string "Wow, you came through the ICE PATH?\p"
	.string "You must be a real hotshot trainer!$"

BlackthornCity_SignText:
	.string "BLACKTHORN CITY\p"
	.string "A Quiet Mountain Retreat$"

BlackthornCity_BlackthornGymSignText:
	.string "BLACKTHORN CITY POKéMON GYM LEADER:\n"
	.string "CLAIR\p"
	.string "The Blessed User of Dragon POKéMON$"

BlackthornCity_MoveDeletersHouseSignText:
	.string "MOVE DELETER'S HOUSE$"

BlackthornCity_DragonDensSignText:
	.string "DRAGON'S DEN AHEAD$"

BlackthornCity_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "A POKéMON holding a MIRACLEBERRY\p"
	.string "will cure itself of any status problem.$"
@ END ditto:import_crystal_events
