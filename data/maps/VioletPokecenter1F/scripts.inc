@ Project Ditto: Violet Pokemon Center (johto_scripting.md, area 1). Crystal's phone call that sends
@ ELM's aide is dropped: he is simply here once the ZEPHYRBADGE is in hand (the OnTransition below
@ shows him). He offers the TOGEPI EGG (giveegg; ELM's Togepi hatching scenes are not ported).
VioletPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VioletPokecenter1F_OnTransition_Aide
	.byte 0

VioletPokecenter1F_OnTransition_Aide:
	setrespawn HEAL_LOCATION_JOHTO_VIOLET_CITY
	goto_if_unset FLAG_BADGE_JOHTO_1_GET, VioletPokecenter1F_EventScript_AideStays
	goto_if_set FLAG_JOHTO_A1_GOT_TOGEPI_EGG, VioletPokecenter1F_EventScript_AideStays
	clearflag FLAG_JOHTO_HIDE_ELMS_AIDE_IN_VIOLET_POKEMON_CENTER
	end

VioletPokecenter1F_EventScript_AideStays::
	end

VioletPokecenter1F_ElmsAideScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_REFUSED_TOGEPI_EGG, VioletPokecenter1F_EventScript_AideSecondAsk
	msgbox VioletPokecenter1F_AideFavor, MSGBOX_YESNO
	goto VioletPokecenter1F_EventScript_AideAnswer
	end

VioletPokecenter1F_EventScript_AideSecondAsk::
	msgbox VioletPokecenter1F_AideAskEgg, MSGBOX_YESNO
VioletPokecenter1F_EventScript_AideAnswer::
	goto_if_eq VAR_RESULT, NO, VioletPokecenter1F_EventScript_AideRefused
	specialvar VAR_RESULT, DittoHasRoomForEgg
	goto_if_eq VAR_RESULT, FALSE, VioletPokecenter1F_EventScript_AidePartyFull
	giveegg SPECIES_TOGEPI
	playfanfare MUS_OBTAIN_ITEM
	message VioletPokecenter1F_Text_ReceivedEgg
	waitmessage
	waitfanfare
	call DittoIncubator_EventScript_TellWhereSent
	setflag FLAG_JOHTO_A1_GOT_TOGEPI_EGG
	clearflag FLAG_JOHTO_HIDE_ELMS_AIDE_IN_LAB
@ Project Ditto: NEW LINE for Sasha's review (Crystal: "Please call PROF. ELM when that EGG hatches!", no phones here)
	msgbox VioletPokecenter1F_Text_AideGiveEgg, MSGBOX_DEFAULT
	closemessage
	@ He walks out, as in Crystal; round a player who stands between him and the door.
	goto_if_eq VAR_FACING, DIR_NORTH, VioletPokecenter1F_EventScript_AideGoesRound
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_VIOLET_POKECENTER_1F_ELMS_AIDE, VioletPokecenter1F_Movement_AideStraightOut
	waitmovement 0
	goto VioletPokecenter1F_EventScript_AideGone
	end

VioletPokecenter1F_EventScript_AideGoesRound::
	applymovement LOCALID_VIOLET_POKECENTER_1F_ELMS_AIDE, VioletPokecenter1F_Movement_AideAroundPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_VIOLET_POKECENTER_1F_ELMS_AIDE, VioletPokecenter1F_Movement_AideFinishLeaving
	waitmovement 0
	goto VioletPokecenter1F_EventScript_AideGone
	end

VioletPokecenter1F_EventScript_AideGone::
	playse SE_EXIT
	removeobject LOCALID_VIOLET_POKECENTER_1F_ELMS_AIDE
	setflag FLAG_JOHTO_HIDE_ELMS_AIDE_IN_VIOLET_POKEMON_CENTER
	release
	end

VioletPokecenter1F_Movement_AideStraightOut:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

VioletPokecenter1F_Movement_AideAroundPlayer:
	walk_left
	walk_down
	step_end

VioletPokecenter1F_Movement_AideFinishLeaving:
	walk_down
	walk_down
	walk_down
	step_end

VioletPokecenter1F_EventScript_AideRefused::
	msgbox VioletPokecenter1F_AideRefuse, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A1_REFUSED_TOGEPI_EGG
	release
	end

VioletPokecenter1F_EventScript_AidePartyFull::
	msgbox VioletPokecenter1F_AideFull, MSGBOX_DEFAULT
	release
	end

VioletPokecenter1F_Text_ReceivedEgg:
	.string "{PLAYER} received the EGG!$"

@ Project Ditto: NEW LINE for Sasha's review
VioletPokecenter1F_Text_AideGiveEgg:
	.string "You've raised EGGS before, I'm sure.\n"
	.string "Keep it with lively POKéMON.\p"
	.string "{PLAYER}, you're the only person we can\n"
	.string "rely on.\p"
	.string "Please show PROF.ELM what hatches\n"
	.string "from it!$"

VioletPokecenter1F_AideFavor:
	.string "{PLAYER}, long time, no see.\p"
	.string "PROF.ELM asked me to find you.\p"
	.string "He has another favor to ask.\p"
	.string "Would you take the POKéMON EGG?$"

VioletPokecenter1F_AideAskEgg:
	.string "{PLAYER}, will you take the EGG?$"

VioletPokecenter1F_AideRefuse:
	.string "B-but… PROF.ELM asked for you…$"

VioletPokecenter1F_AideFull:
	.string "Oh, no. You can't carry any more POKéMON\n"
	.string "with you.\p"
	.string "I'll wait here while you make room for\n"
	.string "the EGG.$"

@ Project Ditto: NEW LINE for Sasha's review
VioletPokecenter1F_GameboyKidScript::
	msgbox VioletPokecenter1F_Text_Bill, MSGBOX_NPC
	end

VioletPokecenter1F_Text_Bill:
	.string "A guy named BILL made the POKéMON PC\n"
	.string "storage system.\p"
	.string "What, you've met him? No way!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal's is about RED, three years ago)
VioletPokecenter1F_GentlemanScript::
	msgbox VioletPokecenter1F_Text_Silph, MSGBOX_NPC
	end

VioletPokecenter1F_Text_Silph:
	.string "Not long ago, TEAM ROCKET was up to\n"
	.string "no good over in KANTO.\p"
	.string "Then some young trainer broke them up\n"
	.string "at SILPH CO.\p"
	.string "…Say, you're about that age.$"

@ Project Ditto: NEW LINE for Sasha's review (no obedience lesson for a trainer with twelve badges)
VioletPokecenter1F_YoungsterText:
	.string "I traded for a really strong POKéMON.\n"
	.string "It naps when I tell it to fight!\p"
	.string "I suppose it wants to see more BADGES\n"
	.string "than I have.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletPokecenter1F, translated by tools/ditto/import_crystal_events.py.

VioletPokecenter1F_VioletPokecenterNurse::
	setvar VAR_0x800B, LOCALID_VIOLET_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

VioletPokecenter1F_YoungsterScript::
	msgbox VioletPokecenter1F_YoungsterText, MSGBOX_NPC
	end
@ END ditto:import_crystal_events
