
@ ---- Project Ditto: area 3b, National Park ----

@ Crystal's NationalParkTeacher1Script: the QUICK CLAW, once.
NationalPark_Teacher1Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_QUICK_CLAW, NationalPark_Teacher1GotQuickClaw
	msgbox NationalPark_Teacher1Text, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, FALSE, NationalPark_Teacher1Done
	setflag FLAG_JOHTO_STORY_GOT_QUICK_CLAW
NationalPark_Teacher1GotQuickClaw:
	msgbox NationalPark_Teacher1Text_GotQuickClaw, MSGBOX_DEFAULT
NationalPark_Teacher1Done:
	release
	end

@ Crystal's NationalParkGameboyKidScript: he stands facing down again after talking.
NationalPark_GameboyKidScript::
	lock
	faceplayer
	msgbox NationalPark_GameboyKidText, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceDown
	waitmovement 0
	release
	end

NationalPark_Teacher1Text:
	.string "Pay attention, please!\p"
	.string "…Oops, I have to quit thinking like a\n"
	.string "teacher all the time.\p"
	.string "You must be a POKéMON trainer.\p"
	.string "Since you're working so hard, I want you\n"
	.string "to have this.$"
NationalPark_Teacher1Text_GotQuickClaw:
	.string "Let a POKéMON hold that QUICK CLAW.\p"
	.string "Sometimes it will strike first during\n"
	.string "battle.$"
@ Project Ditto: NEW LINE for Sasha's review (the Game Boy kid, for the Game Boy Advance: Crystal's is about printing out the POKéDEX)
NationalPark_GameboyKidText:
	.string "I'm checking my POKéDEX on my GAME BOY\n"
	.string "ADVANCE.\p"
	.string "It's so small, and it fits right in my\n"
	.string "pocket!$"

NationalPark_TrainerTipsSign::
	msgbox NationalPark_Text_Tips, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review
NationalPark_Text_Tips:
	.string "TRAINER TIPS\p"
	.string "In the Bug-Catching Contest, a catch\n"
	.string "with lots of HP left scores higher.$"

NationalPark_LassScript::
	msgbox NationalPark_Text_Lass, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
NationalPark_Text_Lass:
	.string "Look! Check out my bag!\p"
	.string "I drew my favorites from my POKéDEX and\n"
	.string "stuck them on it.$"

NationalPark_Youngster1Script::
	msgbox NationalPark_Text_Youngster1, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
NationalPark_Text_Youngster1:
	.string "I'm playing with my bug stickers. I have\n"
	.string "almost every one!$"

NationalPark_Youngster2Script::
	msgbox NationalPark_Text_Youngster2, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
NationalPark_Text_Youngster2:
	.string "I get the other kid's best sticker if I\n"
	.string "win.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for NationalPark, translated by tools/ditto/import_crystal_events.py.

NationalPark_MapScripts::
	.byte 0

NationalPark_PokefanFScript::
	msgbox NationalPark_PokefanFText, MSGBOX_NPC
	end

NationalPark_Teacher2Script::
	msgbox NationalPark_Teacher2Text, MSGBOX_NPC
	end

NationalPark_Persian::
	lock
	faceplayer
	playmoncry SPECIES_PERSIAN, CRY_MODE_NORMAL
	msgbox NationalPark_PersianText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

NationalPark_TrainerSchoolboyJack1::
	trainerbattle_single TRAINER_JOHTO_SCHOOLBOY_JACK1, NationalPark_SchoolboyJack1SeenText, NationalPark_SchoolboyJack1BeatenText
	msgbox NationalPark_SchoolboyJackTradeMonText_Placeholder, MSGBOX_AUTOCLOSE
	end

NationalPark_TrainerPokefanfBeverly1::
	trainerbattle_single TRAINER_JOHTO_POKEFANF_BEVERLY1, NationalPark_PokefanfBeverly1SeenText, NationalPark_PokefanfBeverly1BeatenText
	msgbox NationalPark_PokefanBeverlyCuteMonText, MSGBOX_AUTOCLOSE
	end

NationalPark_TrainerPokefanmWilliam::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_WILLIAM, NationalPark_PokefanmWilliamSeenText, NationalPark_PokefanmWilliamBeatenText
	msgbox NationalPark_PokefanmWilliamAfterBattleText, MSGBOX_AUTOCLOSE
	end

NationalPark_TrainerLassKrise::
	trainerbattle_single TRAINER_JOHTO_LASS_KRISE, NationalPark_LassKriseSeenText, NationalPark_LassKriseBeatenText
	msgbox NationalPark_LassKriseAfterBattleText, MSGBOX_AUTOCLOSE
	end

NationalPark_ParlyzHeal::
	finditem ITEM_ZINC
	end

NationalPark_RelaxationSquareSign::
	msgbox NationalPark_RelaxationSquareText, MSGBOX_SIGN
	end

NationalPark_BattleNoticeSign::
	msgbox NationalPark_BattleNoticeText, MSGBOX_SIGN
	end

NationalPark_PokefanFText:
	.string "This is MAIL I got from my daughter. It\n"
	.string "cheers me up.$"

NationalPark_Teacher2Text:
	.string "I take walks in the PARK, but I never go\n"
	.string "into the grass.\p"
	.string "Trainers always want to battle…$"

NationalPark_PersianText:
	.string "PERSIAN: Fufushaa!$"

NationalPark_SchoolboyJack1SeenText:
	.string "The world of POKéMON is deep.\p"
	.string "There are still lots of things we don't\n"
	.string "know.\p"
	.string "But I know more than you do!$"

NationalPark_SchoolboyJack1BeatenText:
	.string "Wha-wha-what?$"

NationalPark_SchoolboyJackTradeMonText_Placeholder:
	.string "There is a lot to learn.$"

NationalPark_PokefanfBeverly1SeenText:
	.string "My POKéMON are simply darling.\p"
	.string "Let me tell you how proud my darlings\n"
	.string "make me.$"

NationalPark_PokefanfBeverly1BeatenText:
	.string "I can beat you in pride, but…$"

NationalPark_PokefanBeverlyCuteMonText:
	.string "I must say, your POKéMON are quite\n"
	.string "cute, too.$"

NationalPark_PokefanmWilliamSeenText:
	.string "We adore our POKéMON, even if they\n"
	.string "dislike us.\p"
	.string "That's what being a FAN is about.$"

NationalPark_PokefanmWilliamBeatenText:
	.string "M-my POKéMON!$"

NationalPark_PokefanmWilliamAfterBattleText:
	.string "I lost the battle, but my POKéMON win\n"
	.string "the prize for being most lovely.$"

NationalPark_LassKriseSeenText:
	.string "Hello? Why are you staring at me?\p"
	.string "Oh, a battle?$"

NationalPark_LassKriseBeatenText:
	.string "…Hmmm…$"

NationalPark_LassKriseAfterBattleText:
	.string "I thought you were staring at me\n"
	.string "because I'm cute!$"

NationalPark_RelaxationSquareText:
	.string "RELAXATION SQUARE NATIONAL PARK$"

NationalPark_BattleNoticeText:
	.string "What is this notice?\p"
	.string "Please battle only in the grass.\p"
	.string "NATIONAL PARK WARDEN'S OFFICE$"
@ END ditto:import_crystal_events
