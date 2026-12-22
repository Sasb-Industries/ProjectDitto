@ Project Ditto: FireRed's e-Reader visiting trainer was cut with the e-Reader; the old woman says what
@ FireRed says when nobody is visiting.
SevenIsland_House_Room1_EventScript_OldWoman::
	msgbox SevenIsland_House_Room1_Text_OnlyEnjoymentWatchingBattles, MSGBOX_NPC
	end

SevenIsland_House_Room1_Text_OnlyEnjoymentWatchingBattles:
    .string "I may not look like much now,\n"
    .string "but when I was younger…\p"
    .string "I flew everywhere, challenging\n"
    .string "TRAINERS wherever I found them.\p"
    .string "Now, my only source of enjoyment\n"
    .string "is reminiscing about the past while\l"
    .string "watching battles.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_House_Room1, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SevenIsland_House_Room1_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE SevenIsland_House_Room1_OnFrame

SevenIsland_House_Room1_MapScripts::
	.byte 0

SevenIsland_House_Room1_EventScript_Box::
	msgbox SevenIsland_House_Room1_Text_SlightBreezeAroundBox, MSGBOX_SIGN
	end

SevenIsland_House_Room1_Text_SlightBreezeAroundBox:
	.string "There is a slight breeze blowing\n"
	.string "around the box.$"
@ END ditto:import_frlg_events
