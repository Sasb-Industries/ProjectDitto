ElmsLab_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for ElmsLab, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): ElmsLabMeetElmScene, SCENE_ELMSLAB_MEET_ELM
@ Crystal scene script not ported (story state): ElmsLabNoop1Scene, SCENE_ELMSLAB_CANT_LEAVE
@ Crystal scene script not ported (story state): ElmsLabNoop2Scene, SCENE_ELMSLAB_NOOP
@ Crystal scene script not ported (story state): ElmsLabNoop3Scene, SCENE_ELMSLAB_MEET_OFFICER
@ Crystal scene script not ported (story state): ElmsLabNoop4Scene, SCENE_ELMSLAB_UNUSED
@ Crystal scene script not ported (story state): ElmsLabNoop5Scene, SCENE_ELMSLAB_AIDE_GIVES_POTION
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, ElmsLabMoveElmCallback
@ Crystal trigger not placed: (4, 6) SCENE_ELMSLAB_CANT_LEAVE -> LabTryToLeaveScript
@ Crystal trigger not placed: (5, 6) SCENE_ELMSLAB_CANT_LEAVE -> LabTryToLeaveScript
@ Crystal trigger not placed: (4, 5) SCENE_ELMSLAB_MEET_OFFICER -> MeetCopScript
@ Crystal trigger not placed: (5, 5) SCENE_ELMSLAB_MEET_OFFICER -> MeetCopScript2
@ Crystal trigger not placed: (4, 8) SCENE_ELMSLAB_AIDE_GIVES_POTION -> AideScript_WalkPotion1
@ Crystal trigger not placed: (5, 8) SCENE_ELMSLAB_AIDE_GIVES_POTION -> AideScript_WalkPotion2
@ Crystal trigger not placed: (4, 8) SCENE_ELMSLAB_AIDE_GIVES_POKE_BALLS -> AideScript_WalkBalls1
@ Crystal trigger not placed: (5, 8) SCENE_ELMSLAB_AIDE_GIVES_POKE_BALLS -> AideScript_WalkBalls2

@ Project Ditto placeholder: needs hand script (Crystal special: special FindPartyMonThatSpeciesYourTrainerID; Crystal ProfElmScript)
ElmsLab_ProfElmScript::
	msgbox ElmsLab_ElmGiveTicketText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal ElmsAideScript)
ElmsLab_ElmsAideScript::
	msgbox ElmsLab_AideText_AlwaysBusy_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal CyndaquilPokeBallScript)
ElmsLab_CyndaquilPokeBallScript::
	msgbox ElmsLab_TakeCyndaquilText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal TotodilePokeBallScript)
ElmsLab_TotodilePokeBallScript::
	msgbox ElmsLab_TakeTotodileText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal ChikoritaPokeBallScript)
ElmsLab_ChikoritaPokeBallScript::
	msgbox ElmsLab_TakeChikoritaText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special NameRival; Crystal CopScript)
ElmsLab_CopScript::
	msgbox ElmsLab_OfficerText1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special StubbedTrainerRankings_Healings; Crystal ElmsLabHealingMachine)
ElmsLab_HealingMachine::
	msgbox ElmsLab_HealingMachineText1_Placeholder, MSGBOX_SIGN
	end

ElmsLab_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

ElmsLab_TravelTip1::
	msgbox ElmsLab_TravelTip1Text, MSGBOX_SIGN
	end

ElmsLab_TravelTip2::
	msgbox ElmsLab_TravelTip2Text, MSGBOX_SIGN
	end

ElmsLab_TravelTip3::
	msgbox ElmsLab_TravelTip3Text, MSGBOX_SIGN
	end

ElmsLab_TravelTip4::
	msgbox ElmsLab_TravelTip4Text, MSGBOX_SIGN
	end

ElmsLab_Trashcan::
	msgbox ElmsLab_TrashcanText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal ElmsLabWindow)
ElmsLab_Window::
	msgbox ElmsLab_WindowText1_Placeholder, MSGBOX_SIGN
	end

ElmsLab_PC::
	msgbox ElmsLab_PCText, MSGBOX_SIGN
	end

ElmsLab_ElmGiveTicketText1_Placeholder:
	.string "ELM: {PLAYER}! There you are!$"

ElmsLab_AideText_AlwaysBusy_Placeholder:
	.string "There are only two of us, so we're\n"
	.string "always busy.$"

ElmsLab_TakeCyndaquilText_Placeholder:
	.string "ELM: You'll take CYNDAQUIL, the fire\n"
	.string "POKéMON?$"

ElmsLab_TakeTotodileText_Placeholder:
	.string "ELM: Do you want TOTODILE, the water\n"
	.string "POKéMON?$"

ElmsLab_TakeChikoritaText_Placeholder:
	.string "ELM: So, you like CHIKORITA, the grass\n"
	.string "POKéMON?$"

ElmsLab_OfficerText1_Placeholder:
	.string "I heard a POKéMON was stolen here…$"

ElmsLab_HealingMachineText1_Placeholder:
	.string "I wonder what this does?$"

ElmsLab_TravelTip1Text:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 1:\p"
	.string "Press START to open the MENU.$"

ElmsLab_TravelTip2Text:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 2:\p"
	.string "Record your trip with SAVE!$"

ElmsLab_TravelTip3Text:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 3:\p"
	.string "Open your PACK and press SELECT to\n"
	.string "move items.$"

ElmsLab_TravelTip4Text:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 4:\p"
	.string "Check your POKéMON moves. Press the\p"
	.string "A Button to switch moves.$"

ElmsLab_TrashcanText:
	.string "The wrapper from the snack PROF.ELM\n"
	.string "ate is in there…$"

ElmsLab_WindowText1_Placeholder:
	.string "The window's open.$"

ElmsLab_PCText:
	.string "OBSERVATIONS ON POKéMON EVOLUTION\p"
	.string "…It says on the screen…$"
@ END ditto:import_crystal_events
