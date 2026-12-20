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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherJustin)
Route32_TrainerFisherJustin::
	msgbox Route32_FisherJustinSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherRalph1)
Route32_TrainerFisherRalph1::
	msgbox Route32_FisherRalph1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherHenry)
Route32_TrainerFisherHenry::
	msgbox Route32_FisherHenrySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerYoungsterAlbert)
Route32_TrainerYoungsterAlbert::
	msgbox Route32_YoungsterAlbertSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerYoungsterGordon)
Route32_TrainerYoungsterGordon::
	msgbox Route32_YoungsterGordonSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCamperRoland)
Route32_TrainerCamperRoland::
	msgbox Route32_CamperRolandSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPicnickerLiz1)
Route32_TrainerPicnickerLiz1::
	msgbox Route32_PicnickerLiz1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route32CooltrainerMScript)
Route32_CooltrainerMScript::
	msgbox Route32_CooltrainerMText_AideIsWaiting_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBirdKeeperPeter)
Route32_TrainerBirdKeeperPeter::
	msgbox Route32_BirdKeeperPeterSeenText_Placeholder, MSGBOX_NPC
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

Route32_FisherJustinSeenText_Placeholder:
	.string "Whoa!$"

Route32_FisherRalph1SeenText_Placeholder:
	.string "I'm really good at both fishing and\n"
	.string "POKéMON.$"

Route32_FisherHenrySeenText_Placeholder:
	.string "My POKéMON? Freshly caught!$"

Route32_YoungsterAlbertSeenText_Placeholder:
	.string "I haven't seen you around before.$"

Route32_YoungsterGordonSeenText_Placeholder:
	.string "I found some good POKéMON in the grass!$"

Route32_CamperRolandSeenText_Placeholder:
	.string "That glance… It's intriguing.$"

Route32_PicnickerLiz1SeenText_Placeholder:
	.string "Uh-huh. Yeah, and you know…$"

Route32_CooltrainerMText_AideIsWaiting_Placeholder:
	.string "{PLAYER}, right? Some guy wearing\n"
	.string "glasses was looking for you.$"

Route32_BirdKeeperPeterSeenText_Placeholder:
	.string "That BADGE! It's from VIOLET CITY!$"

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
