@ Project Ditto: the CAPTAIN, the lost girl and her grandfather, hand-scripted from Crystal.
FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptain::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_SHIP_FIRST_TIME, FastShipCaptain_EventScript_Later
	msgbox FastShipCaptain_Text_SSAquaCaptainExhaustingText
	release
	end

FastShipCaptain_EventScript_Later::
	msgbox FastShipCaptain_Text_SSAquaCaptainHowDoYouLikeText
	release
	end

@ She leads the player (both walk in the dark, as in Crystal) to her grandfather's cabin.
FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore::
	lockall
	turnobject LOCALID_SHIP_GIRL_WITH_CAPTAIN, DIR_EAST
	msgbox FastShipCaptain_Text_SSAquaGranddaughterCaptainPlayWithMeText
	closemessage
	applymovement LOCALID_SHIP_GIRL_WITH_CAPTAIN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox FastShipCaptain_Text_SSAquaGranddaughterHasToFindGrandpaText
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SHIP_GIRL_WITH_CAPTAIN
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 1, FastShipCaptain_EventScript_FromLeft
	call_if_eq VAR_0x8004, 2, FastShipCaptain_EventScript_FromAboveOrBelow
	setobjectxyperm LOCALID_SHIP_GIRL_WITH_GRANDPA, 3, 19
	clearflag FLAG_JOHTO_HIDE_FAST_SHIP_CABINS_SE_SSE_CAPTAINS_CABIN_TWIN_1
	addobject LOCALID_SHIP_GIRL_WITH_GRANDPA
	turnobject LOCALID_SHIP_GIRL_WITH_GRANDPA, DIR_NORTH
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	fadescreen FADE_FROM_BLACK
	turnobject LOCALID_SHIP_GRANDPA, DIR_SOUTH
	applymovement LOCALID_SHIP_GRANDPA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SHIP_GIRL_WITH_GRANDPA, FastShipCaptain_Movement_GirlEnters
	waitmovement 0
	turnobject LOCALID_SHIP_GRANDPA, DIR_EAST
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, FastShipCaptain_EventScript_PlayedWithGirl
	msgbox FastShipCaptain_Text_SSAquaGranddaughterWasPlayingMText
	goto FastShipCaptain_EventScript_Thanks

FastShipCaptain_EventScript_PlayedWithGirl::
	msgbox FastShipCaptain_Text_SSAquaGranddaughterWasPlayingFText
FastShipCaptain_EventScript_Thanks::
	closemessage
	turnobject LOCALID_SHIP_GIRL_WITH_GRANDPA, DIR_SOUTH
	applymovement LOCALID_SHIP_GRANDPA, FastShipCaptain_Movement_GrandpaApproaches
	waitmovement 0
	msgbox FastShipCaptain_Text_SSAquaEntertainedGranddaughterText
	setvar VAR_JOHTO_SHIP_SCENE, 0
	msgbox FastShipCaptain_Text_SSAquaGrandpaHaveThisText
	giveitem ITEM_METAL_COAT
	goto_if_eq VAR_RESULT, FALSE, FastShipCaptain_EventScript_Docking
	setflag FLAG_JOHTO_SHIP_GOT_METAL_COAT
FastShipCaptain_EventScript_Docking::
	closemessage
	playse SE_DING_DONG
	delay 30
	msgbox FastShipCaptain_Text_SSAquaHasArrivedVermilionText
	setflag FLAG_JOHTO_SHIP_HAS_ARRIVED
	setflag FLAG_JOHTO_SHIP_FOUND_GIRL
	releaseall
	end

FastShipCaptain_EventScript_FromLeft::
	applymovement OBJ_EVENT_ID_PLAYER, FastShipCaptain_Movement_FromLeft
	waitmovement 0
	return

@ Standing above (2,24) or below (2,26) the girl.
FastShipCaptain_EventScript_FromAboveOrBelow::
	call_if_eq VAR_0x8005, 24, FastShipCaptain_EventScript_FromAbove
	call_if_eq VAR_0x8005, 26, FastShipCaptain_EventScript_FromBelow
	return

FastShipCaptain_EventScript_FromAbove::
	applymovement OBJ_EVENT_ID_PLAYER, FastShipCaptain_Movement_FromAbove
	waitmovement 0
	return

FastShipCaptain_EventScript_FromBelow::
	applymovement OBJ_EVENT_ID_PLAYER, FastShipCaptain_Movement_FromBelow
	waitmovement 0
	return

FastShipCaptain_Movement_FromLeft:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

FastShipCaptain_Movement_FromAbove:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

FastShipCaptain_Movement_FromBelow:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

FastShipCaptain_Movement_GirlEnters:
	walk_up
	walk_up
	face_left
	step_end

FastShipCaptain_Movement_GrandpaApproaches:
	walk_down
	step_end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpa::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_SHIP_GOT_METAL_COAT, FastShipCaptain_EventScript_Travelling
	goto_if_set FLAG_JOHTO_SHIP_FOUND_GIRL, FastShipCaptain_EventScript_GiveCoatLater
	msgbox FastShipCaptain_Text_SSAquaCantFindGranddaughterText
	setvar VAR_JOHTO_SHIP_SCENE, 0
	release
	end

FastShipCaptain_EventScript_GiveCoatLater::
	msgbox FastShipCaptain_Text_SSAquaGrandpaHaveThisText
	giveitem ITEM_METAL_COAT
	goto_if_eq VAR_RESULT, FALSE, FastShipCaptain_EventScript_Release
	setflag FLAG_JOHTO_SHIP_GOT_METAL_COAT
FastShipCaptain_EventScript_Release::
	release
	end

FastShipCaptain_EventScript_Travelling::
	msgbox FastShipCaptain_Text_SSAquaGrandpaTravellingText
	release
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterAfter::
	msgbox FastShipCaptain_Text_SSAquaGranddaughterHadFunText, MSGBOX_NPC
	end

FastShipCaptain_Text_SSAquaCaptainExhaustingText:
	.string "Whew! Thanks for coming along.\p"
	.string "Keeping that little girl amused was\n"
	.string "exhausting.$"

FastShipCaptain_Text_SSAquaCaptainHowDoYouLikeText:
	.string "How do you like S.S.AQUA's ride?\p"
	.string "She practically skates across the\n"
	.string "waves.$"

FastShipCaptain_Text_SSAquaCantFindGranddaughterText:
	.string "Oh, hello…\p"
	.string "I still can't find my granddaughter.\p"
	.string "If she's on the ship, that's OK.\p"
	.string "She's an energetic child, so she may be\n"
	.string "bugging someone. I'm worried…$"

FastShipCaptain_Text_SSAquaEntertainedGranddaughterText:
	.string "{PLAYER}, was it? I heard you\n"
	.string "entertained my granddaughter.\p"
	.string "I want to thank you for that.$"

FastShipCaptain_Text_SSAquaGrandpaHaveThisText:
	.string "I know! I'd like you to have this!$"

FastShipCaptain_Text_SSAquaGrandpaTravellingText:
	.string "We're traveling around the world.$"

FastShipCaptain_Text_SSAquaGranddaughterCaptainPlayWithMeText:
	.string "CAPTAIN, play with me, please?\p"
	.string "I'm bored! I want to play more!$"

FastShipCaptain_Text_SSAquaGranddaughterHasToFindGrandpaText:
	.string "Hi! Will you play with me?\p"
	.string "…Oh!\p"
	.string "Grandpa's worried about me?\p"
	.string "I have to go!\p"
	.string "I have to go find Grandpa!$"

FastShipCaptain_Text_SSAquaGranddaughterWasPlayingMText:
	.string "Grandpa, here I am! I was playing with\n"
	.string "the CAPTAIN and this guy!$"

FastShipCaptain_Text_SSAquaGranddaughterWasPlayingFText:
	.string "Grandpa, here I am! I was playing with\n"
	.string "the CAPTAIN and this big girl!$"

FastShipCaptain_Text_SSAquaGranddaughterHadFunText:
	.string "I had lots of fun playing!$"

FastShipCaptain_Text_SSAquaHasArrivedVermilionText:
	.string "FAST SHIP S.S.AQUA has arrived in\n"
	.string "VERMILION CITY.$"

@ Project Ditto: NEW LINE for Sasha's review (no radio in this game)
FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText:
	.string "Ssh! My brain is picking up strange\n"
	.string "signals!$"

@ Project Ditto: NEW LINE for Sasha's review (no radio in this game)
FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyAfterBattleText:
	.string "I get it. You can feel land getting\n"
	.string "closer on the FAST SHIP.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShipCabins_SE_SSE_CaptainsCabin, translated by tools/ditto/import_crystal_events.py.

FastShipCabins_SE_SSE_CaptainsCabin_MapScripts::
	.byte 0

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmColin::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_COLIN, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg1::
	trainerbattle_single TRAINER_JOHTO_TWINS_MEGANDPEG1, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1BeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1AfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg2::
	trainerbattle_single TRAINER_JOHTO_TWINS_MEGANDPEG2, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2BeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2AfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPsychicRodney::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_RODNEY, FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText, FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmJeremy::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_JEREMY, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanfGeorgia::
	trainerbattle_single TRAINER_JOHTO_POKEFANF_GEORGIA, FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerSupernerdShawn::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_SHAWN, FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText, FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_FastShipCaptainsCabinTrashcan::
	goto DittoJohto_EventScript_TrashCan

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText:
	.string "Hey, kid! Want to battle with me?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinBeatenText:
	.string "You're strong!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinAfterBattleText:
	.string "You're traveling all alone?\p"
	.string "Isn't your mom worried?$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText:
	.string "You think I'm a baby? That's not fair!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1BeatenText:
	.string "Oh! We lost!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1AfterBattleText:
	.string "Baby is a rude name to call us girls!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText:
	.string "I'm not a baby!\p"
	.string "That's not nice to say to a lady!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2BeatenText:
	.string "Oh! We lost!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2AfterBattleText:
	.string "Sometimes, kids are smarter than\n"
	.string "grown-ups!$"

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyBeatenText:
	.string "…I hear something!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText:
	.string "What do you think? My POKéMON are\n"
	.string "beautiful, yes?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyBeatenText:
	.string "Oh, no! My beautiful POKéMON!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyAfterBattleText:
	.string "I must go to the POKéMON SALON and fix\n"
	.string "them up nice!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText:
	.string "I'm going to shop at the DEPT.STORE and\n"
	.string "then…$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaBeatenText:
	.string "What was I going to do?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaAfterBattleText:
	.string "Oh, yes! I have to get my POKéMON out of\n"
	.string "DAY-CARE!$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText:
	.string "What kinds of POKé BALLS do you have\n"
	.string "with you?$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnBeatenText:
	.string "Wait! Stop! Don't! Please!$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnAfterBattleText:
	.string "You should use the right BALLS to fit\n"
	.string "the situation.$"
@ END ditto:import_crystal_events
