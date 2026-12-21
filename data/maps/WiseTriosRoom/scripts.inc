@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for WiseTriosRoom, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): WiseTriosRoomNoop1Scene, SCENE_WISETRIOSROOM_SAGE_BLOCKS
@ Crystal scene script not ported (story state): WiseTriosRoomNoop2Scene, SCENE_WISETRIOSROOM_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, WiseTriosRoomWiseTrioCallback
@ Crystal trigger not placed: (7, 4) SCENE_WISETRIOSROOM_SAGE_BLOCKS -> WiseTriosRoom_CannotEnterTinTowerScript

WiseTriosRoom_MapScripts::
	.byte 0

WiseTriosRoom_Sage1Script::
	msgbox WiseTriosRoom_Sage1Text, MSGBOX_NPC
	end

WiseTriosRoom_Sage2Script::
	msgbox WiseTriosRoom_Sage2Text, MSGBOX_NPC
	end

WiseTriosRoom_Sage3Script::
	msgbox WiseTriosRoom_Sage3Text, MSGBOX_NPC
	end

WiseTriosRoom_TrainerSageGaku::
	trainerbattle_single TRAINER_JOHTO_SAGE_GAKU, WiseTriosRoom_SageGakuSeenText, WiseTriosRoom_SageGakuBeatenText
	msgbox WiseTriosRoom_SageGakuAfterBattleText, MSGBOX_AUTOCLOSE
	end

WiseTriosRoom_TrainerSageMasa::
	trainerbattle_single TRAINER_JOHTO_SAGE_MASA, WiseTriosRoom_SageMasaSeenText, WiseTriosRoom_SageMasaBeatenText
	msgbox WiseTriosRoom_SageMasaAfterBattleText, MSGBOX_AUTOCLOSE
	end

WiseTriosRoom_TrainerSageKoji::
	trainerbattle_single TRAINER_JOHTO_SAGE_KOJI, WiseTriosRoom_SageKojiSeenText, WiseTriosRoom_SageKojiBeatenText
	msgbox WiseTriosRoom_SageKojiAfterBattleQuestionText, MSGBOX_AUTOCLOSE
	end

WiseTriosRoom_Sage1Text:
	.string "Astounding…\p"
	.string "SUICUNE, ENTEI and RAIKOU have arisen\n"
	.string "from their sleep…\p"
	.string "Is the legend coming true?$"

WiseTriosRoom_Sage2Text:
	.string "We train at the BURNED TOWER, but we've\n"
	.string "never heard of a hole opening up there\l"
	.string "before. It must have been deliberately\l"
	.string "made by someone.$"

WiseTriosRoom_Sage3Text:
	.string "We, the WISE TRIO, are the protectors\n"
	.string "of the legendary POKéMON.$"

WiseTriosRoom_SageGakuSeenText:
	.string "Legend has it that upon the emergence\n"
	.string "of a trainer who has the ability to\l"
	.string "touch the souls of POKéMON, a POKéMON\l"
	.string "will come forth to put that trainer to\l"
	.string "test at the TIN TOWER.\p"
	.string "The legend has come true!\p"
	.string "The legendary POKéMON SUICUNE has\n"
	.string "arrived!\p"
	.string "We, the WISE TRIO, shall test your\n"
	.string "worthiness to go inside!$"

WiseTriosRoom_SageGakuBeatenText:
	.string "Stronger than we thought? Perhaps…$"

WiseTriosRoom_SageGakuAfterBattleText:
	.string "Ah, so it is you who claim to have seen\n"
	.string "SUICUNE, ENTEI and RAIKOU while they\l"
	.string "slept?\p"
	.string "Unbelievable!\p"
	.string "Legend has it that they can't be seen\n"
	.string "while they sleep…$"

WiseTriosRoom_SageMasaSeenText:
	.string "Can you be trusted with the truth?\p"
	.string "I must ascertain your worthiness.$"

WiseTriosRoom_SageMasaBeatenText:
	.string "…I will tell you the truth…$"

WiseTriosRoom_SageMasaAfterBattleText:
	.string "In the past, there were two nine-tier\n"
	.string "towers here.\p"
	.string "The BRASS TOWER, which was said to\n"
	.string "awaken POKéMON, and the TIN TOWER,\l"
	.string "where POKéMON were said to rest.\p"
	.string "The view from the tops of the TOWERS\n"
	.string "must have been magnificent.\p"
	.string "At the time, an immense, silver- colored\n"
	.string "POKéMON was said to make its roost atop\l"
	.string "the BRASS TOWER.\p"
	.string "However…\p"
	.string "About 150 years ago, a lightning bolt\n"
	.string "struck one of the TOWERS.\p"
	.string "It was engulfed in flames that raged\n"
	.string "for three days.\p"
	.string "A sudden downpour finally put out the\n"
	.string "blaze.\p"
	.string "And that is how the BURNED TOWER came\n"
	.string "to be.$"

WiseTriosRoom_SageKojiSeenText:
	.string "Let me see your power!$"

WiseTriosRoom_SageKojiBeatenText:
	.string "Too strong! Why?$"

WiseTriosRoom_SageKojiAfterBattleQuestionText:
	.string "You… Are you the trainer who is awaited\n"
	.string "by the legendary POKéMON?$"
@ END ditto:import_crystal_events
