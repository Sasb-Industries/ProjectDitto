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

TeamRocketBaseB3F_SlowpokeTailGrunt::
	trainerbattle_single TRAINER_JOHTO_GRUNTF_5, TeamRocketBaseB3F_GruntF5SeenText, TeamRocketBaseB3F_GruntF5BeatenText
	msgbox TeamRocketBaseB3F_GruntF5AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB3F_RaticateTailGrunt::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_28, TeamRocketBaseB3F_GruntM28SeenText, TeamRocketBaseB3F_GruntM28BeatenText
	msgbox TeamRocketBaseB3F_GruntM28AfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB3F_TrainerScientistRoss::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_ROSS, TeamRocketBaseB3F_ScientistRossSeenText, TeamRocketBaseB3F_ScientistRossBeatenText
	msgbox TeamRocketBaseB3F_ScientistRossAfterBattleText, MSGBOX_AUTOCLOSE
	end

TeamRocketBaseB3F_TrainerScientistMitch::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_MITCH, TeamRocketBaseB3F_ScientistMitchSeenText, TeamRocketBaseB3F_ScientistMitchBeatenText
	msgbox TeamRocketBaseB3F_ScientistMitchAfterBattleText, MSGBOX_AUTOCLOSE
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

TeamRocketBaseB3F_GruntF5SeenText:
	.string "Do I know the password?\p"
	.string "Maybe.\p"
	.string "But no weakling's going to get it!$"

TeamRocketBaseB3F_GruntF5BeatenText:
	.string "All right. Stop. I'll tell you.$"

TeamRocketBaseB3F_GruntF5AfterBattleText:
	.string "The password to the boss's room is\n"
	.string "SLOWPOKETAIL.\p"
	.string "But it's useless unless you have two\n"
	.string "passwords.$"

TeamRocketBaseB3F_GruntM28SeenText:
	.string "Hyuck-hyuck-hyuck!\p"
	.string "You're challenging me to a battle?\p"
	.string "Hah! You're nuts, but you have guts!\p"
	.string "I like that!\p"
	.string "If you can beat me, I'll tell you a\n"
	.string "password to the boss's room!$"

TeamRocketBaseB3F_GruntM28BeatenText:
	.string "Hyuck-hyuck-hyuck! You're good!$"

TeamRocketBaseB3F_GruntM28AfterBattleText:
	.string "Hyuck-hyuck-hyuck!\p"
	.string "The password to the boss's room…\p"
	.string "Uh…, I think it is RATICATE TAIL.$"

TeamRocketBaseB3F_ScientistRossSeenText:
	.string "I used to work for SILPH, but now I run\n"
	.string "research for TEAM ROCKET.\p"
	.string "A meddlesome child like you needs to be\n"
	.string "punished.$"

TeamRocketBaseB3F_ScientistRossBeatenText:
	.string "A mere tactical error cost me…$"

TeamRocketBaseB3F_ScientistRossAfterBattleText:
	.string "A radio signal that drives POKé MON\n"
	.string "mad…\p"
	.string "My experiment is a complete success.\p"
	.string "My promotion is assured. This loss\n"
	.string "means absolutely nothing.$"

TeamRocketBaseB3F_ScientistMitchSeenText:
	.string "I don't care that POKéMON are hurt by\n"
	.string "our experiment.$"

TeamRocketBaseB3F_ScientistMitchBeatenText:
	.string "Thinking is my strong suit, not\n"
	.string "battling.$"

TeamRocketBaseB3F_ScientistMitchAfterBattleText:
	.string "If we turn up the power of our radio\n"
	.string "signal for broadcast nationwide…\p"
	.string "The very thought excites me!$"

TeamRocketBaseB3F_RocketText:
	.string "Urrggh… The guy in the cape is\n"
	.string "incredibly tough…$"

TeamRocketBaseB3F_LockedDoorNeedsPasswordText_Placeholder:
	.string "The door's closed…$"
@ END ditto:import_crystal_events
