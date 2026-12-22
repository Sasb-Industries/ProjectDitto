@ Project Ditto: Snorlax, hand-scripted from FireRed (Route12_EventScript_Snorlax; kanto_scripting.md, area 5).
@ Needs the POKe FLUTE (area 4 gives it; the item is checked, so either source works). Like FireRed,
@ it is gone for good once woken: beaten, caught or run from. FLAG_SYS_CTRL_OBJ_DELETE is set
@ during the battle so OnResume removes the sprite when the field comes back.
Route12_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route12_OnResume
	.byte 0

Route12_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route12_EventScript_RemoveSnorlax
	end

Route12_EventScript_RemoveSnorlax::
	removeobject VAR_LAST_TALKED
	return

Route12_EventScript_Snorlax::
	lock
	faceplayer
	checkitem ITEM_POKE_FLUTE
	goto_if_eq VAR_RESULT, FALSE, Route12_EventScript_SnorlaxNoPokeFlute
	msgbox Route12_Text_WantToUsePokeFlute, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route12_EventScript_DontUsePokeFlute
	message Route12_Text_PlayedPokeFlute
	waitmessage
	playfanfare MUS_RG_POKE_FLUTE
	waitfanfare
	msgbox Route12_Text_SnorlaxWokeUp
	closemessage
	setwildbattle SPECIES_SNORLAX, 45  @ the koga stage's wild level (kanto_levels.py), rounded to a multiple of 5 (Sasha, 2026-12-21)
	waitse
	playmoncry SPECIES_SNORLAX, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_KANTO_HIDE_ROUTE_12_SNORLAX
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route12_EventScript_FoughtSnorlax
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Route12_EventScript_FoughtSnorlax
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, Route12_EventScript_FoughtSnorlax
	release
	end

Route12_EventScript_DontUsePokeFlute::
	release
	end

Route12_EventScript_FoughtSnorlax::
	msgbox Route12_Text_SnorlaxReturnedToMountains
	release
	end

Route12_EventScript_SnorlaxNoPokeFlute::
	msgbox Route12_Text_MonSprawledOutInSlumber
	release
	end

Route12_Text_WantToUsePokeFlute:
	.string "Want to use the POKé FLUTE?$"

Route12_Text_PlayedPokeFlute:
	.string "{PLAYER} played the POKé FLUTE.$"

Route12_Text_SnorlaxWokeUp:
	.string "SNORLAX woke up!\p"
	.string "It attacked in a grumpy rage!$"

Route12_Text_SnorlaxReturnedToMountains:
	.string "SNORLAX calmed down.\n"
	.string "It gave a huge yawn…\l"
	.string "And returned to the mountains.$"

Route12_Text_MonSprawledOutInSlumber:
	.string "A POKéMON is sprawled out in\n"
	.string "a deep and comfortable slumber.$"


@ Project Ditto: Route 12 pier blockers (docs/ditto/kanto_gates.md). The player arrives with Surf, so the
@ water either side of the sleeping Snorlax (14,70) can be crossed. Row y = 88 has only four open tiles:
@ the pier at x = 8, 9 (fishermen) and the water at x = 20, 21 (boats with nets). All four are hidden by
@ FLAG_KANTO_HIDE_ROUTE_12_SNORLAX, which is set when the Snorlax is gone.
Route12_EventScript_PierGuard::
	msgbox Route12_Text_PierGuard, MSGBOX_NPC
	end

Route12_EventScript_NetBoat::
	msgbox Route12_Text_NetBoat, MSGBOX_SIGN
	end

Route12_Text_PierGuard:
	.string "The pier's closed. A huge POKéMON\n"
	.string "is asleep up the road.\p"
	.string "We've strung nets across the water\n"
	.string "so nobody wakes it.$"

Route12_Text_NetBoat:
	.string "Fishing nets are strung across the\n"
	.string "water here. No boat gets through.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route12, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME Route12_OnResume

Route12_EventScript_Ned::
	trainerbattle_single TRAINER_KANTO_FISHERMAN_NED, Route12_Text_NedIntro, Route12_Text_NedDefeat
	msgbox Route12_Text_NedPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_Chip::
	trainerbattle_single TRAINER_KANTO_FISHERMAN_CHIP, Route12_Text_ChipIntro, Route12_Text_ChipDefeat
	msgbox Route12_Text_ChipPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_Hank::
	trainerbattle_single TRAINER_KANTO_FISHERMAN_HANK, Route12_Text_HankIntro, Route12_Text_HankDefeat
	msgbox Route12_Text_HankPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_Elliot::
	trainerbattle_single TRAINER_KANTO_FISHERMAN_ELLIOT, Route12_Text_ElliotIntro, Route12_Text_ElliotDefeat
	msgbox Route12_Text_ElliotPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_Luca::
	trainerbattle_single TRAINER_KANTO_ROCKER_LUCA, Route12_Text_LucaIntro, Route12_Text_LucaDefeat
	msgbox Route12_Text_LucaPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_Justin::
	trainerbattle_single TRAINER_KANTO_CAMPER_JUSTIN, Route12_Text_JustinIntro, Route12_Text_JustinDefeat
	msgbox Route12_Text_JustinPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_Andrew::
	trainerbattle_single TRAINER_KANTO_FISHERMAN_ANDREW, Route12_Text_AndrewIntro, Route12_Text_AndrewDefeat
	msgbox Route12_Text_AndrewPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_ItemTM48::
	finditem ITEM_TM48
	end

Route12_EventScript_ItemIron::
	finditem ITEM_IRON
	end

Route12_EventScript_Gia::
	trainerbattle_double TRAINER_KANTO_YOUNG_COUPLE_GIA_JES, Route12_Text_GiaIntro, Route12_Text_GiaDefeat, Route12_Text_GiaNotEnoughMons
	msgbox Route12_Text_GiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_Jes::
	trainerbattle_double TRAINER_KANTO_YOUNG_COUPLE_GIA_JES, Route12_Text_JesIntro, Route12_Text_JesDefeat, Route12_Text_JesNotEnoughMons
	msgbox Route12_Text_JesPostBattle, MSGBOX_AUTOCLOSE
	end

Route12_EventScript_RouteSign::
	msgbox Route12_Text_RouteSign, MSGBOX_SIGN
	end

Route12_EventScript_FishingSign::
	msgbox Route12_Text_SportfishingArea, MSGBOX_SIGN
	end

Route12_Text_NedIntro:
	.string "Yeah!\n"
	.string "I got a bite here!$"

Route12_Text_NedDefeat:
	.string "Tch!\n"
	.string "Just a small fry…$"

Route12_Text_NedPostBattle:
	.string "Hang on!\n"
	.string "My line's snagged!$"

Route12_Text_ChipIntro:
	.string "Be patient.\n"
	.string "Fishing is a waiting game.$"

Route12_Text_ChipDefeat:
	.string "That one got away!$"

Route12_Text_ChipPostBattle:
	.string "With a better ROD, I could catch\n"
	.string "better POKéMON…$"

Route12_Text_HankIntro:
	.string "The FISHING FOOL versus POKéMON\n"
	.string "KID!$"

Route12_Text_HankDefeat:
	.string "Touch too much!$"

Route12_Text_HankPostBattle:
	.string "I guess you get to be good at\n"
	.string "what you like.\p"
	.string "Well, you beat me at POKéMON,\n"
	.string "but you can't top me at fishing.$"

Route12_Text_ElliotIntro:
	.string "I love fishing, don't get me wrong.\p"
	.string "But it'd be best if I also had more\n"
	.string "work.$"

Route12_Text_ElliotDefeat:
	.string "It's not easy…$"

Route12_Text_ElliotPostBattle:
	.string "It's all right.\n"
	.string "Losing doesn't bug me anymore.$"

Route12_Text_LucaIntro:
	.string "Electricity is my specialty.\p"
	.string "I don't know a thing about POKéMON\n"
	.string "of the sea, though.$"

Route12_Text_LucaDefeat:
	.string "Unplugged!$"

Route12_Text_LucaPostBattle:
	.string "Water conducts electricity, so you\n"
	.string "should zap sea POKéMON.$"

Route12_Text_JustinIntro:
	.string "I'm searching for a MOON STONE.\n"
	.string "Have you found one?$"

Route12_Text_JustinDefeat:
	.string "Oww!$"

Route12_Text_JustinPostBattle:
	.string "I could have made my POKéMON\n"
	.string "evolve with a MOON STONE.\p"
	.string "I would have won then, I bet.$"

Route12_Text_AndrewIntro:
	.string "What's catching?\p"
	.string "You never know what you could\n"
	.string "catch!$"

Route12_Text_AndrewDefeat:
	.string "Lost it!$"

Route12_Text_AndrewPostBattle:
	.string "What, MAGIKARP?\p"
	.string "I catch them all the time, sure.\n"
	.string "But, boy are they wimpy.$"

Route12_Text_GiaIntro:
	.string "GIA: Hey, JES…\p"
	.string "If we win, I'll marry you!$"

Route12_Text_GiaDefeat:
	.string "GIA: Oh, but why?$"

Route12_Text_GiaNotEnoughMons:
	.string "GIA: I can't bear to battle\n"
	.string "without my JES!\p"
	.string "Don't you have one more POKéMON?$"

Route12_Text_GiaPostBattle:
	.string "GIA: JES, you silly!\n"
	.string "You ruined this!$"

Route12_Text_JesIntro:
	.string "JES: If I win, I'm going to\n"
	.string "propose to GIA.$"

Route12_Text_JesDefeat:
	.string "JES: Oh, please, why couldn't you\n"
	.string "let us win?$"

Route12_Text_JesNotEnoughMons:
	.string "JES: GIA and I, we'll be\n"
	.string "together forever.\p"
	.string "We won't battle unless you have\n"
	.string "two POKéMON of your own.$"

Route12_Text_JesPostBattle:
	.string "JES: Oh, GIA, forgive me,\n"
	.string "my love!$"

Route12_Text_RouteSign:
	.string "ROUTE 12 \n"
	.string "North to LAVENDER$"

Route12_Text_SportfishingArea:
	.string "SPORTFISHING AREA$"
@ END ditto:import_frlg_events
