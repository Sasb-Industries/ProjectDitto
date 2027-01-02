
@ ---- Area 2 hand scripts (Project Ditto). Object numbers are Crystal's object order.
.set Route32_Obj_Cooltrainer, 8
.set Route32_Obj_Salesman, 10

Route32_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route32_OnTransition
	.byte 0

@ Crystal's Route32FriedaCallback: FRIEDA appears on Fridays only.
Route32_OnTransition::
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_FRIDAY, Route32_OnTransition_Friday
	setflag FLAG_JOHTO_HIDE_ROUTE_32_FRIEDA_OF_FRIDAY
	end

Route32_OnTransition_Friday::
	clearflag FLAG_JOHTO_HIDE_ROUTE_32_FRIEDA_OF_FRIDAY
	end

@ Crystal's Route32CooltrainerMStopsYouScene: until the Egg has been fetched in Violet (Crystal ends the scene when
@ Elm's aide gives it) he stops the player at (18,8), walks them back toward VIOLET CITY (Crystal's `follow`: he
@ takes the player's tiles and ends in front of them), talks, and goes back to his post.
@ The trigger's var is only set once he has nothing left to do: setting it while he still blocks let the
@ player walk straight past on the second try.
Route32_CooltrainerMStopsYouScene::
	goto_if_set FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG, Route32_CooltrainerMStopsYouScene_Done
	lockall
	applymovement Route32_Obj_Cooltrainer, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox Route32_Text_Route32CooltrainerMText_WhatsTheHurry, MSGBOX_DEFAULT
	closemessage
	applymovement Route32_Obj_Cooltrainer, Route32_Movement_CooltrainerFollows
	applymovement OBJ_EVENT_ID_PLAYER, Route32_Movement_PushedBack
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	@ Without the Egg only these two of his lines can be reached.
	goto_if_unset FLAG_BADGE_JOHTO_1_GET, Route32_CooltrainerMStopsYouScene_NoBadge
	msgbox Route32_Text_Route32CooltrainerMText_AideIsWaiting, MSGBOX_DEFAULT
	goto Route32_CooltrainerMStopsYouScene_Return

Route32_CooltrainerMStopsYouScene_NoBadge::
	msgbox Route32_Text_Route32CooltrainerMText_VioletGym, MSGBOX_DEFAULT
Route32_CooltrainerMStopsYouScene_Return::
	closemessage
	applymovement Route32_Obj_Cooltrainer, Route32_Movement_CooltrainerReturns
	waitmovement 0
	releaseall
	end

Route32_CooltrainerMStopsYouScene_Done::
	setvar VAR_TEMP_0, 1
	end

Route32_Movement_PushedBack:
	walk_up
	walk_up
	step_end

Route32_Movement_CooltrainerFollows:
	walk_left
	walk_up
	step_end

Route32_Movement_CooltrainerReturns:
	walk_down
	walk_right
	face_left
	step_end

Route32_CooltrainerMScript::
	lockall
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_MIRACLE_SEED, Route32_CooltrainerM_GotSeed
	goto_if_unset FLAG_BADGE_JOHTO_1_GET, Route32_CooltrainerM_NoBadge
	goto_if_set FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG, Route32_CooltrainerM_GiveSeed
	msgbox Route32_Text_Route32CooltrainerMText_AideIsWaiting, MSGBOX_DEFAULT
	releaseall
	end

Route32_CooltrainerM_GiveSeed::
	msgbox Route32_Text_Route32CooltrainerMText_HaveThisSeed, MSGBOX_DEFAULT
	checkitemspace ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Route32_NoRoom
	giveitem ITEM_MIRACLE_SEED
	setflag FLAG_JOHTO_A2_GOT_MIRACLE_SEED
Route32_CooltrainerM_GotSeed::
	msgbox Route32_Text_Route32CooltrainerMText_ExperiencesShouldBeUseful, MSGBOX_DEFAULT
	releaseall
	end

Route32_CooltrainerM_NoBadge::
	msgbox Route32_Text_Route32CooltrainerMText_VioletGym, MSGBOX_DEFAULT
	releaseall
	end

Route32_NoRoom::
	msgbox Route32_Text_NoRoom, MSGBOX_DEFAULT
	releaseall
	end

@ Crystal's offer scene (7,71): once, after the Egg, the SLOWPOKETAIL salesman asks the player to buy one.
Route32_WannaBuyASlowpokeTailScript::
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG, Route32_WannaBuyASlowpokeTailScript_Done
	goto_if_set FLAG_JOHTO_A2_SLOWPOKETAIL_OFFERED, Route32_WannaBuyASlowpokeTailScript_Done
	lockall
	applymovement Route32_Obj_Salesman, Common_Movement_FaceDown
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	goto Route32_OfferToSellSlowpokeTail

Route32_WannaBuyASlowpokeTailScript_Done::
	end

Route32_SlowpokeTailSalesmanScript::
	lockall
	faceplayer
Route32_OfferToSellSlowpokeTail::
	setflag FLAG_JOHTO_A2_SLOWPOKETAIL_OFFERED
	msgbox Route32_Text_Text_MillionDollarSlowpokeTail, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route32_SlowpokeTailRefused
	msgbox Route32_Text_Text_ThoughtKidsWereLoaded, MSGBOX_DEFAULT
	releaseall
	end

Route32_SlowpokeTailRefused::
	msgbox Route32_Text_Text_RefusedToBuySlowpokeTail, MSGBOX_DEFAULT
	releaseall
	end

Route32_RoarTMGuyScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_ROAR, Route32_RoarTMGuyScript_Got
	msgbox Route32_Text_Text_RoarIntro, MSGBOX_DEFAULT
	checkitemspace ITEM_TM05
	goto_if_eq VAR_RESULT, FALSE, Route32_RoarTMGuyScript_NoRoom
	giveitem ITEM_TM05
	setflag FLAG_JOHTO_A2_GOT_ROAR
Route32_RoarTMGuyScript_Got::
	msgbox Route32_Text_Text_RoarOutro, MSGBOX_DEFAULT
	release
	end

Route32_RoarTMGuyScript_NoRoom::
	msgbox Route32_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

Route32_FriedaScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_POISON_BARB, Route32_FriedaScript_Friday
	getweekday
	goto_if_ne VAR_RESULT, WEEKDAY_FRIDAY, Route32_FriedaScript_NotFriday
	goto_if_set FLAG_JOHTO_A2_MET_FRIEDA, Route32_FriedaScript_Met
	msgbox Route32_Text_MeetFriedaText, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A2_MET_FRIEDA
Route32_FriedaScript_Met::
	msgbox Route32_Text_FriedaGivesGiftText, MSGBOX_DEFAULT
	checkitemspace ITEM_POISON_BARB
	goto_if_eq VAR_RESULT, FALSE, Route32_RoarTMGuyScript_NoRoom
	giveitem ITEM_POISON_BARB
	setflag FLAG_JOHTO_A2_GOT_POISON_BARB
	msgbox Route32_Text_FriedaGaveGiftText, MSGBOX_DEFAULT
	release
	end

Route32_FriedaScript_Friday::
	msgbox Route32_Text_FriedaFridayText, MSGBOX_DEFAULT
	release
	end

Route32_FriedaScript_NotFriday::
	msgbox Route32_Text_FriedaNotFridayText, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
Route32_Text_NoRoom:
	.string "Your BAG is full.\n"
	.string "Make some room and come back.$"

Route32_Text_Route32CooltrainerMText_WhatsTheHurry:
	.string "Wait up! What's the hurry?$"

Route32_Text_Route32CooltrainerMText_AideIsWaiting:
	.string "{PLAYER}, right? Some guy wearing\n"
	.string "glasses was looking for you.\p"
	.string "See for yourself. He's waiting for you\n"
	.string "at the POKéMON CENTER.$"

@ Project Ditto: NEW LINE for Sasha's review
Route32_Text_Route32CooltrainerMText_VioletGym:
	.string "Have you been to the GYM in VIOLET\n"
	.string "CITY?\p"
	.string "FALKNER would love to test someone with\n"
	.string "all those BADGES of yours.$"

@ Project Ditto: NEW LINE for Sasha's review
Route32_Text_Route32CooltrainerMText_HaveThisSeed:
	.string "Those POKéMON of yours have come a\n"
	.string "long way, haven't they?\p"
	.string "FALKNER must have felt it at the GYM.\p"
	.string "As a souvenir of VIOLET CITY, take this.\p"
	.string "It increases the power of GRASS-type\n"
	.string "moves.$"

Route32_Text_Route32CooltrainerMText_ExperiencesShouldBeUseful:
	.string "Your experiences in VIOLET CITY should\n"
	.string "be useful for your journey.$"

Route32_Text_Text_MillionDollarSlowpokeTail:
	.string "How would you like to have this tasty,\n"
	.string "nutritious SLOWPOKETAIL?\p"
	.string "For you right now, just ¥1,000,000!\p"
	.string "You'll want this!$"

Route32_Text_Text_ThoughtKidsWereLoaded:
	.string "Tch! I thought kids these days were\n"
	.string "loaded…$"

Route32_Text_Text_RefusedToBuySlowpokeTail:
	.string "You don't want it? Then scram. Shoo!$"

Route32_Text_Text_RoarIntro:
	.string "WROOOOAR! PEOPLE RUN WHEN I ROAR! BUT\n"
	.string "YOU CAME LOOKING!\p"
	.string "THAT PLEASES ME! NOW TAKE THIS!$"

Route32_Text_Text_RoarOutro:
	.string "WROOOAR! IT'S ROAR!\p"
	.string "EVEN POKéMON RUN FROM A GOOD ROAR!$"

Route32_Text_MeetFriedaText:
	.string "FRIEDA: Yahoo! It's Friday!\p"
	.string "I'm FRIEDA of Friday!\p"
	.string "Nice to meet you!$"

Route32_Text_FriedaGivesGiftText:
	.string "Here's a POISON BARB for you!$"

Route32_Text_FriedaGaveGiftText:
	.string "FRIEDA: Give it to a POKéMON that has\n"
	.string "poison-type moves.\p"
	.string "Oh!\p"
	.string "It's wicked!\p"
	.string "You'll be shocked how good it makes\n"
	.string "poison moves!$"

Route32_Text_FriedaFridayText:
	.string "FRIEDA: Hiya! What day do you like?\p"
	.string "I love Friday. No doubt about it!\p"
	.string "Don't you think it's great too?$"

Route32_Text_FriedaNotFridayText:
	.string "FRIEDA: Isn't it Friday today?\p"
	.string "It's so boring when it's not!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route32, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route32Noop1Scene, SCENE_ROUTE32_COOLTRAINER_M_BLOCKS
@ Crystal scene script not ported (story state): Route32Noop2Scene, SCENE_ROUTE32_OFFER_SLOWPOKETAIL
@ Crystal scene script not ported (story state): Route32Noop3Scene, SCENE_ROUTE32_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route32FriedaCallback
@ Crystal trigger not placed: (18, 8) SCENE_ROUTE32_COOLTRAINER_M_BLOCKS -> Route32CooltrainerMStopsYouScene
@ Crystal trigger not placed: (7, 71) SCENE_ROUTE32_OFFER_SLOWPOKETAIL -> Route32WannaBuyASlowpokeTailScript

Route32_TrainerFisherJustin::
	trainerbattle_single TRAINER_JOHTO_FISHER_JUSTIN, Route32_FisherJustinSeenText, Route32_FisherJustinBeatenText
	msgbox Route32_FisherJustinAfterText, MSGBOX_AUTOCLOSE
	end

Route32_TrainerFisherRalph1::
	trainerbattle_single TRAINER_JOHTO_FISHER_RALPH1, Route32_FisherRalph1SeenText, Route32_FisherRalph1BeatenText
	msgbox Route32_FisherRalphAfterText, MSGBOX_AUTOCLOSE
	end

Route32_TrainerFisherHenry::
	trainerbattle_single TRAINER_JOHTO_FISHER_HENRY, Route32_FisherHenrySeenText, Route32_FisherHenryBeatenText
	msgbox Route32_FisherHenryAfterText, MSGBOX_AUTOCLOSE
	end

Route32_TrainerYoungsterAlbert::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_ALBERT, Route32_YoungsterAlbertSeenText, Route32_YoungsterAlbertBeatenText
	msgbox Route32_YoungsterAlbertAfterText, MSGBOX_AUTOCLOSE
	end

Route32_TrainerYoungsterGordon::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_GORDON, Route32_YoungsterGordonSeenText, Route32_YoungsterGordonBeatenText
	msgbox Route32_YoungsterGordonAfterText, MSGBOX_AUTOCLOSE
	end

Route32_TrainerCamperRoland::
	trainerbattle_single TRAINER_JOHTO_CAMPER_ROLAND, Route32_CamperRolandSeenText, Route32_CamperRolandBeatenText
	msgbox Route32_CamperRolandAfterText, MSGBOX_AUTOCLOSE
	end

Route32_TrainerPicnickerLiz1::
	trainerbattle_single TRAINER_JOHTO_PICNICKER_LIZ1, Route32_PicnickerLiz1SeenText, Route32_PicnickerLiz1BeatenText
	msgbox Route32_PicnickerLiz1AfterText, MSGBOX_AUTOCLOSE
	end

Route32_TrainerBirdKeeperPeter::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_PETER, Route32_BirdKeeperPeterSeenText, Route32_BirdKeeperPeterBeatenText
	msgbox Route32_BirdKeeperPeterAfterText, MSGBOX_AUTOCLOSE
	end

Route32_GreatBall::
	finditem ITEM_ULTRA_BALL, 5
	end

Route32_Repel::
	finditem ITEM_ULTRA_REPEL, 2
	end

Route32_Sign::
	msgbox Route32_SignText, MSGBOX_SIGN
	end

Route32_RuinsSign::
	msgbox Route32_RuinsSignText, MSGBOX_SIGN
	end

Route32_UnionCaveSign::
	msgbox Route32_UnionCaveSignText, MSGBOX_SIGN
	end

Route32_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

Route32_FisherJustinSeenText:
	.string "Whoa!\p"
	.string "You made me lose that fish!$"

Route32_FisherJustinBeatenText:
	.string "Sploosh!$"

Route32_FisherJustinAfterText:
	.string "Calm, collected… The essence of fishing\n"
	.string "and POKéMON is the same.$"

Route32_FisherRalph1SeenText:
	.string "I'm really good at both fishing and\n"
	.string "POKéMON.\p"
	.string "I'm not about to lose to any kid!$"

Route32_FisherRalph1BeatenText:
	.string "Tch! I tried to rush things…$"

Route32_FisherRalphAfterText:
	.string "Fishing is a lifelong passion.\p"
	.string "POKéMON are lifelong friends!$"

Route32_FisherHenrySeenText:
	.string "My POKéMON? Freshly caught!$"

Route32_FisherHenryBeatenText:
	.string "SPLASH?$"

Route32_FisherHenryAfterText:
	.string "Freshly caught POKéMON are no match\n"
	.string "for properly raised ones.$"

Route32_YoungsterAlbertSeenText:
	.string "I haven't seen you around before.\p"
	.string "So you think you are pretty tough?$"

Route32_YoungsterAlbertBeatenText:
	.string "You're strong!$"

Route32_YoungsterAlbertAfterText:
	.string "I'm going to try to be the best with my\n"
	.string "favorites.\p"
	.string "I'm not using the same tough POKéMON as\n"
	.string "everyone else.$"

Route32_YoungsterGordonSeenText:
	.string "I found some good POKéMON in the grass!\p"
	.string "I think they'll do it for me!$"

Route32_YoungsterGordonBeatenText:
	.string "Darn. I thought I could win.$"

Route32_YoungsterGordonAfterText:
	.string "The grass is full of clingy things.$"

Route32_CamperRolandSeenText:
	.string "That glance… It's intriguing.$"

Route32_CamperRolandBeatenText:
	.string "Hmmm. This is disappointing.$"

Route32_CamperRolandAfterText:
	.string "If you don't want to battle, just avoid\n"
	.string "eye contact.$"

Route32_PicnickerLiz1SeenText:
	.string "Uh-huh. Yeah, and you know…\p"
	.string "Pardon? Battle? I'm on the phone.\p"
	.string "Oh, all right. But make it fast.$"

Route32_PicnickerLiz1BeatenText:
	.string "Oh! I've got to relieve my anger!$"

Route32_PicnickerLiz1AfterText:
	.string "I was having a nice chat too.$"

Route32_BirdKeeperPeterSeenText:
	.string "That BADGE! It's from VIOLET CITY!\p"
	.string "You beat FALKNER?$"

Route32_BirdKeeperPeterBeatenText:
	.string "I know what my weaknesses are.$"

Route32_BirdKeeperPeterAfterText:
	.string "I should train again at the GYM in\n"
	.string "VIOLET CITY.$"

Route32_SignText:
	.string "ROUTE 32\n"
	.string "VIOLET CITY - AZALEA TOWN$"

Route32_RuinsSignText:
	.string "RUINS OF ALPH EAST ENTRANCE$"

Route32_UnionCaveSignText:
	.string "UNION CAVE AHEAD$"
@ END ditto:import_crystal_events
