@ Project Ditto: MOONLIGHT's spots, the three glimpses of Mew, and the way to FARAWAY ISLAND.
@ The spots are listed in src/data/ditto_moonlight_spots.h.

@ A marker: the player faces it and presses A.
DittoMoonlight_EventScript_Spot::
	lockall
	special DittoFindMoonlightSpot
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, DittoMoonlight_EventScript_Day
	checkpartymove MOVE_MOONLIGHT
	goto_if_eq VAR_RESULT, PARTY_SIZE, DittoMoonlight_EventScript_NoMon
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	msgbox DittoMoonlight_Text_WantTo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoMoonlight_EventScript_End
	msgbox DittoMoonlight_Text_Used, MSGBOX_DEFAULT
	closemessage
	special DittoStartFieldMoveShowMon
	waitstate
	playse SE_M_MOONLIGHT
	delay 60
	goto_if_eq VAR_0x8008, ITEM_NONE, DittoMoonlight_EventScript_Mirage
	msgbox DittoMoonlight_Text_Revealed, MSGBOX_DEFAULT
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	removeobject VAR_LAST_TALKED
	releaseall
	end

DittoMoonlight_EventScript_Day::
	msgbox DittoMoonlight_Text_Day, MSGBOX_DEFAULT
	goto DittoMoonlight_EventScript_End

DittoMoonlight_EventScript_NoMon::
	msgbox DittoMoonlight_Text_NoMon, MSGBOX_DEFAULT
DittoMoonlight_EventScript_End::
	releaseall
	end

DittoMoonlight_EventScript_Mirage::
	goto_if_set FLAG_DITTO_MIRAGE_SOLID, DittoMoonlight_EventScript_MirageThere
	goto_if_unset FLAG_DITTO_MEW_SEEN_KANTO, DittoMoonlight_EventScript_MirageSlips
	goto_if_unset FLAG_DITTO_MEW_SEEN_JOHTO, DittoMoonlight_EventScript_MirageSlips
	goto_if_unset FLAG_DITTO_MEW_SEEN_HOENN, DittoMoonlight_EventScript_MirageSlips
	msgbox DittoMoonlight_Text_MirageRises, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_WHITE
	setflag FLAG_DITTO_MIRAGE_SOLID
	playse SE_M_MOONLIGHT
	delay 30
	@ Reloading the route puts the island in place.
	warp MAP_ROUTE130, 60, 19
	waitstate
	releaseall
	end

DittoMoonlight_EventScript_MirageThere::
	msgbox DittoMoonlight_Text_MirageThere, MSGBOX_DEFAULT
	goto DittoMoonlight_EventScript_End

DittoMoonlight_EventScript_MirageSlips::
	msgbox DittoMoonlight_Text_MirageSlips, MSGBOX_DEFAULT
	goto DittoMoonlight_EventScript_End

@ A glimpse: Mew appears three tiles ahead of the player (VAR_0x8004, 0x8005 = where), then is gone.
DittoMew_EventScript_Glimpse::
	setobjectxyperm VAR_0x8006, VAR_0x8004, VAR_0x8005
	clearflag FLAG_DITTO_HIDE_MEW_GLIMPSE
	addobject VAR_0x8006
	playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 40
	applymovement VAR_0x8006, DittoMew_Movement_Flee
	waitmovement 0
	waitmoncry
	removeobject VAR_0x8006
	setflag FLAG_DITTO_HIDE_MEW_GLIMPSE
	return

DittoMew_Movement_Flee:
	walk_in_place_faster_down
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	set_invisible
	step_end

@ Mirage Island's far side. The island seen from afar is FARAWAY ISLAND.
DittoMew_EventScript_AskFaraway::
	lockall
	msgbox DittoMew_Text_AskFaraway, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoMew_EventScript_StayOnMirage
	closemessage
	warp MAP_FARAWAY_ISLAND_ENTRANCE, 13, 37
	waitstate
	releaseall
	end

DittoMew_EventScript_StayOnMirage::
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, DittoMew_Movement_StepDown
	waitmovement 0
	releaseall
	end

DittoMew_EventScript_AskLeaveFaraway::
	lockall
	msgbox DittoMew_Text_AskReturn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoMew_EventScript_StayOnFaraway
	closemessage
	warp MAP_ROUTE130, 42, 4
	waitstate
	releaseall
	end

DittoMew_EventScript_StayOnFaraway::
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, DittoMew_Movement_StepUp
	waitmovement 0
	releaseall
	end

@ Project Ditto: NEW LINE for Sasha's review (all of the lines below)
DittoMoonlight_Text_Day:
	.string "A pale stone rests here.\n"
	.string "It seems to be waiting for night…$"

DittoMoonlight_Text_NoMon:
	.string "The pale stone glimmers faintly.\n"
	.string "A POKéMON's MOONLIGHT may wake it…$"

DittoMoonlight_Text_WantTo:
	.string "The pale stone glimmers faintly.\n"
	.string "Would you like to use MOONLIGHT?$"

DittoMoonlight_Text_Used:
	.string "{STR_VAR_1} used MOONLIGHT!$"

DittoMoonlight_Text_Revealed:
	.string "Something shone in the moonlight!$"

DittoMoonlight_Text_MirageSlips:
	.string "The light ripples across the sea…\p"
	.string "For a moment, something seemed to\n"
	.string "be out there. Then it slipped away.$"

DittoMoonlight_Text_MirageRises:
	.string "The light ripples across the sea…\p"
	.string "An island is rising out of the haze!$"

DittoMoonlight_Text_MirageThere:
	.string "The island stands clear in the\n"
	.string "moonlight.$"

DittoMew_Text_AskFaraway:
	.string "Beyond the haze, another shore\n"
	.string "can be seen.\p"
	.string "Set out for it?$"

DittoMew_Text_AskReturn:
	.string "The haze hangs over the water.\n"
	.string "Go back the way you came?$"

DittoMew_EventScript_NoGlimpse::
	setvar VAR_TEMP_D, 1
	releaseall
	end

DittoMew_Movement_StepUp:
	walk_up
	step_end

DittoMew_Movement_StepDown:
	walk_down
	step_end
