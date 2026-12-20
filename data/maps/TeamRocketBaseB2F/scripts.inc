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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM17)
TeamRocketBaseB2F_TrainerGruntM17::
	msgbox TeamRocketBaseB2F_GruntM17SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM18)
TeamRocketBaseB2F_TrainerGruntM18::
	msgbox TeamRocketBaseB2F_GruntM18SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM19)
TeamRocketBaseB2F_TrainerGruntM19::
	msgbox TeamRocketBaseB2F_GruntM19SeenText_Placeholder, MSGBOX_NPC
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

TeamRocketBaseB2F_GruntM17SeenText_Placeholder:
	.string "The door won't open?$"

TeamRocketBaseB2F_GruntM18SeenText_Placeholder:
	.string "Oh, a kid? I don't really like this, but\n"
	.string "eliminate you I must.$"

TeamRocketBaseB2F_GruntM19SeenText_Placeholder:
	.string "You rotten little pest!$"

TeamRocketBaseB2F_RocketBaseDoorNoPasswordText_Placeholder:
	.string "The door's closed…$"

TeamRocketBaseB2F_RocketBaseB2FTransmitterText_Placeholder:
	.string "It's the radio transmitter that's\n"
	.string "sending the sinister signal.$"
@ END ditto:import_crystal_events
