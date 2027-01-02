@ Project Ditto: New Bark Town (johto_scripting.md, area 1). The teacher's "stop" triggers at the west
@ exit are not placed: they stop a player with no POKéMON, and this player arrives with a team.
@ The rival (SILVER) peers at the lab from the start and shoves the player away.

NewBarkTown_TeacherScript::
	lock
	faceplayer
	goto_if_ge VAR_JOHTO_A1_PROGRESS, 6, NewBarkTown_EventScript_TeacherLeaving
	goto_if_ge VAR_JOHTO_A1_PROGRESS, 2, NewBarkTown_EventScript_TeacherAdorable
@ Project Ditto: NEW LINE for Sasha's review (Crystal's line here is about the POKeGEAR, which is dropped)
	msgbox NewBarkTown_Text_TeacherMeetElm, MSGBOX_DEFAULT
	release
	end

NewBarkTown_EventScript_TeacherAdorable::
	msgbox NewBarkTown_YourMonIsAdorable, MSGBOX_DEFAULT
	release
	end

NewBarkTown_EventScript_TeacherLeaving::
@ Project Ditto: NEW LINE for Sasha's review (Crystal's line tells the player to tell Mom)
	msgbox NewBarkTown_Text_TeacherLeaving, MSGBOX_DEFAULT
	release
	end

@ Crystal's scene, step for step. SILVER can only be talked to from the west, at (2, 2). He pushes the
@ player down one step and follows into their place (Crystal's `follow`, done here by moving both at
@ once), faces down, then shoves them two more tiles while he steps back to (3, 2). Leaving out the
@ follow walked him into the lab's wall.
NewBarkTown_RivalScript::
	lockall
	msgbox NewBarkTown_RivalText1, MSGBOX_DEFAULT
	applymovement LOCALID_NEW_BARK_TOWN_RIVAL, Common_Movement_FaceLeft
	waitmovement 0
	msgbox NewBarkTown_RivalText2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, NewBarkTown_Movement_PushedAway
	applymovement LOCALID_NEW_BARK_TOWN_RIVAL, NewBarkTown_Movement_RivalFollows
	waitmovement 0
	delay 10
	applymovement LOCALID_NEW_BARK_TOWN_RIVAL, Common_Movement_FaceDown
	waitmovement 0
	delay 10
	playse SE_M_STRENGTH
	applymovement LOCALID_PLAYER, NewBarkTown_Movement_ShovedOut
	waitmovement 0
	applymovement LOCALID_NEW_BARK_TOWN_RIVAL, NewBarkTown_Movement_RivalBackToShadows
	waitmovement 0
	releaseall
	end

@ The player keeps facing up, at SILVER, while being pushed back.
NewBarkTown_Movement_PushedAway:
	face_up
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

@ One frame late, so that the player has left (2, 2) when SILVER steps into it.
NewBarkTown_Movement_RivalFollows:
	delay_4
	walk_left
	step_end

NewBarkTown_Movement_ShovedOut:
	lock_facing_direction
	jump_2_down
	unlock_facing_direction
	step_end

NewBarkTown_Movement_RivalBackToShadows:
	walk_right
	step_end

NewBarkTown_Text_TeacherMeetElm:
	.string "Have you met PROF.ELM yet?\p"
	.string "His LAB is right over there. He was\n"
	.string "asking after you.$"

NewBarkTown_Text_TeacherLeaving:
	.string "Off again already, {PLAYER}?\p"
	.string "Say goodbye to your GRANDMA before you\n"
	.string "leave!$"

NewBarkTown_YourMonIsAdorable:
	.string "Oh! Your POKéMON is adorable! I wish I\n"
	.string "had one!$"

NewBarkTown_RivalText1:
	.string "……\p"
	.string "So this is the famous ELM POKéMON LAB…$"

NewBarkTown_RivalText2:
	.string "…What are you staring at?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for NewBarkTown, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): NewBarkTownNoop1Scene, SCENE_NEWBARKTOWN_TEACHER_STOPS_YOU
@ Crystal scene script not ported (story state): NewBarkTownNoop2Scene, SCENE_NEWBARKTOWN_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, NewBarkTownFlypointCallback
@ Crystal trigger not placed: (1, 8) SCENE_NEWBARKTOWN_TEACHER_STOPS_YOU -> NewBarkTown_TeacherStopsYouScene1
@ Crystal trigger not placed: (1, 9) SCENE_NEWBARKTOWN_TEACHER_STOPS_YOU -> NewBarkTown_TeacherStopsYouScene2

NewBarkTown_MapScripts::
	.byte 0

NewBarkTown_FisherScript::
	msgbox NewBarkTown_Text_ElmDiscoveredNewMon, MSGBOX_NPC
	end

NewBarkTown_Sign::
	msgbox NewBarkTown_SignText, MSGBOX_SIGN
	end

NewBarkTown_PlayersHouseSign::
	msgbox NewBarkTown_PlayersHouseSignText, MSGBOX_SIGN
	end

NewBarkTown_ElmsLabSign::
	msgbox NewBarkTown_ElmsLabSignText, MSGBOX_SIGN
	end

NewBarkTown_ElmsHouseSign::
	msgbox NewBarkTown_ElmsHouseSignText, MSGBOX_SIGN
	end

NewBarkTown_Text_ElmDiscoveredNewMon:
	.string "Yo, {PLAYER}!\p"
	.string "I hear PROF.ELM discovered some new\n"
	.string "POKéMON.$"

NewBarkTown_SignText:
	.string "NEW BARK TOWN\p"
	.string "The Town Where the Winds of a New\n"
	.string "Beginning Blow$"

NewBarkTown_PlayersHouseSignText:
	.string "{PLAYER}'s House$"

NewBarkTown_ElmsLabSignText:
	.string "ELM POKéMON LAB$"

NewBarkTown_ElmsHouseSignText:
	.string "ELM'S HOUSE$"
@ END ditto:import_crystal_events
