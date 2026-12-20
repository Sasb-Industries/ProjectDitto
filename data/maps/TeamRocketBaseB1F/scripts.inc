@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TeamRocketBaseB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): TeamRocketBaseB1FNoopScene, SCENE_TEAMROCKETBASEB1F_TRAPS
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, TeamRocketBaseB1FHideSecurityGruntCallback
@ Crystal trigger not placed: (24, 2) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera1a
@ Crystal trigger not placed: (24, 3) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera1b
@ Crystal trigger not placed: (6, 2) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera2a
@ Crystal trigger not placed: (6, 3) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera2b
@ Crystal trigger not placed: (24, 6) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera3a
@ Crystal trigger not placed: (24, 7) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera3b
@ Crystal trigger not placed: (22, 16) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera4
@ Crystal trigger not placed: (8, 16) SCENE_TEAMROCKETBASEB1F_TRAPS -> SecurityCamera5
@ Crystal trigger not placed: (2, 7) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap1
@ Crystal trigger not placed: (3, 7) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap2
@ Crystal trigger not placed: (4, 7) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap3
@ Crystal trigger not placed: (1, 8) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap4
@ Crystal trigger not placed: (3, 8) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap5
@ Crystal trigger not placed: (5, 8) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap6
@ Crystal trigger not placed: (3, 9) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap7
@ Crystal trigger not placed: (4, 9) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap8
@ Crystal trigger not placed: (1, 10) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap9
@ Crystal trigger not placed: (2, 10) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap10
@ Crystal trigger not placed: (3, 10) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap11
@ Crystal trigger not placed: (5, 10) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap12
@ Crystal trigger not placed: (2, 11) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap13
@ Crystal trigger not placed: (4, 11) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap14
@ Crystal trigger not placed: (1, 12) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap15
@ Crystal trigger not placed: (2, 12) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap16
@ Crystal trigger not placed: (4, 12) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap17
@ Crystal trigger not placed: (5, 12) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap18
@ Crystal trigger not placed: (1, 13) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap19
@ Crystal trigger not placed: (3, 13) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap20
@ Crystal trigger not placed: (4, 13) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap21
@ Crystal trigger not placed: (5, 13) SCENE_TEAMROCKETBASEB1F_TRAPS -> ExplodingTrap22

TeamRocketBaseB1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
TeamRocketBaseB1F_ObjectEvent::
	end

TeamRocketBaseB1F_TrainerGruntM16::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_16, TeamRocketBaseB1F_GruntM16SeenText, TeamRocketBaseB1F_GruntM16BeatenText
	msgbox TeamRocketBaseB1F_GruntM16AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB1F_TrainerScientistJed::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_JED, TeamRocketBaseB1F_ScientistJedSeenText, TeamRocketBaseB1F_ScientistJedBeatenText
	msgbox TeamRocketBaseB1F_ScientistJedAfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB1F_HyperPotion::
	finditem ITEM_HYPER_POTION
	end

TeamRocketBaseB1F_Nugget::
	finditem ITEM_NUGGET
	end

TeamRocketBaseB1F_GuardSpec::
	finditem ITEM_GUARD_SPEC
	end

@ Project Ditto placeholder: needs hand script (cutscene: playsound; Crystal TeamRocketBaseB1FSecretSwitch)
TeamRocketBaseB1F_SecretSwitch::
	msgbox TeamRocketBaseB1F_SecretSwitchText_Placeholder, MSGBOX_SIGN
	end

TeamRocketBaseB1F_SecurityCamera::
	msgbox TeamRocketBaseB1F_SecurityCameraText, MSGBOX_SIGN
	end

TeamRocketBaseB1F_Bookshelf::
	goto DittoJohto_EventScript_TeamRocketOath

TeamRocketBaseB1F_GruntM16SeenText:
	.string "Heheh. Feeling lucky, punk?\p"
	.string "Go ahead, take another step.\p"
	.string "We've got traps set in the floor!$"

TeamRocketBaseB1F_GruntM16BeatenText:
	.string "Kaboom!$"

TeamRocketBaseB1F_GruntM16AfterBattleText:
	.string "I don't even know where the traps are\n"
	.string "planted.\p"
	.string "You'll just have to collect your courage\n"
	.string "and walk.$"

TeamRocketBaseB1F_ScientistJedSeenText:
	.string "This was once a ninja hideout.\p"
	.string "There are traps to confound intruders\n"
	.string "like you.$"

TeamRocketBaseB1F_ScientistJedBeatenText:
	.string "I get it…$"

TeamRocketBaseB1F_ScientistJedAfterBattleText:
	.string "All right. I'll divulge a secret about our\n"
	.string "hideout.\p"
	.string "That thing on the floor up ahead is a\n"
	.string "warp panel.\p"
	.string "If you step on it, you'll be warped back\n"
	.string "to the entrance.$"

TeamRocketBaseB1F_SecretSwitchText_Placeholder:
	.string "A secret switch! Better press it.$"

TeamRocketBaseB1F_SecurityCameraText:
	.string "It's a PERSIAN statue…\p"
	.string "Its eyes are oddly shiny.$"
@ END ditto:import_crystal_events
