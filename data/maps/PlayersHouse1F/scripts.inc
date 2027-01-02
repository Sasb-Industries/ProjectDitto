@ Project Ditto: the player's old house in New Bark Town (johto_scripting.md, area 1). Crystal's
@ Mom is the player's GRANDMA, who looks after the house (no Bank of Mom, no Pokegear). Like Pallet's aunt,
@ she heals the party, and a blackout in Johto before any Johto POKéMON CENTER wakes the player
@ here: HEAL_LOCATION_JOHTO_PLAYERS_HOUSE (7, 5), set as the respawn on first arrival in Johto
@ (Route 26 and Route 27, FLAG_JOHTO_A1_ARRIVED). Every Johto center sets its own on entry.
@ She is the player's grandmother (decided by Sasha, 2026-12-21). Her lines are new.

PlayersHouse1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PlayersHouse1F_OnFrame
	.byte 0

@ Runs once on each entry. Only the whiteout respawn tile, (7, 5), starts the scene.
PlayersHouse1F_OnFrame:
	map_script_2 VAR_TEMP_0, 0, PlayersHouse1F_EventScript_CheckWhiteout
	.2byte 0

PlayersHouse1F_EventScript_CheckWhiteout::
	lockall
	setvar VAR_TEMP_0, 1
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ne VAR_0x8004, 7, PlayersHouse1F_EventScript_NotWhiteout
	goto_if_ne VAR_0x8005, 5, PlayersHouse1F_EventScript_NotWhiteout
	turnobject LOCALID_PLAYER, DIR_NORTH
	turnobject LOCALID_PLAYERS_HOUSE_1F_RELATIVE, DIR_SOUTH
	msgbox PlayersHouse1F_Text_WornOutComeRest, MSGBOX_DEFAULT
	goto PlayersHouse1F_EventScript_RelativeHeal
	end

PlayersHouse1F_EventScript_NotWhiteout::
	releaseall
	end

PlayersHouse1F_MomScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_MET_RELATIVE, PlayersHouse1F_EventScript_RelativeRest
	setflag FLAG_JOHTO_A1_MET_RELATIVE
@ Project Ditto: NEW LINE for Sasha's review (the relative's welcome)
	msgbox PlayersHouse1F_Text_Welcome, MSGBOX_DEFAULT
	goto_if_ne VAR_JOHTO_A1_PROGRESS, 0, PlayersHouse1F_EventScript_RelativeHeal
	msgbox PlayersHouse1F_Text_ElmWasLooking, MSGBOX_DEFAULT
	goto PlayersHouse1F_EventScript_RelativeHeal
	end

PlayersHouse1F_EventScript_RelativeRest::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PlayersHouse1F_Text_YouShouldTakeQuickRest, MSGBOX_DEFAULT
	goto PlayersHouse1F_EventScript_RelativeHeal
	end

PlayersHouse1F_EventScript_RelativeHeal::
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PlayersHouse1F_Text_LookingGreatTakeCare, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYERS_HOUSE_1F_RELATIVE, Common_Movement_FaceLeft
	waitmovement 0
	releaseall
	end

PlayersHouse1F_NeighborScript::
	lock
	faceplayer
	gettimeofday
	goto_if_eq VAR_RESULT, TIME_MORNING, PlayersHouse1F_EventScript_NeighborMorning
	goto_if_eq VAR_RESULT, TIME_DAY, PlayersHouse1F_EventScript_NeighborDay
	msgbox PlayersHouse1F_NeighborNiteIntro, MSGBOX_DEFAULT
	goto PlayersHouse1F_EventScript_NeighborMain
	end

PlayersHouse1F_EventScript_NeighborMorning::
	msgbox PlayersHouse1F_NeighborMornIntro, MSGBOX_DEFAULT
	goto PlayersHouse1F_EventScript_NeighborMain
	end

PlayersHouse1F_EventScript_NeighborDay::
	msgbox PlayersHouse1F_NeighborDayIntro, MSGBOX_DEFAULT
	goto PlayersHouse1F_EventScript_NeighborMain
	end

PlayersHouse1F_EventScript_NeighborMain::
	msgbox PlayersHouse1F_Neighbor, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYERS_HOUSE_1F_NEIGHBOR, Common_Movement_FaceRight
	waitmovement 0
	release
	end

@ Crystal's kitchen signs speak of Mom; here it is Grandma's kitchen.
PlayersHouse1F_StoveScript::
	msgbox PlayersHouse1F_Text_GrandmaStove, MSGBOX_SIGN
	end

PlayersHouse1F_SinkScript::
	msgbox PlayersHouse1F_Text_GrandmaSink, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review (Crystal's line, with Grandma for Mom)
PlayersHouse1F_Text_GrandmaStove:
	.string "Grandma's specialty!\p"
	.string "CINNABAR VOLCANO BURGER!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal's line, with Grandma for Mom)
PlayersHouse1F_Text_GrandmaSink:
	.string "The sink is spotless. Grandma likes it\n"
	.string "clean.$"

PlayersHouse1F_Text_Welcome:
	.string "GRANDMA: {PLAYER}! You came all the\n"
	.string "way from KANTO!\p"
	.string "Welcome back to NEW BARK TOWN. I keep\n"
	.string "this house ready for you.$"

@ Only before PROF.ELM has been met: a player who skips the house first hears this later.
PlayersHouse1F_Text_ElmWasLooking:
	.string "PROF.ELM was looking for you.$"

PlayersHouse1F_Text_YouShouldTakeQuickRest:
	.string "GRANDMA: {PLAYER}, you look tired.\n"
	.string "Come, have a little rest.$"

PlayersHouse1F_Text_WornOutComeRest:
	.string "GRANDMA: Oh, {PLAYER}! You look\n"
	.string "worn out.\p"
	.string "Come in and have a good rest.$"

PlayersHouse1F_Text_LookingGreatTakeCare:
	.string "GRANDMA: There. You and your\n"
	.string "POKéMON look much better.\l"
	.string "Take care out there!$"

PlayersHouse1F_NeighborMornIntro:
	.string "Good morning, {PLAYER}!\p"
	.string "I'm visiting!$"

PlayersHouse1F_NeighborDayIntro:
	.string "Hello, {PLAYER}! I'm visiting!$"

PlayersHouse1F_NeighborNiteIntro:
	.string "Good evening, {PLAYER}!\p"
	.string "I'm visiting!$"

PlayersHouse1F_Neighbor:
	.string "{PLAYER}, have you heard?\p"
	.string "My daughter is adamant about becoming\n"
	.string "PROF. ELM's assistant.\p"
	.string "She really loves POKéMON!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PlayersHouse1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): PlayersHouse1FNoop1Scene, SCENE_PLAYERSHOUSE1F_MEET_MOM
@ Crystal scene script not ported (story state): PlayersHouse1FNoop2Scene, SCENE_PLAYERSHOUSE1F_NOOP
@ Crystal trigger not placed: (8, 4) SCENE_PLAYERSHOUSE1F_MEET_MOM -> MeetMomLeftScript
@ Crystal trigger not placed: (9, 4) SCENE_PLAYERSHOUSE1F_MEET_MOM -> MeetMomRightScript

PlayersHouse1F_FridgeScript::
	msgbox PlayersHouse1F_FridgeText, MSGBOX_SIGN
	end

PlayersHouse1F_TVScript::
	msgbox PlayersHouse1F_TVText, MSGBOX_SIGN
	end

PlayersHouse1F_FridgeText:
	.string "Let's see what's in the fridge…\p"
	.string "FRESH WATER and tasty LEMONADE!$"

PlayersHouse1F_TVText:
	.string "There's a movie on TV: Stars dot the sky\n"
	.string "as two boys ride on a train…\p"
	.string "I'd better get rolling too!$"
@ END ditto:import_crystal_events
