@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TeamRocketBaseB2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop1Scene, SCENE_TEAMROCKETBASEB2F_LANCE_HEALS
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop2Scene, SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop3Scene, SCENE_TEAMROCKETBASEB2F_ELECTRODES
@ Crystal scene script not ported (story state): TeamRocketBaseB2FNoop4Scene, SCENE_TEAMROCKETBASEB2F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, TeamRocketBaseB2FTransmitterDoorCallback
@ Crystal trigger not placed: (5, 14) SCENE_TEAMROCKETBASEB2F_LANCE_HEALS -> LanceHealsScript1
@ Crystal trigger not placed: (4, 13) SCENE_TEAMROCKETBASEB2F_LANCE_HEALS -> LanceHealsScript2
@ Crystal trigger not placed: (14, 11) SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS -> RocketBaseBossFLeft
@ Crystal trigger not placed: (15, 11) SCENE_TEAMROCKETBASEB2F_ROCKET_BOSS -> RocketBaseBossFRight
@ Crystal trigger not placed: (14, 12) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseCantLeaveScript
@ Crystal trigger not placed: (15, 12) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseCantLeaveScript
@ Crystal trigger not placed: (12, 3) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseLancesSideScript
@ Crystal trigger not placed: (12, 10) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseLancesSideScript
@ Crystal trigger not placed: (12, 11) SCENE_TEAMROCKETBASEB2F_ELECTRODES -> RocketBaseLancesSideScript

TeamRocketBaseB2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
TeamRocketBaseB2F_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal RocketElectrode1)
TeamRocketBaseB2F_RocketElectrode1::
	msgbox TeamRocketBaseB2F_RocketBaseLanceElectrodeDoneText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal RocketElectrode2)
TeamRocketBaseB2F_RocketElectrode2::
	msgbox TeamRocketBaseB2F_RocketBaseLanceElectrodeDoneText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal RocketElectrode3)
TeamRocketBaseB2F_RocketElectrode3::
	msgbox TeamRocketBaseB2F_RocketBaseLanceElectrodeDoneText_Placeholder, MSGBOX_NPC
	end

TeamRocketBaseB2F_TrainerGruntM17::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_17, TeamRocketBaseB2F_GruntM17SeenText, TeamRocketBaseB2F_GruntM17BeatenText
	msgbox TeamRocketBaseB2F_GruntM17AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB2F_TrainerGruntM18::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_18, TeamRocketBaseB2F_GruntM18SeenText, TeamRocketBaseB2F_GruntM18BeatenText
	msgbox TeamRocketBaseB2F_GruntM18AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB2F_TrainerGruntM19::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_19, TeamRocketBaseB2F_GruntM19SeenText, TeamRocketBaseB2F_GruntM19BeatenText
	msgbox TeamRocketBaseB2F_GruntM19AfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (conditional sign (BGEVENT_IFNOTSET); Crystal TeamRocketBaseB2FLockedDoor)
TeamRocketBaseB2F_LockedDoor::
	msgbox TeamRocketBaseB2F_RocketBaseDoorNoPasswordText_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal TeamRocketBaseB2FTransmitterScript)
TeamRocketBaseB2F_TransmitterScript::
	msgbox TeamRocketBaseB2F_RocketBaseB2FTransmitterText_Placeholder, MSGBOX_SIGN
	end

TeamRocketBaseB2F_RocketBaseLanceElectrodeDoneText_Placeholder:
	.string "LANCE: That odd signal has finally\n"
	.string "stopped.$"

TeamRocketBaseB2F_GruntM17SeenText:
	.string "The door won't open?\p"
	.string "Well, duh. It has to have a password\n"
	.string "that only TEAM ROCKET knows.$"

TeamRocketBaseB2F_GruntM17BeatenText:
	.string "What? I lost?$"

TeamRocketBaseB2F_GruntM17AfterBattleText:
	.string "Heh, I'm just a GRUNT.\p"
	.string "I don't know the password. Too bad for\n"
	.string "you.$"

TeamRocketBaseB2F_GruntM18SeenText:
	.string "Oh, a kid? I don't really like this, but\n"
	.string "eliminate you I must.$"

TeamRocketBaseB2F_GruntM18BeatenText:
	.string "I knew I'd lose…$"

TeamRocketBaseB2F_GruntM18AfterBattleText:
	.string "I got wiped out on the last mission by a\n"
	.string "kid too.\p"
	.string "When we were abducting POKéMON, this\n"
	.string "kid with long red hair and mean- looking\l"
	.string "eyes just creamed me…$"

TeamRocketBaseB2F_GruntM19SeenText:
	.string "You rotten little pest!$"

TeamRocketBaseB2F_GruntM19BeatenText:
	.string "Grrrr…$"

TeamRocketBaseB2F_GruntM19AfterBattleText:
	.string "Heh, only the boss knows the password\n"
	.string "for that door.\p"
	.string "Where's the boss? Who knows? Go look\n"
	.string "for yourself.$"

TeamRocketBaseB2F_RocketBaseDoorNoPasswordText_Placeholder:
	.string "The door's closed…$"

TeamRocketBaseB2F_RocketBaseB2FTransmitterText_Placeholder:
	.string "It's the radio transmitter that's\n"
	.string "sending the sinister signal.$"
@ END ditto:import_crystal_events
