@ Project Ditto: Crystal's Ice Path boulder puzzle. The four Strength boulders fall through
@ their own holes (src/ditto_boulders.c) and land on B2F, where they stop the slide on the ice.
IcePathB1F_Boulder::
	goto EventScript_StrengthBoulder

@ Also run for Blackthorn Gym's boulders.
DittoJohto_EventScript_BoulderFell::
	lockall
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	playse SE_M_STRENGTH
	special ShakeCamera
	waitstate
	msgbox DittoJohto_Text_BoulderFell, MSGBOX_DEFAULT
	releaseall
	end

DittoJohto_Text_BoulderFell:
	.string "The boulder fell through.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for IcePathB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_CMDQUEUE, IcePathB1FSetUpStoneTableCallback

IcePathB1F_MapScripts::
	.byte 0

IcePathB1F_Iron::
	finditem ITEM_IRON
	end
@ END ditto:import_crystal_events
