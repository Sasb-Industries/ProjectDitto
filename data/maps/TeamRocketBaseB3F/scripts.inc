@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TeamRocketBaseB3F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): TeamRocketBaseB3FLanceGetsPasswordScene, SCENE_TEAMROCKETBASEB3F_LANCE_GETS_PASSWORD
@ Crystal scene script not ported (story state): TeamRocketBaseB3FNoop1Scene, SCENE_TEAMROCKETBASEB3F_RIVAL_ENCOUNTER
@ Crystal scene script not ported (story state): TeamRocketBaseB3FNoop2Scene, SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS
@ Crystal scene script not ported (story state): TeamRocketBaseB3FNoop3Scene, SCENE_TEAMROCKETBASEB3F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, TeamRocketBaseB3FCheckGiovanniDoorCallback
@ Crystal trigger not placed: (10, 8) SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS -> RocketBaseBossLeft
@ Crystal trigger not placed: (11, 8) SCENE_TEAMROCKETBASEB3F_ROCKET_BOSS -> RocketBaseBossRight
@ Crystal trigger not placed: (8, 10) SCENE_TEAMROCKETBASEB3F_RIVAL_ENCOUNTER -> RocketBaseRival

TeamRocketBaseB3F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; Crystal LanceGetPasswordScript)
TeamRocketBaseB3F_LanceGetPasswordScript::
	msgbox TeamRocketBaseB3F_LanceGetPasswordText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
TeamRocketBaseB3F_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (sets story state: setevent; Crystal RocketBaseMurkrow)
TeamRocketBaseB3F_RocketBaseMurkrow::
	msgbox TeamRocketBaseB3F_RocketBaseMurkrowText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal SlowpokeTailGrunt)
TeamRocketBaseB3F_SlowpokeTailGrunt::
	msgbox TeamRocketBaseB3F_GruntF5SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal RaticateTailGrunt)
TeamRocketBaseB3F_RaticateTailGrunt::
	msgbox TeamRocketBaseB3F_GruntM28SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerScientistRoss)
TeamRocketBaseB3F_TrainerScientistRoss::
	msgbox TeamRocketBaseB3F_ScientistRossSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerScientistMitch)
TeamRocketBaseB3F_TrainerScientistMitch::
	msgbox TeamRocketBaseB3F_ScientistMitchSeenText_Placeholder, MSGBOX_NPC
	end

TeamRocketBaseB3F_RocketScript::
	msgbox TeamRocketBaseB3F_RocketText, MSGBOX_NPC
	end

TeamRocketBaseB3F_Protein::
	finditem ITEM_PROTEIN
	end

TeamRocketBaseB3F_XSpecial::
	finditem ITEM_X_SPECIAL
	end

TeamRocketBaseB3F_FullHeal::
	finditem ITEM_FULL_HEAL
	end

TeamRocketBaseB3F_IceHeal::
	finditem ITEM_ICE_HEAL
	end

TeamRocketBaseB3F_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

@ Project Ditto placeholder: needs hand script (conditional sign (BGEVENT_IFNOTSET); Crystal TeamRocketBaseB3FLockedDoor)
TeamRocketBaseB3F_LockedDoor::
	msgbox TeamRocketBaseB3F_LockedDoorNeedsPasswordText_Placeholder, MSGBOX_SIGN
	end

TeamRocketBaseB3F_OathScript::
	goto DittoJohto_EventScript_TeamRocketOath

TeamRocketBaseB3F_LanceGetPasswordText_Placeholder:
	.string "LANCE: It takes two passwords to get\n"
	.string "into the boss's quarters.$"

TeamRocketBaseB3F_RocketBaseMurkrowText_Placeholder:
	.string "MURKROW: The password is…$"

TeamRocketBaseB3F_GruntF5SeenText_Placeholder:
	.string "Do I know the password?$"

TeamRocketBaseB3F_GruntM28SeenText_Placeholder:
	.string "Hyuck-hyuck-hyuck!$"

TeamRocketBaseB3F_ScientistRossSeenText_Placeholder:
	.string "I used to work for SILPH, but now I run\n"
	.string "research for TEAM ROCKET.$"

TeamRocketBaseB3F_ScientistMitchSeenText_Placeholder:
	.string "I don't care that POKéMON are hurt by\n"
	.string "our experiment.$"

TeamRocketBaseB3F_RocketText:
	.string "Urrggh… The guy in the cape is\n"
	.string "incredibly tough…$"

TeamRocketBaseB3F_LockedDoorNeedsPasswordText_Placeholder:
	.string "The door's closed…$"
@ END ditto:import_crystal_events
