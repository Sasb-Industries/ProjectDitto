@ Project Ditto placeholder: the railway loop joining Goldenrod (Johto), Saffron
@ (Kanto) and Mauville (Hoenn). FLAG_DITTO_RAILWAY_OPEN is set by Route 135's map
@ script when the player walks back into Hoenn after the eighth Johto badge and the
@ Indigo league, so the line never shortens the story before the last leg. After that every ride is free.
@ Each station's attendant stands north of the arrival tile, and the player is
@ turned to face south before the warp so they arrive facing away from them.
@ Real station art, a train cutscene and a rail map come later.

DittoRailway_EventScript_GoldenrodAttendant::
	lock
	faceplayer
	msgbox DittoRailway_Text_WelcomeGoldenrod, MSGBOX_DEFAULT
	goto_if_unset FLAG_DITTO_RAILWAY_OPEN, DittoRailway_EventScript_NotRunning
	call_if_unset FLAG_DITTO_SAID_RAILWAY, DittoRailway_EventScript_Announce
	message DittoRailway_Text_WhereTo
	waitmessage
	multichoice 20, 6, MULTI_DITTO_RAILWAY_FROM_GOLDENROD, FALSE
	switch VAR_RESULT
	case 0, DittoRailway_EventScript_RideToSaffron
	case 1, DittoRailway_EventScript_RideToMauville
	goto DittoRailway_EventScript_Cancel
	end

DittoRailway_EventScript_SaffronAttendant::
	lock
	faceplayer
	msgbox DittoRailway_Text_WelcomeSaffron, MSGBOX_DEFAULT
	goto_if_unset FLAG_DITTO_RAILWAY_OPEN, DittoRailway_EventScript_NotRunning
	call_if_unset FLAG_DITTO_SAID_RAILWAY, DittoRailway_EventScript_Announce
	message DittoRailway_Text_WhereTo
	waitmessage
	multichoice 20, 6, MULTI_DITTO_RAILWAY_FROM_SAFFRON, FALSE
	switch VAR_RESULT
	case 0, DittoRailway_EventScript_RideToGoldenrod
	case 1, DittoRailway_EventScript_RideToMauville
	goto DittoRailway_EventScript_Cancel
	end

DittoRailway_EventScript_MauvilleAttendant::
	lock
	faceplayer
	msgbox DittoRailway_Text_WelcomeMauville, MSGBOX_DEFAULT
	goto_if_unset FLAG_DITTO_RAILWAY_OPEN, DittoRailway_EventScript_NotRunning
	call_if_unset FLAG_DITTO_SAID_RAILWAY, DittoRailway_EventScript_AnnounceMauville
	message DittoRailway_Text_WhereTo
	waitmessage
	multichoice 20, 6, MULTI_DITTO_RAILWAY_FROM_MAUVILLE, FALSE
	switch VAR_RESULT
	case 0, DittoRailway_EventScript_RideToGoldenrod
	case 1, DittoRailway_EventScript_RideToSaffron
	goto DittoRailway_EventScript_Cancel
	end

@ Project Ditto: story thread, the first talk after the line opens (said once, any station)
DittoRailway_EventScript_Announce::
	setflag FLAG_DITTO_SAID_RAILWAY
	msgbox DittoRailway_Text_Running, MSGBOX_DEFAULT
	return

DittoRailway_EventScript_AnnounceMauville::
	setflag FLAG_DITTO_SAID_RAILWAY
	msgbox DittoRailway_Text_RunningFromHoenn, MSGBOX_DEFAULT
	return

DittoRailway_EventScript_NotRunning::
	msgbox DittoRailway_Text_NotRunning, MSGBOX_DEFAULT
	release
	end

DittoRailway_EventScript_Cancel::
	msgbox DittoRailway_Text_ComeAgain, MSGBOX_DEFAULT
	release
	end

DittoRailway_EventScript_RideToGoldenrod::
	msgbox DittoRailway_Text_BoardGoldenrod, MSGBOX_DEFAULT
	call DittoRailway_EventScript_Depart
	warp MAP_GOLDENROD_MAGNET_TRAIN_STATION, 9, 11
	waitstate
	release
	end

DittoRailway_EventScript_RideToSaffron::
	msgbox DittoRailway_Text_BoardSaffron, MSGBOX_DEFAULT
	call DittoRailway_EventScript_Depart
	warp MAP_SAFFRON_CITY_RAILWAY_STATION, 4, 4
	waitstate
	release
	end

DittoRailway_EventScript_RideToMauville::
	msgbox DittoRailway_Text_BoardMauville, MSGBOX_DEFAULT
	call DittoRailway_EventScript_Depart
	warp MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4
	waitstate
	release
	end

@ The warp's own fade to black follows this; the facing set here carries through it.
@ SE_TRUCK_MOVE loops forever, so never waitse on it: SE_TRUCK_STOP plays on the
@ same music player at the same priority and replaces it.
DittoRailway_EventScript_Depart::
	closemessage
	turnobject OBJ_EVENT_ID_PLAYER, DIR_SOUTH
	playse SE_TRUCK_MOVE
	delay 60
	playse SE_TRUCK_STOP
	waitse
	return

DittoRailway_Text_WelcomeGoldenrod:
	.string "Welcome to GOLDENROD STATION.$"

DittoRailway_Text_WelcomeSaffron:
	.string "Welcome to SAFFRON STATION.$"

DittoRailway_Text_WelcomeMauville:
	.string "Welcome to MAUVILLE STATION.$"

DittoRailway_Text_NotRunning:
	.string "The line isn't running yet.\n"
	.string "Track work across the regions\p"
	.string "is still under way.$"

DittoRailway_Text_WhereTo:
	.string "Rides are free. Where to?$"

DittoRailway_Text_ComeAgain:
	.string "Please come again.$"

DittoRailway_Text_BoardGoldenrod:
	.string "Next stop, GOLDENROD.\n"
	.string "All aboard!$"

DittoRailway_Text_BoardSaffron:
	.string "Next stop, SAFFRON.\n"
	.string "All aboard!$"

DittoRailway_Text_BoardMauville:
	.string "Next stop, MAUVILLE.\n"
	.string "All aboard!$"

@ Project Ditto: story thread
DittoRailway_Text_Running:
	.string "The line to HOENN is running again!\p"
	.string "GOLDENROD, SAFFRON and MAUVILLE, all in\n"
	.string "a loop.$"

@ Project Ditto: story thread
DittoRailway_Text_RunningFromHoenn:
	.string "The line is running again! GOLDENROD,\n"
	.string "SAFFRON and MAUVILLE, all in a loop.$"
