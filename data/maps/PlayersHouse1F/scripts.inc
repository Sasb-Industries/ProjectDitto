@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PlayersHouse1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): PlayersHouse1FNoop1Scene, SCENE_PLAYERSHOUSE1F_MEET_MOM
@ Crystal scene script not ported (story state): PlayersHouse1FNoop2Scene, SCENE_PLAYERSHOUSE1F_NOOP
@ Crystal trigger not placed: (8, 4) SCENE_PLAYERSHOUSE1F_MEET_MOM -> MeetMomLeftScript
@ Crystal trigger not placed: (9, 4) SCENE_PLAYERSHOUSE1F_MEET_MOM -> MeetMomRightScript

PlayersHouse1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special BankOfMom; Crystal MomScript)
PlayersHouse1F_MomScript::
	msgbox PlayersHouse1F_HurryUpElmIsWaitingText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: checktime; Crystal NeighborScript)
PlayersHouse1F_NeighborScript::
	msgbox PlayersHouse1F_NeighborMornIntroText_Placeholder, MSGBOX_NPC
	end

PlayersHouse1F_StoveScript::
	msgbox PlayersHouse1F_StoveText, MSGBOX_SIGN
	end

PlayersHouse1F_SinkScript::
	msgbox PlayersHouse1F_SinkText, MSGBOX_SIGN
	end

PlayersHouse1F_FridgeScript::
	msgbox PlayersHouse1F_FridgeText, MSGBOX_SIGN
	end

PlayersHouse1F_TVScript::
	msgbox PlayersHouse1F_TVText, MSGBOX_SIGN
	end

PlayersHouse1F_HurryUpElmIsWaitingText_Placeholder:
	.string "PROF.ELM is wait-ing for you.$"

PlayersHouse1F_NeighborMornIntroText_Placeholder:
	.string "Good morning, {PLAYER}!$"

PlayersHouse1F_StoveText:
	.string "Mom's specialty!\p"
	.string "CINNABAR VOLCANO BURGER!$"

PlayersHouse1F_SinkText:
	.string "The sink is spot-less. Mom likes it\n"
	.string "clean.$"

PlayersHouse1F_FridgeText:
	.string "Let's see what's in the fridge…\p"
	.string "FRESH WATER and tasty LEMONADE!$"

PlayersHouse1F_TVText:
	.string "There's a movie on TV: Stars dot the\p"
	.string "sky as two boys ride on a train…\p"
	.string "I'd better get rolling too!$"
@ END ditto:import_crystal_events
