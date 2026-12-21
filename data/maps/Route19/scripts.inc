@ Project Ditto: the Team Rocket sea blockade, southern half (new to this game; route.md, "Gates
@ inside Kanto"; kanto_scripting.md, area 7). Route 19 below Fuchsia opens onto the same sea as
@ Route 21, so it is shut the same way as area 1 shut Route 21 South: row y = 12 (the narrowest
@ line, the sandy beach south of the ledges) has boats on the water at x = 7, 8, 16 and Rocket
@ grunts on the sand at x = 9-12, 14, 15 (13 is the route sign). All are hidden by
@ FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE, which Silph Co. sets with FLAG_KANTO_STORY_SILPH_CLEARED, and
@ which this map also sets on entry once SILPH_CLEARED is set. tools/ditto/check_kanto_sea.py proves
@ that, with both blockades up, nothing from Fuchsia or Pallet reaches Route 20, Seafoam or Cinnabar.
Route19_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route19_OnTransition
	.byte 0

Route19_OnTransition::
	call_if_set FLAG_KANTO_STORY_SILPH_CLEARED, Route19_EventScript_LiftBlockade
	end

Route19_EventScript_LiftBlockade::
	setflag FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE
	return

Route19_EventScript_RocketBoat::
	msgbox Route19_Text_RocketBoat, MSGBOX_SIGN
	end

Route19_EventScript_RocketGrunt::
	msgbox Route19_Text_RocketGrunt, MSGBOX_NPC
	end

Route19_Text_RocketBoat:
	.string "A TEAM ROCKET patrol boat blocks\n"
	.string "the way.\p"
	.string "ROCKET: Turn back, kid! Nobody\n"
	.string "sails south while we're on watch!$"

Route19_Text_RocketGrunt:
	.string "This sea belongs to TEAM ROCKET!\p"
	.string "The boss's orders: nobody gets\n"
	.string "through to SEAFOAM or CINNABAR.\p"
	.string "Now scram!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route19, translated by tools/ditto/import_frlg_events.py.

Route19_EventScript_Reece::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_REECE, Route19_Text_ReeceIntro, Route19_Text_ReeceDefeat
	msgbox Route19_Text_ReecePostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Richard::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_RICHARD, Route19_Text_RichardIntro, Route19_Text_RichardDefeat
	msgbox Route19_Text_RichardPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Tony::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_TONY, Route19_Text_TonyIntro, Route19_Text_TonyDefeat
	msgbox Route19_Text_TonyPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Matthew::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_MATTHEW, Route19_Text_MatthewIntro, Route19_Text_MatthewDefeat
	msgbox Route19_Text_MatthewPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Douglas::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_DOUGLAS, Route19_Text_DouglasIntro, Route19_Text_DouglasDefeat
	msgbox Route19_Text_DouglasPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_David::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_DAVID, Route19_Text_DavidIntro, Route19_Text_DavidDefeat
	msgbox Route19_Text_DavidPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Axle::
	trainerbattle_single TRAINER_KANTO_SWIMMER_MALE_AXLE, Route19_Text_AxleIntro, Route19_Text_AxleDefeat
	msgbox Route19_Text_AxlePostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Alice::
	trainerbattle_single TRAINER_KANTO_SWIMMER_FEMALE_ALICE, Route19_Text_AliceIntro, Route19_Text_AliceDefeat
	msgbox Route19_Text_AlicePostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Connie::
	trainerbattle_single TRAINER_KANTO_SWIMMER_FEMALE_CONNIE, Route19_Text_ConnieIntro, Route19_Text_ConnieDefeat
	msgbox Route19_Text_ConniePostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Anya::
	trainerbattle_single TRAINER_KANTO_SWIMMER_FEMALE_ANYA, Route19_Text_AnyaIntro, Route19_Text_AnyaDefeat
	msgbox Route19_Text_AnyaPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Lia::
	trainerbattle_double TRAINER_KANTO_SIS_AND_BRO_LIA_LUC, Route19_Text_LiaIntro, Route19_Text_LiaDefeat, Route19_Text_LiaNotEnoughMons
	msgbox Route19_Text_LiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_Luc::
	trainerbattle_double TRAINER_KANTO_SIS_AND_BRO_LIA_LUC, Route19_Text_LucIntro, Route19_Text_LucDefeat, Route19_Text_LucNotEnoughMons
	msgbox Route19_Text_LucPostBattle, MSGBOX_AUTOCLOSE
	end

Route19_EventScript_RouteSign::
	msgbox Route19_Text_RouteSign, MSGBOX_SIGN
	end

Route19_Text_ReeceIntro:
	.string "Wait! Slow down!\n"
	.string "You'll have a heart attack!$"

Route19_Text_ReeceDefeat:
	.string "Ooh!\n"
	.string "That's chilly!$"

Route19_Text_ReecePostBattle:
	.string "Watch out for TENTACOOL.\n"
	.string "They sting so painfully.$"

Route19_Text_RichardIntro:
	.string "I have to exercise and warm up\n"
	.string "before going out for a swim.$"

Route19_Text_RichardDefeat:
	.string "All warmed up!$"

Route19_Text_RichardPostBattle:
	.string "Thanks, kid!\n"
	.string "I'm ready for a swim.$"

Route19_Text_TonyIntro:
	.string "I look at the sea to forget all\n"
	.string "the bad things that happened.$"

Route19_Text_TonyDefeat:
	.string "Ooh!\n"
	.string "Traumatic!$"

Route19_Text_TonyPostBattle:
	.string "I'm looking at the sea to forget\n"
	.string "the bad thing that happened!$"

Route19_Text_MatthewIntro:
	.string "I love swimming!\n"
	.string "What about you?$"

Route19_Text_MatthewDefeat:
	.string "Belly flop!$"

Route19_Text_MatthewPostBattle:
	.string "I can beat even marine POKéMON\n"
	.string "at swimming.$"

Route19_Text_DouglasIntro:
	.string "What's beyond the horizon?$"

Route19_Text_DouglasDefeat:
	.string "Glub!$"

Route19_Text_DouglasPostBattle:
	.string "I see a couple of islands over\n"
	.string "yonder!$"

Route19_Text_DavidIntro:
	.string "I tried diving for POKéMON, but it\n"
	.string "was a no-go.$"

Route19_Text_DavidDefeat:
	.string "Help!$"

Route19_Text_DavidPostBattle:
	.string "I guess you have to fish for sea\n"
	.string "POKéMON.$"

Route19_Text_AxleIntro:
	.string "Ahoy, there!\n"
	.string "These waters are treacherous!$"

Route19_Text_AxleDefeat:
	.string "Ooh!\n"
	.string "Dangerous!$"

Route19_Text_AxlePostBattle:
	.string "M-my legs! They cramped up!\n"
	.string "Glub, glub…$"

Route19_Text_AliceIntro:
	.string "Swimming's great!\n"
	.string "Sunburns aren't!$"

Route19_Text_AliceDefeat:
	.string "Shocker!$"

Route19_Text_AlicePostBattle:
	.string "My boyfriend wanted to swim to\n"
	.string "SEAFOAM ISLANDS.$"

Route19_Text_ConnieIntro:
	.string "I swam here with my friends…\n"
	.string "I'm tired…$"

Route19_Text_ConnieDefeat:
	.string "I'm exhausted…$"

Route19_Text_ConniePostBattle:
	.string "If I were to ride a POKéMON on\n"
	.string "the sea, I'd like a LAPRAS.\p"
	.string "LAPRAS is so big, I bet it\n"
	.string "would keep me dry on water.$"

Route19_Text_AnyaIntro:
	.string "Oh, I just love your ride!\n"
	.string "Can I have it if I win?$"

Route19_Text_AnyaDefeat:
	.string "Oh! I lost!$"

Route19_Text_AnyaPostBattle:
	.string "It's still a long way to go to\n"
	.string "SEAFOAM ISLANDS…\p"
	.string "I want to go back to FUCHSIA…$"

Route19_Text_LiaIntro:
	.string "LIA: I'm looking after my brother.\n"
	.string "He just became a TRAINER.$"

Route19_Text_LiaDefeat:
	.string "LIA: That's no way to treat my\n"
	.string "little brother!$"

Route19_Text_LiaNotEnoughMons:
	.string "LIA: I want to battle together\n"
	.string "with my little brother.\p"
	.string "Don't you have two POKéMON?$"

Route19_Text_LiaPostBattle:
	.string "LIA: Do you have a younger\n"
	.string "brother?\p"
	.string "I hope you're teaching him all\n"
	.string "sorts of things.$"

Route19_Text_LucIntro:
	.string "LUC: My big sis taught me how\n"
	.string "to swim and train POKéMON.$"

Route19_Text_LucDefeat:
	.string "LUC: Oh, wow!\n"
	.string "Someone tougher than my big sis!$"

Route19_Text_LucNotEnoughMons:
	.string "LUC: I don't want to if I can't\n"
	.string "battle you with my big sis.\p"
	.string "Don't you have two POKéMON?$"

Route19_Text_LucPostBattle:
	.string "LUC: My big sis is strong and nice.\n"
	.string "I think she's awesome!$"

Route19_Text_RouteSign:
	.string "SEA ROUTE 19\n"
	.string "FUCHSIA CITY - SEAFOAM ISLANDS$"
@ END ditto:import_frlg_events
