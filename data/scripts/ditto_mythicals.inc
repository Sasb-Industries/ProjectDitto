@ Project Ditto: the second Lati and Deoxys (docs/ditto/route.md "Legendaries and mythicals").

@ The second Lati: with the caught roamer in the party, this sign on Route 115's beach flies the player to
@ Southern Island. The sailor there takes the player back to Lilycove (Emerald's own).
@ Project Ditto: NEW LINE for Sasha's review (every text below that starts with DittoLati).
Route115_EventScript_SouthernLookout::
	lockall
	specialvar VAR_RESULT, DittoCaughtRoamerLatiInParty
	goto_if_eq VAR_RESULT, FALSE, DittoLati_Sign
	msgbox DittoLati_Text_Gazing, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoLati_Stay
	specialvar VAR_RESULT, DittoCaughtRoamerLatiInParty
	closemessage
	setflag FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
	playse SE_M_FLY
	fadescreen FADE_TO_BLACK
	delay 30
	warpsilent MAP_SOUTHERN_ISLAND_EXTERIOR, 13, 22
	waitstate
	releaseall
	end

DittoLati_Sign::
	msgbox DittoLati_Text_Sign, MSGBOX_DEFAULT
DittoLati_Stay::
	releaseall
	end

DittoLati_Text_Sign:
	.string "SOUTHERN LOOKOUT\n"
	.string "Far to the south lies an island\l"
	.string "that no ship is scheduled to visit.$"

DittoLati_Text_Gazing:
	.string "{STR_VAR_1} is gazing out to sea,\n"
	.string "as if something out there is calling.\p"
	.string "Let {STR_VAR_1} fly you there?$"

@ Deoxys: once Team Magma has been driven out, the Space Center picks up a signal.
@ Project Ditto: NEW LINE for Sasha's review (all DittoDeoxys texts).
DittoDeoxys_EventScript_Signal::
	msgbox DittoDeoxys_Text_Signal, MSGBOX_DEFAULT
	setflag FLAG_DITTO_DEOXYS_SIGNAL
	release
	end

DittoDeoxys_Text_Signal:
	.string "Something strange! Our dishes are\n"
	.string "picking up a signal from the sea.\p"
	.string "It comes from far in the SEVII\n"
	.string "ISLANDS, past SEVEN ISLAND's north…\p"
	.string "East of the TRAINER TOWER, where\n"
	.string "the currents run wild.$"
