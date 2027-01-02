@ Project Ditto: Dragon's Den, hand-scripted from Crystal (johto_scripting.md, area 8). Clair catches
@ the player at the shrine door with the DragonBreath TM. Once the player has the RISINGBADGE,
@ SILVER is here every day until the EGG of the starter his team used has been taken from him, and
@ on Tuesdays, Thursdays and Saturdays afterwards, when he battles once a day.
DragonsDenB1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DragonsDenB1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DragonsDenB1F_OnFrame
	.byte 0

DragonsDenB1F_OnTransition:
	setflag FLAG_JOHTO_HIDE_RIVAL_DRAGONS_DEN
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, DragonsDenB1F_OnTransition_Done
	goto_if_unset FLAG_JOHTO_STORY_GOT_RIVAL_EGG, DragonsDenB1F_ShowRival
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_TUESDAY, DragonsDenB1F_ShowRival
	goto_if_eq VAR_RESULT, WEEKDAY_THURSDAY, DragonsDenB1F_ShowRival
	goto_if_eq VAR_RESULT, WEEKDAY_SATURDAY, DragonsDenB1F_ShowRival
DragonsDenB1F_OnTransition_Done::
	end

DragonsDenB1F_ShowRival::
	clearflag FLAG_JOHTO_HIDE_RIVAL_DRAGONS_DEN
	end

DragonsDenB1F_OnFrame:
	map_script_2 VAR_JOHTO_A8_DEN_SCENE, 1, DragonsDenB1F_ClairScene
	.2byte 0

@ Coming out of the shrine the player is at its door (19,30) or (19,29).
DragonsDenB1F_ClairScene::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8005, 29, DragonsDenB1F_StepDown
	setvar VAR_JOHTO_A8_DEN_SCENE, 2
	addobject LOCALID_JOHTO_DEN_CLAIR
	msgbox DragonsDenB1F_Text_Wait, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	playbgm MUS_GSC_CLAIR, FALSE
	applymovement LOCALID_JOHTO_DEN_CLAIR, DragonsDenB1F_Movement_ClairComes
	waitmovement 0
	msgbox DragonsDenB1F_Text_Apology, MSGBOX_DEFAULT
	goto_if_set FLAG_JOHTO_A8_GOT_TM55, DragonsDenB1F_ClairLeaves
	checkitemspace ITEM_TM55
	goto_if_eq VAR_RESULT, FALSE, DragonsDenB1F_ClairNoRoom
	giveitem ITEM_TM55
	setflag FLAG_JOHTO_A8_GOT_TM55
	msgbox DragonsDenB1F_Text_DescribeTM, MSGBOX_DEFAULT
	msgbox DragonsDenB1F_Text_League, MSGBOX_DEFAULT
DragonsDenB1F_ClairLeaves::
	closemessage
	applymovement LOCALID_JOHTO_DEN_CLAIR, DragonsDenB1F_Movement_ClairGoes
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_JOHTO_DEN_CLAIR
	releaseall
	end

DragonsDenB1F_ClairNoRoom::
	msgbox DragonsDenB1F_Text_NoRoom, MSGBOX_DEFAULT
	goto DragonsDenB1F_ClairLeaves

DragonsDenB1F_StepDown::
	applymovement LOCALID_PLAYER, DragonsDenB1F_Movement_Down
	waitmovement 0
	return

DragonsDenB1F_ObjectEvent::
	end

DragonsDenB1F_DragonFangScript::
	finditem ITEM_DRAGON_FANG
	end

DragonsDenB1F_RivalScript::
	lock
	faceplayer
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	goto_if_set FLAG_JOHTO_STORY_GOT_RIVAL_EGG, DragonsDenB1F_RivalTalk
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, DragonsDenB1F_EggCyndaquil
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CYNDAQUIL, DragonsDenB1F_EggTotodile
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, DragonsDenB1F_EggChikorita
DragonsDenB1F_RivalTalk::
	goto_if_set FLAG_DITTO_BEAT_SILVER_TODAY, DragonsDenB1F_RivalAgain
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_TUESDAY, DragonsDenB1F_RivalChallenge
	goto_if_eq VAR_RESULT, WEEKDAY_THURSDAY, DragonsDenB1F_RivalChallenge
	goto_if_eq VAR_RESULT, WEEKDAY_SATURDAY, DragonsDenB1F_RivalChallenge
DragonsDenB1F_RivalAgain::
	msgbox DragonsDenB1F_Text_Training2, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

@ Once a day. VAR_JOHTO_STARTER is the player's; SILVER's starter is the one strong against it.
DragonsDenB1F_RivalChallenge::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_RematchOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DragonsDenB1F_RivalRefused
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_RematchStart, MSGBOX_DEFAULT
	goto_if_set FLAG_DITTO_RETURNED_TO_HOENN, DragonsDenB1F_RematchLate
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, DragonsDenB1F_BattleCyndaquil
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CYNDAQUIL, DragonsDenB1F_BattleTotodile
	trainerbattle_no_intro TRAINER_DITTO_SILVER_DEN_CHIKORITA, DragonsDenB1F_Text_RematchLost
	goto DragonsDenB1F_AfterRematch

DragonsDenB1F_BattleCyndaquil::
	trainerbattle_no_intro TRAINER_DITTO_SILVER_DEN_CYNDAQUIL, DragonsDenB1F_Text_RematchLost
	goto DragonsDenB1F_AfterRematch

DragonsDenB1F_BattleTotodile::
	trainerbattle_no_intro TRAINER_DITTO_SILVER_DEN_TOTODILE, DragonsDenB1F_Text_RematchLost
	goto DragonsDenB1F_AfterRematch

DragonsDenB1F_RematchLate::
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, DragonsDenB1F_BattleLateCyndaquil
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CYNDAQUIL, DragonsDenB1F_BattleLateTotodile
	trainerbattle_no_intro TRAINER_DITTO_SILVER_DEN_LATE_CHIKORITA, DragonsDenB1F_Text_RematchLost
	goto DragonsDenB1F_AfterRematch

DragonsDenB1F_BattleLateCyndaquil::
	trainerbattle_no_intro TRAINER_DITTO_SILVER_DEN_LATE_CYNDAQUIL, DragonsDenB1F_Text_RematchLost
	goto DragonsDenB1F_AfterRematch

DragonsDenB1F_BattleLateTotodile::
	trainerbattle_no_intro TRAINER_DITTO_SILVER_DEN_LATE_TOTODILE, DragonsDenB1F_Text_RematchLost
	goto DragonsDenB1F_AfterRematch

DragonsDenB1F_AfterRematch::
	setflag FLAG_DITTO_BEAT_SILVER_TODAY
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_RematchAfter, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

DragonsDenB1F_RivalRefused::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_RematchRefused, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

@ VAR_TEMP_2: the starter SILVER's team used (strong against the player's), in its base form.
DragonsDenB1F_EggCyndaquil::
	setvar VAR_TEMP_2, SPECIES_CYNDAQUIL
	goto DragonsDenB1F_OfferEgg

DragonsDenB1F_EggTotodile::
	setvar VAR_TEMP_2, SPECIES_TOTODILE
	goto DragonsDenB1F_OfferEgg

DragonsDenB1F_EggChikorita::
	setvar VAR_TEMP_2, SPECIES_CHIKORITA
	goto DragonsDenB1F_OfferEgg

DragonsDenB1F_OfferEgg::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_EggOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DragonsDenB1F_EggLater
	giveegg VAR_TEMP_2
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, DragonsDenB1F_EggNoRoom
	copyvar VAR_TEMP_3, VAR_RESULT
	setflag FLAG_JOHTO_STORY_GOT_RIVAL_EGG
	playfanfare MUS_OBTAIN_ITEM
@ Project Ditto: NEW LINE for Sasha's review
	message DragonsDenB1F_Text_ReceivedEgg
	waitmessage
	waitfanfare
	call DittoIncubator_EventScript_TellIfSent
	call_if_eq VAR_TEMP_3, MON_GIVEN_TO_PC, DragonsDenB1F_EggToPC
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_EggGiven
	fadedefaultbgm
	release
	end

DragonsDenB1F_EggToPC::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_EggSentToPC
	return

DragonsDenB1F_EggLater::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_EggLater
	fadedefaultbgm
	release
	end

DragonsDenB1F_EggNoRoom::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DragonsDenB1F_Text_EggNoRoom
	fadedefaultbgm
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
DragonsDenB1F_Text_EggOffer:
	.string "SILVER: Wait. That POKéMON you let me\n"
	.string "walk off with…\p"
	.string "It had an EGG. I've no time for it.\n"
	.string "You want it?$"

DragonsDenB1F_Text_ReceivedEgg:
	.string "{PLAYER} received an EGG from\n"
	.string "SILVER!$"

DragonsDenB1F_Text_EggSentToPC:
	.string "Your party is full.\n"
	.string "The EGG was sent to the PC.$"

DragonsDenB1F_Text_EggGiven:
	.string "SILVER: Don't get the wrong idea.\n"
	.string "It's not a present.$"

DragonsDenB1F_Text_EggLater:
	.string "SILVER: Hmph. Suit yourself.\n"
	.string "I'm not going anywhere yet.$"

DragonsDenB1F_Text_EggNoRoom:
	.string "SILVER: You can't even carry an EGG?\n"
	.string "Make room first.$"

DragonsDenB1F_Movement_Down:
	walk_down
	step_end

DragonsDenB1F_Movement_ClairComes:
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_right
	step_end

DragonsDenB1F_Movement_ClairGoes:
	walk_slow_left
	walk_slow_left
	walk_slow_left
	walk_slow_left
	step_end

DragonsDenB1F_Text_Wait:
	.string "Wait!$"

DragonsDenB1F_Text_Apology:
	.string "CLAIR: I'm sorry about this.\p"
	.string "Here, take this as my apology.$"

DragonsDenB1F_Text_DescribeTM:
	.string "That contains DRAGONBREATH.\p"
	.string "No, it doesn't have anything to do with\n"
	.string "my breath.\p"
	.string "If you don't want it, you don't have to\n"
	.string "take it.$"

DragonsDenB1F_Text_NoRoom:
	.string "Oh? You don't have any room for this.\p"
	.string "I'm going back to the GYM, so make room,\n"
	.string "then come see me there.$"

@ Project Ditto: story thread
DragonsDenB1F_Text_League:
	.string "CLAIR: What's the matter? Aren't you\n"
	.string "going on to the POKéMON LEAGUE?\p"
	.string "You came from KANTO, so you know the\n"
	.string "road: over TOHJO FALLS, and on east.\p"
	.string "The route there is very tough.\p"
	.string "The LEAGUE wants all eight of KANTO's\n"
	.string "BADGES, too.\p"
	.string "I hear VIRIDIAN's LEADER is back at\n"
	.string "last.\p"
	.string "Don't you dare lose at the POKéMON\n"
	.string "LEAGUE!\p"
	.string "If you do, I'll feel even worse about\n"
	.string "having lost to you!\p"
	.string "Give it everything you've got.$"

DragonsDenB1F_Text_RematchOffer:
	.string "SILVER: … {PLAYER}.\p"
	.string "I've been pushing my POKéMON hard.\n"
	.string "I want to see if it's paid off.\p"
	.string "You'll battle me, won't you?$"

DragonsDenB1F_Text_RematchStart:
	.string "SILVER: Don't you dare hold back!$"

DragonsDenB1F_Text_RematchLost:
	.string "…Still not enough…$"

DragonsDenB1F_Text_RematchAfter:
	.string "SILVER: … I know what we lack now.\p"
	.string "Next time will be different.$"

DragonsDenB1F_Text_RematchRefused:
	.string "SILVER: Hmph. Then don't waste my\n"
	.string "time.$"

DragonsDenB1F_Text_Training2:
	.string "…\p"
	.string "Whew…\p"
	.string "Learn to stay out of my way…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DragonsDenB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): DragonsDenB1FNoop1Scene, SCENE_DRAGONSDENB1F_NOOP
@ Crystal scene script not ported (story state): DragonsDenB1FNoop2Scene, SCENE_DRAGONSDENB1F_CLAIR_GIVES_TM
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, DragonsDenB1FCheckRivalCallback
@ Crystal trigger not placed: (19, 30) SCENE_DRAGONSDENB1F_CLAIR_GIVES_TM -> DragonsDenB1F_ClairScene

DragonsDenB1F_TrainerCooltrainermDarin::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_DARIN, DragonsDenB1F_CooltrainermDarinSeenText, DragonsDenB1F_CooltrainermDarinBeatenText
	msgbox DragonsDenB1F_CooltrainermDarinAfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_TrainerCooltrainerfCara::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_CARA, DragonsDenB1F_CooltrainerfCaraSeenText, DragonsDenB1F_CooltrainerfCaraBeatenText
	msgbox DragonsDenB1F_CooltrainerfCaraAfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_TrainerTwinsLeaandpia1::
	trainerbattle_single TRAINER_JOHTO_TWINS_LEAANDPIA1, DragonsDenB1F_TwinsLeaandpia1SeenText, DragonsDenB1F_TwinsLeaandpia1BeatenText
	msgbox DragonsDenB1F_TwinsLeaandpia1AfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_TrainerTwinsLeaandpia2::
	trainerbattle_single TRAINER_JOHTO_TWINS_LEAANDPIA1, DragonsDenB1F_TwinsLeaandpia2SeenText, DragonsDenB1F_TwinsLeaandpia2BeatenText
	msgbox DragonsDenB1F_TwinsLeaandpia2AfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_Calcium::
	finditem ITEM_CALCIUM
	end

DragonsDenB1F_MaxElixer::
	finditem ITEM_MAX_ELIXIR
	end

DragonsDenB1F_DragonShrineSignpost::
	msgbox DragonsDenB1F_DragonShrineSignpostText, MSGBOX_SIGN
	end

DragonsDenB1F_CooltrainermDarinSeenText:
	.string "You! How dare you enter uninvited!$"

DragonsDenB1F_CooltrainermDarinBeatenText:
	.string "S-strong!$"

DragonsDenB1F_CooltrainermDarinAfterBattleText:
	.string "The SHRINE ahead is home to the MASTER\n"
	.string "of our dragon-user clan.\p"
	.string "You're not allowed to just go in!$"

DragonsDenB1F_CooltrainerfCaraSeenText:
	.string "You shouldn't be in here!$"

DragonsDenB1F_CooltrainerfCaraBeatenText:
	.string "Oh yikes, I lost!$"

DragonsDenB1F_CooltrainerfCaraAfterBattleText:
	.string "Soon I'm going to get permission from\n"
	.string "our MASTER to use dragons.\p"
	.string "When I do, I'm going to become an\n"
	.string "admirable dragon trainer and gain our\l"
	.string "MASTER's approval.$"

DragonsDenB1F_TwinsLeaandpia1SeenText:
	.string "It's a stranger we don't know.$"

DragonsDenB1F_TwinsLeaandpia1BeatenText:
	.string "Ouchies.$"

DragonsDenB1F_TwinsLeaandpia1AfterBattleText:
	.string "It was like having to battle LANCE.$"

DragonsDenB1F_TwinsLeaandpia2SeenText:
	.string "Who are you?$"

DragonsDenB1F_TwinsLeaandpia2BeatenText:
	.string "Meanie.$"

DragonsDenB1F_TwinsLeaandpia2AfterBattleText:
	.string "We'll tell on you.\p"
	.string "MASTER will be angry with you.$"

DragonsDenB1F_DragonShrineSignpostText:
	.string "DRAGON SHRINE\p"
	.string "A shrine honoring the dragon POKéMON\n"
	.string "said to have lived in DRAGON'S DEN.$"
@ END ditto:import_crystal_events
