@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route32, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route32Noop1Scene, SCENE_ROUTE32_COOLTRAINER_M_BLOCKS
@ Crystal scene script not ported (story state): Route32Noop2Scene, SCENE_ROUTE32_OFFER_SLOWPOKETAIL
@ Crystal scene script not ported (story state): Route32Noop3Scene, SCENE_ROUTE32_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route32FriedaCallback
@ Crystal trigger not placed: (18, 8) SCENE_ROUTE32_COOLTRAINER_M_BLOCKS -> Route32CooltrainerMStopsYouScene
@ Crystal trigger not placed: (7, 71) SCENE_ROUTE32_OFFER_SLOWPOKETAIL -> Route32WannaBuyASlowpokeTailScript

Route32_MapScripts::
	.byte 0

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

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route32CooltrainerMScript)
Route32_CooltrainerMScript::
	msgbox Route32_CooltrainerMText_AideIsWaiting_Placeholder, MSGBOX_NPC
	end

Route32_TrainerBirdKeeperPeter::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_PETER, Route32_BirdKeeperPeterSeenText, Route32_BirdKeeperPeterBeatenText
	msgbox Route32_BirdKeeperPeterAfterText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (sets story state: setscene; Crystal SlowpokeTailSalesmanScript)
Route32_SlowpokeTailSalesmanScript::
	msgbox Route32_Text_MillionDollarSlowpokeTail_Placeholder, MSGBOX_NPC
	end

Route32_GreatBall::
	finditem ITEM_GREAT_BALL
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route32RoarTMGuyScript)
Route32_RoarTMGuyScript::
	msgbox Route32_Text_RoarIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal FriedaScript)
Route32_FriedaScript::
	msgbox Route32_MeetFriedaText_Placeholder, MSGBOX_NPC
	end

Route32_Repel::
	finditem ITEM_REPEL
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
	.string "and POKé MON is the same.$"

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

Route32_CooltrainerMText_AideIsWaiting_Placeholder:
	.string "{PLAYER}, right? Some guy wearing\n"
	.string "glasses was looking for you.$"

Route32_BirdKeeperPeterSeenText:
	.string "That BADGE! It's from VIOLET CITY!\p"
	.string "You beat FALKNER?$"

Route32_BirdKeeperPeterBeatenText:
	.string "I know what my weaknesses are.$"

Route32_BirdKeeperPeterAfterText:
	.string "I should train again at the GYM in\n"
	.string "VIOLET CITY.$"

Route32_Text_MillionDollarSlowpokeTail_Placeholder:
	.string "How would you like to have this tasty,\n"
	.string "nutritious SLOWPOKETAIL?$"

Route32_Text_RoarIntro_Placeholder:
	.string "WROOOOAR! PEOPLE RUN WHEN I ROAR! BUT\n"
	.string "YOU CAME LOOKING!$"

Route32_MeetFriedaText_Placeholder:
	.string "FRIEDA: Yahoo! It's Friday!$"

Route32_SignText:
	.string "ROUTE 32 VIOLET CITY - AZALEA TOWN$"

Route32_RuinsSignText:
	.string "RUINS OF ALPH EAST ENTRANCE$"

Route32_UnionCaveSignText:
	.string "UNION CAVE AHEAD$"
@ END ditto:import_crystal_events
