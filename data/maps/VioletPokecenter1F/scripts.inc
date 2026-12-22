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
	playse SE_EXIT
	removeobject LOCALID_VIOLET_POKECENTER_1F_ELMS_AIDE
	setflag FLAG_JOHTO_HIDE_ELMS_AIDE_IN_VIOLET_POKEMON_CENTER
	release
	end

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

VioletPokecenter1F_Text_AideGiveEgg:
	.string "A POKéMON will not hatch until it grows\n"
	.string "in the EGG.\p"
	.string "It also has to be with other active\n"
	.string "POKéMON to hatch.\p"
	.string "{PLAYER}, you're the only person we can\n"
	.string "rely on.\p"
	.string "Please bring that EGG to PROF. ELM\n"
	.string "once it hatches!$"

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

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletPokecenter1F, translated by tools/ditto/import_crystal_events.py.

VioletPokecenter1F_VioletPokecenterNurse::
	setvar VAR_0x800B, LOCALID_VIOLET_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

VioletPokecenter1F_GameboyKidScript::
	msgbox VioletPokecenter1F_GameboyKidText, MSGBOX_NPC
	end

VioletPokecenter1F_GentlemanScript::
	msgbox VioletPokecenter1F_GentlemanText, MSGBOX_NPC
	end

VioletPokecenter1F_YoungsterScript::
	msgbox VioletPokecenter1F_YoungsterText, MSGBOX_NPC
	end

VioletPokecenter1F_GameboyKidText:
	.string "A guy named BILL made the POKéMON PC\n"
	.string "storage system.$"

VioletPokecenter1F_GentlemanText:
	.string "It was around three years ago.\p"
	.string "TEAM ROCKET was up to no good with\n"
	.string "POKéMON.\p"
	.string "But justice prevailed--a young kid\n"
	.string "broke 'em up.$"

VioletPokecenter1F_YoungsterText:
	.string "POKéMON are smart. They won't obey a\n"
	.string "trainer they don't respect.\p"
	.string "Without the right GYM BADGES, they will\n"
	.string "just do as they please.$"
@ END ditto:import_crystal_events
