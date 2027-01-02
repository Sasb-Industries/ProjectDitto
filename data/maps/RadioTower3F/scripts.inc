@ Hand-written (Project Ditto, Johto area 7): the card-key shutter (Crystal's RadioTower3FCardKeyShutterCallback
@ and CardKeySlotScript). The slot asks for the Director's CARD KEY flag as well as the item, because the
@ player may already hold a CARD KEY from SILPH CO.
RadioTower3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RadioTower3F_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, RadioTower3F_OnLoad
	.byte 0

RadioTower3F_OnTransition::
	call RadioTower_EventScript_SetObjects
	end

RadioTower3F_OnLoad::
	call_if_set FLAG_JOHTO_A7_USED_CARD_KEY, RadioTower3F_EventScript_OpenShutter
	end

@ Crystal blocks $2a (14,2) and $01 (14,4).
RadioTower3F_EventScript_OpenShutter::
	setmetatile 14, 2, METATILE_Johto_RadioTower_SHUTTER_SLOT, TRUE
	setmetatile 15, 2, METATILE_Johto_RadioTower_SHUTTER_WALL, TRUE
	setmetatile 14, 3, METATILE_Johto_RadioTower_SHUTTER_SLOTFOOT, FALSE
	setmetatile 15, 3, METATILE_Johto_RadioTower_FLOOR_SHADE, FALSE
	setmetatile 14, 4, METATILE_Johto_RadioTower_FLOOR, FALSE
	setmetatile 15, 4, METATILE_Johto_RadioTower_FLOOR, FALSE
	setmetatile 14, 5, METATILE_Johto_RadioTower_FLOOR, FALSE
	setmetatile 15, 5, METATILE_Johto_RadioTower_FLOOR, FALSE
	return

RadioTower3F_CardKeySlotScript::
	lockall
	msgbox RadioTower3F_Text_RadioTower3FCardKeySlotText, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_A7_USED_CARD_KEY, RadioTower3F_EventScript_SlotDone
	goto_if_unset FLAG_JOHTO_A7_GOT_CARD_KEY, RadioTower3F_EventScript_SlotDone
	checkitem ITEM_CARD_KEY
	goto_if_eq VAR_RESULT, FALSE, RadioTower3F_EventScript_SlotDone
	msgbox RadioTower3F_Text_InsertedTheCardKeyText, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A7_USED_CARD_KEY
	playse SE_DOOR
	call RadioTower3F_EventScript_OpenShutter
	special DrawWholeMapView
	waitse
RadioTower3F_EventScript_SlotDone::
	releaseall
	end

RadioTower3F_GymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower3F_EventScript_GuideNoRockets
	msgbox RadioTower3F_Text_RadioTower3FGymGuideText_Rockets, MSGBOX_DEFAULT
	release
	end

RadioTower3F_EventScript_GuideNoRockets::
	msgbox RadioTower3F_Text_RadioTower3FGymGuideText, MSGBOX_DEFAULT
	release
	end

RadioTower3F_CooltrainerFScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A7_GOT_SUNNY_DAY, RadioTower3F_EventScript_GotSunnyDay
	goto_if_set FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, RadioTower3F_EventScript_GiveSunnyDay
	goto_if_set FLAG_JOHTO_A7_USED_CARD_KEY, RadioTower3F_EventScript_IsDirectorSafe
	msgbox RadioTower3F_Text_RadioTower3FCooltrainerFPleaseSaveDirectorText, MSGBOX_DEFAULT
	release
	end

RadioTower3F_EventScript_IsDirectorSafe::
	msgbox RadioTower3F_Text_RadioTower3FCooltrainerFIsDirectorSafeText, MSGBOX_DEFAULT
	release
	end

RadioTower3F_EventScript_GiveSunnyDay::
	msgbox RadioTower3F_Text_RadioTower3FCooltrainerFYoureMyHeroText, MSGBOX_DEFAULT
	@ Project Ditto: a SUN STONE, not Crystal's TM (SUNNY DAY lies free in KANTO's SAFARI ZONE).
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, RadioTower3F_EventScript_SunnyDayNoRoom
	setflag FLAG_JOHTO_A7_GOT_SUNNY_DAY
	msgbox RadioTower3F_Text_RadioTower3FCooltrainerFItsSunnyDayText, MSGBOX_DEFAULT
RadioTower3F_EventScript_SunnyDayNoRoom::
	release
	end

RadioTower3F_EventScript_GotSunnyDay::
	msgbox RadioTower3F_Text_RadioTower3FCooltrainerFYouWereMarvelousText, MSGBOX_DEFAULT
	release
	end

RadioTower3F_Text_RadioTower3FCardKeySlotText:
	.string "It's the CARD KEY slot.$"

RadioTower3F_Text_InsertedTheCardKeyText:
	.string "{PLAYER} inserted the CARD KEY.$"

RadioTower3F_Text_RadioTower3FGymGuideText_Rockets:
	.string "To trainers, POKéMON are their beloved\n"
	.string "partners.\p"
	.string "It's terrible how TEAM ROCKET is trying\n"
	.string "to control POKéMON.$"

RadioTower3F_Text_RadioTower3FGymGuideText:
	.string "We run 24 hours a day to broadcast\n"
	.string "entertaining programs.\p"
	.string "I'll do my best to run around the clock\n"
	.string "too!$"

RadioTower3F_Text_RadioTower3FCooltrainerFPleaseSaveDirectorText:
	.string "The TEAM ROCKET boss has locked\n"
	.string "himself in.\p"
	.string "But the DIRECTOR can open it.\p"
	.string "He's up on the fifth floor.\p"
	.string "Please save him!$"

RadioTower3F_Text_RadioTower3FCooltrainerFIsDirectorSafeText:
	.string "Is the DIRECTOR safe?$"

RadioTower3F_Text_RadioTower3FCooltrainerFYoureMyHeroText:
	.string "Thank you! You're my hero!\p"
	.string "This is a token of my appreciation.$"

@ Project Ditto: NEW LINE for Sasha's review
RadioTower3F_Text_RadioTower3FCooltrainerFItsSunnyDayText:
	.string "It's a SUN STONE. I held it tight while\n"
	.string "the ROCKETS were here. It's yours now.$"

RadioTower3F_Text_RadioTower3FCooltrainerFYouWereMarvelousText:
	.string "You were simply marvelous!$"

@ Project Ditto: NEW LINE for Sasha's review (386 species, not 200)
RadioTower3F_SuperNerdText:
	.string "We have recordings of the cries of all\n"
	.string "POKéMON that have been found.\p"
	.string "We must have hundreds of kinds.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower3F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, RadioTower3FCardKeyShutterCallback

RadioTower3F_SuperNerdScript::
	msgbox RadioTower3F_SuperNerdText, MSGBOX_NPC
	end

RadioTower3F_TrainerGruntM7::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_7, RadioTower3F_GruntM7SeenText, RadioTower3F_GruntM7BeatenText
	msgbox RadioTower3F_GruntM7AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower3F_TrainerGruntM8::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_8, RadioTower3F_GruntM8SeenText, RadioTower3F_GruntM8BeatenText
	msgbox RadioTower3F_GruntM8AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower3F_TrainerGruntM9::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_9, RadioTower3F_GruntM9SeenText, RadioTower3F_GruntM9BeatenText
	msgbox RadioTower3F_GruntM9AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower3F_TrainerScientistMarc::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_MARC, RadioTower3F_ScientistMarcSeenText, RadioTower3F_ScientistMarcBeatenText
	msgbox RadioTower3F_ScientistMarcAfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower3F_PersonnelSign::
	msgbox RadioTower3F_PersonnelSignText, MSGBOX_SIGN
	end

RadioTower3F_PokemonMusicSign::
	msgbox RadioTower3F_PokemonMusicSignText, MSGBOX_SIGN
	end

RadioTower3F_GruntM7SeenText:
	.string "I've been given strict orders.\p"
	.string "I'm to crush anyone who challenges TEAM\n"
	.string "ROCKET!$"

RadioTower3F_GruntM7BeatenText:
	.string "What?!$"

RadioTower3F_GruntM7AfterBattleText:
	.string "I failed in my duties…\p"
	.string "I'll be docked pay for this…$"

RadioTower3F_GruntM8SeenText:
	.string "It feels great ordering POKéMON to\n"
	.string "commit crimes.$"

RadioTower3F_GruntM8BeatenText:
	.string "You're kidding!$"

RadioTower3F_GruntM8AfterBattleText:
	.string "I feel lousy over losing!\p"
	.string "Darn it! I hate useless POKéMON!$"

RadioTower3F_GruntM9SeenText:
	.string "Why did the shutter open? Did you have\n"
	.string "something to do with this?$"

RadioTower3F_GruntM9BeatenText:
	.string "I'm done for!$"

RadioTower3F_GruntM9AfterBattleText:
	.string "What?! You made it past our men in the\n"
	.string "UNDERGROUND?\p"
	.string "How could you?$"

RadioTower3F_ScientistMarcSeenText:
	.string "An unknown child wandering here?\p"
	.string "Who are you?$"

RadioTower3F_ScientistMarcBeatenText:
	.string "Tch! I took you too lightly!$"

RadioTower3F_ScientistMarcAfterBattleText:
	.string "Bwahahaha…\p"
	.string "I can transmit as strong a signal as I\n"
	.string "need from here.$"

RadioTower3F_PersonnelSignText:
	.string "3F PERSONNEL$"

RadioTower3F_PokemonMusicSignText:
	.string "POKéMON MUSIC with Host DJ BEN$"
@ END ditto:import_crystal_events
