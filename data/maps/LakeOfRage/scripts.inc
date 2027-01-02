
@ Hand scripts (Project Ditto, Johto area 6). Crystal's LakeOfRage.asm. Local ids are object order:
@ 1 Lance, 2 gramps, 9 Red Gyarados, 10 Wesley.
LakeOfRage_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_OnTransition
	.byte 0

@ Wesley of Wednesday (Crystal's LakeOfRageWesleyCallback): present on Wednesdays only.
LakeOfRage_OnTransition::
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_WEDNESDAY, LakeOfRage_WesleyAppears
	setflag FLAG_JOHTO_HIDE_LAKE_OF_RAGE_WESLEY_OF_WEDNESDAY
	end

LakeOfRage_WesleyAppears::
	clearflag FLAG_JOHTO_HIDE_LAKE_OF_RAGE_WESLEY_OF_WEDNESDAY
	end

@ The Red Gyarados is the first thing the player meets here. Crystal: Lv 30, always shiny, the Red
@ Scale is given even if it runs, and Lance shows up afterwards. Here: Lv 70 (a multiple of 5; the stage's wild
@ band 64-67). It is a normal static encounter; the Red Scale is given when the battle ends
@ unless the player blacks out.
LakeOfRage_RedGyarados::
	lock
	faceplayer
	msgbox LakeOfRage_Text_GyaradosCryText, MSGBOX_DEFAULT
	delay 15
	playmoncry SPECIES_GYARADOS, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_GYARADOS, 70
	special DittoMakeScriptedWildMonShiny
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setflag FLAG_JOHTO_HIDE_LAKE_OF_RAGE_RED_GYARADOS
	removeobject 9
	giveitem ITEM_RED_SCALE
	msgbox LakeOfRage_Text_GotRedScaleText, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_JOHTO_HIDE_LAKE_OF_RAGE_LANCE
	addobject 1
	release
	end

LakeOfRage_LanceScript::
	lock
	goto_if_set FLAG_JOHTO_A6_LANCE_REFUSED, LakeOfRage_LanceAskAgain
	msgbox LakeOfRage_Text_LanceForcedToEvolveText, MSGBOX_DEFAULT
	faceplayer
	msgbox LakeOfRage_Text_LanceIntroText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LakeOfRage_LanceRefused
	goto LakeOfRage_LanceAgreed

LakeOfRage_LanceAskAgain::
	faceplayer
	msgbox LakeOfRage_Text_LanceAskHelpText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LakeOfRage_LanceRefused
	goto LakeOfRage_LanceAgreed

LakeOfRage_LanceAgreed::
	msgbox LakeOfRage_Text_LanceRadioSignalText, MSGBOX_DEFAULT
	closemessage
	@ Crystal's teleport_from: he spins and rises away
	playse SE_WARP_IN
	applymovement 1, LakeOfRage_Movement_LanceTeleports
	waitmovement 0
	removeobject 1
	setflag FLAG_JOHTO_HIDE_LAKE_OF_RAGE_LANCE
	clearflag FLAG_JOHTO_HIDE_MAHOGANY_MART_LANCE_AND_DRAGONITE
	setflag FLAG_JOHTO_A6_LANCE_AGREED
	setvar VAR_JOHTO_A6_MART_SCENE, 1
	release
	end

LakeOfRage_LanceRefused::
	msgbox LakeOfRage_Text_LanceRefusedText, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A6_LANCE_REFUSED
	release
	end

LakeOfRage_Movement_LanceTeleports:
	face_down
	delay_4
	face_left
	delay_4
	face_up
	delay_4
	face_right
	delay_4
	face_down
	delay_2
	face_left
	delay_2
	face_up
	delay_2
	face_right
	delay_2
	fly_up
	step_end

LakeOfRage_GrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, LakeOfRage_GrampsCleared
	msgbox LakeOfRage_Text_GrampsText, MSGBOX_DEFAULT
	release
	end

LakeOfRage_GrampsCleared::
	msgbox LakeOfRage_Text_GrampsTextClearedRocketHideout, MSGBOX_DEFAULT
	release
	end

@ Wesley of Wednesday gives a Black Belt (Crystal's BLACKBELT_I) the first Wednesday the player meets him.
LakeOfRage_WesleyScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A6_GOT_BLACK_BELT, LakeOfRage_WesleyWednesday
	getweekday
	goto_if_ne VAR_RESULT, WEEKDAY_WEDNESDAY, LakeOfRage_WesleyNotWednesday
	goto_if_set FLAG_JOHTO_A6_MET_WESLEY, LakeOfRage_WesleyMet
	msgbox LakeOfRage_Text_MeetWesleyText, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A6_MET_WESLEY
LakeOfRage_WesleyMet::
	msgbox LakeOfRage_Text_WesleyGivesGiftText, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_BELT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_JOHTO_A6_GOT_BLACK_BELT
	msgbox LakeOfRage_Text_WesleyGaveGiftText, MSGBOX_DEFAULT
	release
	end

LakeOfRage_WesleyWednesday::
	msgbox LakeOfRage_Text_WesleyWednesdayText, MSGBOX_DEFAULT
	release
	end

LakeOfRage_WesleyNotWednesday::
	msgbox LakeOfRage_Text_WesleyNotWednesdayText, MSGBOX_DEFAULT
	release
	end

@ Crystal: the sign shows the Magikarp record once the base is cleared (the owner's name is not kept).
LakeOfRage_MagikarpHouseSignScript::
	lockall
	msgbox LakeOfRage_Text_FishingGurusHouseSignText, MSGBOX_DEFAULT
	goto_if_unset FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, LakeOfRage_MagikarpHouseSignEnd
	special DittoBufferMagikarpRecord
	msgbox LakeOfRage_Text_MagikarpRecordText, MSGBOX_DEFAULT
LakeOfRage_MagikarpHouseSignEnd::
	releaseall
	end

LakeOfRage_Text_MagikarpRecordText:
	.string "CURRENT RECORD\n"
	.string "{STR_VAR_1}$"

LakeOfRage_Text_LanceForcedToEvolveText:
	.string "This lake is full of GYARADOS but\n"
	.string "nothing else…\p"
	.string "So the MAGIKARP are being forced to\n"
	.string "evolve…$"

@ Project Ditto: NEW LINE for Sasha's review (the SILPH CO. page)
LakeOfRage_Text_LanceIntroText:
	.string "Did you come here because of the\n"
	.string "rumors?\p"
	.string "You're {PLAYER}? I'm LANCE, a trainer\n"
	.string "like you.\p"
	.string "I heard what happened at SILPH CO. in\n"
	.string "KANTO. That was you, wasn't it?\p"
	.string "I heard some rumors, so I came to\n"
	.string "investigate…\p"
	.string "I saw the way you battled earlier,\n"
	.string "{PLAYER}.\p"
	.string "I can tell that you're a trainer with\n"
	.string "considerable skill.\p"
	.string "If you don't mind, could you help me\n"
	.string "investigate?$"

LakeOfRage_Text_LanceRadioSignalText:
	.string "LANCE: Excellent!\p"
	.string "It seems that the LAKE's MAGIKARP are\n"
	.string "being forced to evolve.\p"
	.string "A mysterious radio broadcast coming\n"
	.string "from MAHOGANY is the cause.\p"
	.string "I'll be waiting for you, {PLAYER}.$"

LakeOfRage_Text_LanceRefusedText:
	.string "Oh… Well, if you change your mind, please\n"
	.string "help me.$"

LakeOfRage_Text_LanceAskHelpText:
	.string "LANCE: Hm? Are you going to help me?$"

LakeOfRage_Text_GyaradosCryText:
	.string "GYARADOS: Gyashaa!$"

LakeOfRage_Text_GotRedScaleText:
	.string "{PLAYER} obtained a RED SCALE.$"

LakeOfRage_Text_GrampsText:
	.string "The GYARADOS are angry!\p"
	.string "It's a bad omen!$"

LakeOfRage_Text_GrampsTextClearedRocketHideout:
	.string "Hahah! The MAGIKARP are biting!$"

LakeOfRage_Text_MeetWesleyText:
	.string "WESLEY: Well, how do you do?\p"
	.string "Seeing as how it's Wednesday today, I'm\n"
	.string "WESLEY of Wednesday.$"

LakeOfRage_Text_WesleyGivesGiftText:
	.string "Pleased to meet you. Please take a\n"
	.string "souvenir.$"

LakeOfRage_Text_WesleyGaveGiftText:
	.string "WESLEY: BLACK BELT beefs up the power\n"
	.string "of fighting moves.$"

LakeOfRage_Text_WesleyWednesdayText:
	.string "WESLEY: Since you found me, you must\n"
	.string "have met my brothers and sisters.\p"
	.string "Or did you just get lucky?$"

LakeOfRage_Text_WesleyNotWednesdayText:
	.string "WESLEY: Today's not Wednesday. That's\n"
	.string "too bad.$"

LakeOfRage_Text_FishingGurusHouseSignText:
	.string "FISHING GURU'S HOUSE$"

LakeOfRage_EventScript_MewObject::
	end


@ Project Ditto: Mew, glimpsed once, then gone.
LakeOfRage_EventScript_MewGlimpse::
	lockall
	goto_if_set FLAG_DITTO_MEW_SEEN_JOHTO, DittoMew_EventScript_NoGlimpse
	getplayerxy VAR_0x8004, VAR_0x8005
	subvar VAR_0x8005, 3
	setvar VAR_0x8006, LOCALID_DITTO_MEW_JOHTO
	call DittoMew_EventScript_Glimpse
	setflag FLAG_DITTO_MEW_SEEN_JOHTO
	goto DittoMew_EventScript_NoGlimpse
	end

@ Project Ditto: stale once the Mahogany base is cleared
LakeOfRage_SuperNerdScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, LakeOfRage_SuperNerdScript_Cleared
	msgbox LakeOfRage_SuperNerdText, MSGBOX_DEFAULT
	release
	end

LakeOfRage_SuperNerdScript_Cleared::
	msgbox LakeOfRage_SuperNerdText_Cleared, MSGBOX_DEFAULT
	release
	end

LakeOfRage_SuperNerdText:
	.string "I heard this lake was made by rampaging\n"
	.string "GYARADOS.\p"
	.string "I wonder if there is any connection to\n"
	.string "their mass outbreak now?$"

@ Project Ditto: NEW LINE for Sasha's review
LakeOfRage_SuperNerdText_Cleared:
	.string "I heard this lake was made by rampaging\n"
	.string "GYARADOS.\p"
	.string "Now that the outbreak is over, I can\n"
	.string "study it in peace.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for LakeOfRage, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): LakeOfRageNoop1Scene
@ Crystal scene script not ported (story state): LakeOfRageNoop2Scene
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, LakeOfRageFlypointCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, LakeOfRageWesleyCallback

LakeOfRage_CooltrainerFScript::
	msgbox LakeOfRage_CooltrainerFText, MSGBOX_NPC
	end

LakeOfRage_TrainerFisherAndre::
	trainerbattle_single TRAINER_JOHTO_FISHER_ANDRE, LakeOfRage_FisherAndreSeenText, LakeOfRage_FisherAndreBeatenText
	msgbox LakeOfRage_FisherAndreAfterBattleText, MSGBOX_AUTOCLOSE
	end

LakeOfRage_TrainerFisherRaymond::
	trainerbattle_single TRAINER_JOHTO_FISHER_RAYMOND, LakeOfRage_FisherRaymondSeenText, LakeOfRage_FisherRaymondBeatenText
	msgbox LakeOfRage_FisherRaymondAfterBattleText, MSGBOX_AUTOCLOSE
	end

LakeOfRage_TrainerCooltrainermAaron::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_AARON, LakeOfRage_CooltrainermAaronSeenText, LakeOfRage_CooltrainermAaronBeatenText
	msgbox LakeOfRage_CooltrainermAaronAfterBattleText, MSGBOX_AUTOCLOSE
	end

LakeOfRage_TrainerCooltrainerfLois::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_LOIS, LakeOfRage_CooltrainerfLoisSeenText, LakeOfRage_CooltrainerfLoisBeatenText
	msgbox LakeOfRage_CooltrainerfLoisAfterBattleText, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Elixer::
	finditem ITEM_ELIXIR
	end

LakeOfRage_TMDetect::
	finditem ITEM_TM61
	end

LakeOfRage_Sign::
	msgbox LakeOfRage_SignText, MSGBOX_SIGN
	end

LakeOfRage_CooltrainerFText:
	.string "Did my eyes deceive me? I saw a red\n"
	.string "GYARADOS in the LAKE…\p"
	.string "But I thought GYARADOS were usually\n"
	.string "blue?$"

LakeOfRage_FisherAndreSeenText:
	.string "Let me battle with the POKéMON I just\n"
	.string "caught!$"

LakeOfRage_FisherAndreBeatenText:
	.string "I might be an expert angler, but I stink\n"
	.string "as a POKéMON trainer…$"

LakeOfRage_FisherAndreAfterBattleText:
	.string "I won't lose as an angler! I catch\n"
	.string "POKéMON all day.$"

LakeOfRage_FisherRaymondSeenText:
	.string "No matter what I do, all I catch are the\n"
	.string "same POKéMON…$"

LakeOfRage_FisherRaymondBeatenText:
	.string "My line's all tangled up…$"

LakeOfRage_FisherRaymondAfterBattleText:
	.string "Why can't I catch any good POKéMON?$"

LakeOfRage_CooltrainermAaronSeenText:
	.string "If a trainer spots another trainer, he\n"
	.string "has to make a challenge.\p"
	.string "That is our destiny.$"

LakeOfRage_CooltrainermAaronBeatenText:
	.string "Whew… Good battle.$"

LakeOfRage_CooltrainermAaronAfterBattleText:
	.string "POKéMON and their trainer become\n"
	.string "powerful through constant battling.$"

LakeOfRage_CooltrainerfLoisSeenText:
	.string "What happened to the red GYARADOS?\p"
	.string "It's gone?\p"
	.string "Oh, darn. I came here for nothing?\p"
	.string "I know--let's battle!$"

LakeOfRage_CooltrainerfLoisBeatenText:
	.string "Good going!$"

LakeOfRage_CooltrainerfLoisAfterBattleText:
	.string "Come to think of it, I've seen a pink\n"
	.string "BUTTERFREE.$"

LakeOfRage_SignText:
	.string "LAKE OF RAGE, also known as GYARADOS\n"
	.string "LAKE.$"
@ END ditto:import_crystal_events
