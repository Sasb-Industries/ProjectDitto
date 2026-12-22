
@ Hand scripts (Project Ditto, Johto area 6). Crystal's TeamRocketBaseB1F.asm. Local id 1 is the
@ camera grunt (hidden except while a camera scene plays).
TeamRocketBaseB1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TeamRocketBaseB1F_OnTransition
	.byte 0

TeamRocketBaseB1F_OnTransition::
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	end

TeamRocketBaseB1F_NoSecurityCamera::
	@ a coord event that changes nothing must still release: without it the player's last step stays
	@ "just taken", the trigger fires again every frame and no input gets through
	releaseall
	end

@ Walking past a security camera calls two Rockets, one after the other. They only come once per
@ camera, and not at all after the secret switch (or once the base is cleared).
TeamRocketBaseB1F_SecurityCamera1a::
	goto_if_set FLAG_JOHTO_A6_CAMERA_1, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 19, 2
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 19, 2
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_1
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera1b::
	goto_if_set FLAG_JOHTO_A6_CAMERA_1, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 19, 3
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 19, 3
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_1
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera2a::
	goto_if_set FLAG_JOHTO_A6_CAMERA_2, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 4, 7
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera2
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	setobjectxyperm 1, 12, 5
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera3
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_2
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera2b::
	goto_if_set FLAG_JOHTO_A6_CAMERA_2, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 4, 8
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera4
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	setobjectxyperm 1, 12, 5
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera5
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_2
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera3a::
	goto_if_set FLAG_JOHTO_A6_CAMERA_3, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 19, 6
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	setobjectxyperm 1, 25, 11
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera6
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_3
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera3b::
	goto_if_set FLAG_JOHTO_A6_CAMERA_3, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 19, 7
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	setobjectxyperm 1, 25, 12
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera7
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_3
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera4::
	goto_if_set FLAG_JOHTO_A6_CAMERA_4, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 17, 16
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	setobjectxyperm 1, 25, 11
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera8
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_4
	releaseall
	end

TeamRocketBaseB1F_SecurityCamera5::
	goto_if_set FLAG_JOHTO_A6_CAMERA_5, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	setvar VAR_0x8004, TRUE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	setobjectxyperm 1, 3, 16
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	applymovement 1, TeamRocketBaseB1F_Movement_Camera1
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt1
	call TeamRocketBaseB1F_PlaySecurityCameraSounds
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	playbgm MUS_GSC_ROCKET_ENCOUNTER, FALSE
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	setobjectxyperm 1, 14, 16
	clearflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	addobject 1
	applymovement 1, TeamRocketBaseB1F_Movement_Camera9
	waitmovement 0
	call TeamRocketBaseB1F_CameraGrunt2
	setflag FLAG_JOHTO_A6_CAMERA_5
	releaseall
	end

TeamRocketBaseB1F_CameraGrunt1::
	msgbox TeamRocketBaseB1F_Text_CameraGrunt1SeenText, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, 1
	trainerbattle_no_intro TRAINER_JOHTO_GRUNTM_20, TeamRocketBaseB1F_Text_CameraGrunt1BeatenText
	removeobject 1
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	fadedefaultbgm
	return

TeamRocketBaseB1F_CameraGrunt2::
	msgbox TeamRocketBaseB1F_Text_CameraGrunt2SeenText, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, 1
	trainerbattle_no_intro TRAINER_JOHTO_GRUNTM_21, TeamRocketBaseB1F_Text_CameraGrunt2BeatenText
	removeobject 1
	setflag FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_SECURITY_GRUNTS
	fadedefaultbgm
	return

TeamRocketBaseB1F_PlaySecurityCameraSounds::
	playse SE_BALL_TRAY_ENTER
	delay 10
	playse SE_BALL_TRAY_ENTER
	delay 10
	playse SE_BALL_TRAY_ENTER
	delay 10
	playse SE_BALL_TRAY_ENTER
	delay 10
	playse SE_BALL_TRAY_ENTER
	delay 10
	playse SE_BALL_TRAY_ENTER
	return

TeamRocketBaseB1F_Movement_Camera1:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

TeamRocketBaseB1F_Movement_Camera2:
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_right
	step_end

TeamRocketBaseB1F_Movement_Camera3:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

@ Crystal: he jumps over a trap
TeamRocketBaseB1F_Movement_Camera4:
	jump_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_right
	step_end

TeamRocketBaseB1F_Movement_Camera5:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB1F_Movement_Camera6:
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	step_end

TeamRocketBaseB1F_Movement_Camera7:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_left
	step_end

TeamRocketBaseB1F_Movement_Camera8:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

TeamRocketBaseB1F_Movement_Camera9:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

@ The floor traps: a wild Voltorb, Koffing or Geodude that only knows Self-Destruct (Crystal's BATTLETYPE_TRAP).
@ Level 65 (static levels are multiples of 5; Pryce stage, wild band 64-67; Crystal 21-23). Each goes off once.

TeamRocketBaseB1F_ExplodingTrap1::
	goto_if_set FLAG_JOHTO_A6_TRAP_1, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_KoffingExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_1
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap2::
	goto_if_set FLAG_JOHTO_A6_TRAP_2, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_2
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap3::
	goto_if_set FLAG_JOHTO_A6_TRAP_3, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_GeodudeExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_3
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap4::
	goto_if_set FLAG_JOHTO_A6_TRAP_4, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_4
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap5::
	goto_if_set FLAG_JOHTO_A6_TRAP_5, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_GeodudeExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_5
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap6::
	goto_if_set FLAG_JOHTO_A6_TRAP_6, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_KoffingExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_6
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap7::
	goto_if_set FLAG_JOHTO_A6_TRAP_7, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_7
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap8::
	goto_if_set FLAG_JOHTO_A6_TRAP_8, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_KoffingExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_8
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap9::
	goto_if_set FLAG_JOHTO_A6_TRAP_9, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_KoffingExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_9
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap10::
	goto_if_set FLAG_JOHTO_A6_TRAP_10, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_10
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap11::
	goto_if_set FLAG_JOHTO_A6_TRAP_11, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_GeodudeExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_11
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap12::
	goto_if_set FLAG_JOHTO_A6_TRAP_12, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_GeodudeExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_12
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap13::
	goto_if_set FLAG_JOHTO_A6_TRAP_13, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_GeodudeExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_13
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap14::
	goto_if_set FLAG_JOHTO_A6_TRAP_14, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_KoffingExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_14
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap15::
	goto_if_set FLAG_JOHTO_A6_TRAP_15, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_15
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap16::
	goto_if_set FLAG_JOHTO_A6_TRAP_16, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_KoffingExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_16
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap17::
	goto_if_set FLAG_JOHTO_A6_TRAP_17, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_17
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap18::
	goto_if_set FLAG_JOHTO_A6_TRAP_18, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_GeodudeExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_18
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap19::
	goto_if_set FLAG_JOHTO_A6_TRAP_19, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_GeodudeExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_19
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap20::
	goto_if_set FLAG_JOHTO_A6_TRAP_20, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_20
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap21::
	goto_if_set FLAG_JOHTO_A6_TRAP_21, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_KoffingExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_21
	releaseall
	end

TeamRocketBaseB1F_ExplodingTrap22::
	goto_if_set FLAG_JOHTO_A6_TRAP_22, TeamRocketBaseB1F_NoSecurityCamera
	lockall
	call TeamRocketBaseB1F_VoltorbExplodingTrap
	setflag FLAG_JOHTO_A6_TRAP_22
	releaseall
	end

TeamRocketBaseB1F_VoltorbExplodingTrap::
	fadescreen FADE_TO_WHITE
	playmoncry SPECIES_VOLTORB, CRY_MODE_ENCOUNTER
	fadescreen FADE_FROM_WHITE
	waitmoncry
	setwildbattle SPECIES_VOLTORB, 65
	special DittoMakeScriptedWildMonSelfDestruct
	dowildbattle
	return

TeamRocketBaseB1F_KoffingExplodingTrap::
	fadescreen FADE_TO_WHITE
	playmoncry SPECIES_KOFFING, CRY_MODE_ENCOUNTER
	fadescreen FADE_FROM_WHITE
	waitmoncry
	setwildbattle SPECIES_KOFFING, 65
	special DittoMakeScriptedWildMonSelfDestruct
	dowildbattle
	return

TeamRocketBaseB1F_GeodudeExplodingTrap::
	fadescreen FADE_TO_WHITE
	playmoncry SPECIES_GEODUDE, CRY_MODE_ENCOUNTER
	fadescreen FADE_FROM_WHITE
	waitmoncry
	setwildbattle SPECIES_GEODUDE, 65
	special DittoMakeScriptedWildMonSelfDestruct
	dowildbattle
	return

TeamRocketBaseB1F_SecretSwitch::
	lockall
	goto_if_set FLAG_JOHTO_A6_CAMERAS_OFF, TeamRocketBaseB1F_SecretSwitchOff
	msgbox TeamRocketBaseB1F_Text_SecretSwitchText, MSGBOX_DEFAULT
	playse SE_PIN
	setflag FLAG_JOHTO_A6_CAMERAS_OFF
	setflag FLAG_JOHTO_A6_CAMERA_1
	setflag FLAG_JOHTO_A6_CAMERA_2
	setflag FLAG_JOHTO_A6_CAMERA_3
	setflag FLAG_JOHTO_A6_CAMERA_4
	setflag FLAG_JOHTO_A6_CAMERA_5
	releaseall
	end

TeamRocketBaseB1F_SecretSwitchOff::
	msgbox TeamRocketBaseB1F_Text_SwitchOffText, MSGBOX_DEFAULT
	releaseall
	end

TeamRocketBaseB1F_Text_CameraGrunt1SeenText:
	.string "Hey! Intruder alert!$"

TeamRocketBaseB1F_Text_CameraGrunt1BeatenText:
	.string "Dang… I failed…$"

TeamRocketBaseB1F_Text_CameraGrunt2SeenText:
	.string "It's my turn! There's no escape!$"

TeamRocketBaseB1F_Text_CameraGrunt2BeatenText:
	.string "Surveillance cams are in the POKéMON\n"
	.string "statues.\p"
	.string "We'll keep appearing until you trip a\n"
	.string "secret switch.$"

TeamRocketBaseB1F_Text_SecretSwitchText:
	.string "A secret switch! Better press it.$"

TeamRocketBaseB1F_Text_SwitchOffText:
	.string "The switch is turned off.$"

@ Crystal assigns this object's script at run time: it is shown only during cutscenes, when nothing can
@ be talked to (hidden otherwise), so there is no script of its own.
TeamRocketBaseB1F_ObjectEvent::
	end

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

TeamRocketBaseB1F_SecurityCameraText:
	.string "It's a PERSIAN statue…\p"
	.string "Its eyes are oddly shiny.$"
@ END ditto:import_crystal_events
