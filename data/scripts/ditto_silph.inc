@ Project Ditto: Silph Co. card-key doors, hand-ported from FireRed's data/scripts/silphco_doors.inc.
@ Generated once from FireRed's source by a throwaway script; hand-edit freely. FireRed's maps hold the
@ doors open, so each floor closes the doors that are not yet unlocked when it loads. Metatile ids are
@ FireRed's (the imported layouts use the same numbering).

SilphCo_EventScript_Close2F1::
	setmetatile 5, 8, 0x3B0, 1
	setmetatile 6, 8, 0x3B1, 1
	setmetatile 5, 9, 0x3B8, 1
	setmetatile 6, 9, 0x3B9, 1
	setmetatile 6, 10, 0x335, 0
	return

SilphCo_EventScript_Open2F1::
	setmetatile 5, 8, 0x335, 0
	setmetatile 6, 8, 0x334, 0
	setmetatile 5, 9, 0x335, 0
	setmetatile 6, 9, 0x334, 0
	setmetatile 6, 10, 0x334, 0
	return

SilphCo_EventScript_Close2F2::
	setmetatile 5, 15, 0x3B0, 1
	setmetatile 6, 15, 0x3B1, 1
	setmetatile 5, 16, 0x3B8, 1
	setmetatile 6, 16, 0x3B9, 1
	setmetatile 6, 17, 0x335, 0
	return

SilphCo_EventScript_Open2F2::
	setmetatile 5, 15, 0x335, 0
	setmetatile 6, 15, 0x334, 0
	setmetatile 5, 16, 0x335, 0
	setmetatile 6, 16, 0x334, 0
	setmetatile 6, 17, 0x334, 0
	return

SilphCo_EventScript_Close3F1::
	setmetatile 9, 11, 0x3C0, 1
	setmetatile 10, 11, 0x3C1, 1
	setmetatile 9, 12, 0x3C2, 1
	setmetatile 10, 12, 0x3C3, 1
	setmetatile 9, 13, 0x3C4, 1
	setmetatile 10, 13, 0x3C5, 1
	return

SilphCo_EventScript_Open3F1::
	setmetatile 9, 11, 0x347, 1
	setmetatile 10, 11, 0x346, 1
	setmetatile 9, 12, 0x335, 0
	setmetatile 10, 12, 0x335, 0
	setmetatile 9, 13, 0x339, 0
	setmetatile 10, 13, 0x33A, 0
	return

SilphCo_EventScript_Close3F2::
	setmetatile 20, 11, 0x3C0, 1
	setmetatile 21, 11, 0x3C1, 1
	setmetatile 20, 12, 0x3C2, 1
	setmetatile 21, 12, 0x3C3, 1
	setmetatile 20, 13, 0x3C4, 1
	setmetatile 21, 13, 0x3C5, 1
	return

SilphCo_EventScript_Open3F2::
	setmetatile 20, 11, 0x347, 1
	setmetatile 21, 11, 0x346, 1
	setmetatile 20, 12, 0x335, 0
	setmetatile 21, 12, 0x335, 0
	setmetatile 20, 13, 0x339, 0
	setmetatile 21, 13, 0x33A, 0
	return

SilphCo_EventScript_Close4F1::
	setmetatile 3, 16, 0x3B0, 1
	setmetatile 4, 16, 0x3B1, 1
	setmetatile 3, 17, 0x3B8, 1
	setmetatile 4, 17, 0x3B9, 1
	setmetatile 4, 18, 0x335, 0
	return

SilphCo_EventScript_Open4F1::
	setmetatile 3, 16, 0x335, 0
	setmetatile 4, 16, 0x334, 0
	setmetatile 3, 17, 0x335, 0
	setmetatile 4, 17, 0x334, 0
	setmetatile 4, 18, 0x334, 0
	return

SilphCo_EventScript_Close4F2::
	setmetatile 14, 11, 0x3B0, 1
	setmetatile 15, 11, 0x3B1, 1
	setmetatile 14, 12, 0x3B8, 1
	setmetatile 15, 12, 0x3B9, 1
	setmetatile 15, 13, 0x335, 0
	return

SilphCo_EventScript_Open4F2::
	setmetatile 14, 11, 0x335, 0
	setmetatile 15, 11, 0x334, 0
	setmetatile 14, 12, 0x335, 0
	setmetatile 15, 12, 0x334, 0
	setmetatile 15, 13, 0x334, 0
	return

SilphCo_EventScript_Close5F1::
	setmetatile 7, 8, 0x3C0, 1
	setmetatile 8, 8, 0x3C1, 1
	setmetatile 7, 9, 0x3C2, 1
	setmetatile 8, 9, 0x3C3, 1
	setmetatile 7, 10, 0x3C4, 1
	setmetatile 8, 10, 0x3C5, 1
	return

SilphCo_EventScript_Open5F1::
	setmetatile 7, 8, 0x347, 1
	setmetatile 8, 8, 0x346, 1
	setmetatile 7, 9, 0x335, 0
	setmetatile 8, 9, 0x335, 0
	setmetatile 7, 10, 0x339, 0
	setmetatile 8, 10, 0x33A, 0
	return

SilphCo_EventScript_Close5F2::
	setmetatile 7, 17, 0x3C0, 1
	setmetatile 8, 17, 0x3C1, 1
	setmetatile 7, 18, 0x3C2, 1
	setmetatile 8, 18, 0x3C3, 1
	setmetatile 7, 19, 0x3C4, 1
	setmetatile 8, 19, 0x3C5, 1
	return

SilphCo_EventScript_Open5F2::
	setmetatile 7, 17, 0x347, 1
	setmetatile 8, 17, 0x346, 1
	setmetatile 7, 18, 0x335, 0
	setmetatile 8, 18, 0x335, 0
	setmetatile 7, 19, 0x339, 0
	setmetatile 8, 19, 0x33A, 0
	return

SilphCo_EventScript_Close5F3::
	setmetatile 18, 12, 0x3C0, 1
	setmetatile 19, 12, 0x3C1, 1
	setmetatile 18, 13, 0x3C2, 1
	setmetatile 19, 13, 0x3C3, 1
	setmetatile 18, 14, 0x3C4, 1
	setmetatile 19, 14, 0x3C5, 1
	return

SilphCo_EventScript_Open5F3::
	setmetatile 18, 12, 0x347, 1
	setmetatile 19, 12, 0x346, 1
	setmetatile 18, 13, 0x335, 0
	setmetatile 19, 13, 0x335, 0
	setmetatile 18, 14, 0x339, 0
	setmetatile 19, 14, 0x33A, 0
	return

SilphCo_EventScript_Close6F::
	setmetatile 5, 14, 0x3C0, 1
	setmetatile 6, 14, 0x3C1, 1
	setmetatile 5, 15, 0x3C2, 1
	setmetatile 6, 15, 0x3C3, 1
	setmetatile 5, 16, 0x3C4, 1
	setmetatile 6, 16, 0x3C5, 1
	return

SilphCo_EventScript_Open6F::
	setmetatile 5, 14, 0x347, 1
	setmetatile 6, 14, 0x346, 1
	setmetatile 5, 15, 0x335, 0
	setmetatile 6, 15, 0x335, 0
	setmetatile 5, 16, 0x339, 0
	setmetatile 6, 16, 0x33A, 0
	return

SilphCo_EventScript_Close7F1::
	setmetatile 11, 8, 0x3B0, 1
	setmetatile 12, 8, 0x3B1, 1
	setmetatile 11, 9, 0x3B8, 1
	setmetatile 12, 9, 0x3B9, 1
	setmetatile 12, 10, 0x335, 0
	return

SilphCo_EventScript_Open7F1::
	setmetatile 11, 8, 0x335, 0
	setmetatile 12, 8, 0x334, 0
	setmetatile 11, 9, 0x335, 0
	setmetatile 12, 9, 0x334, 0
	setmetatile 12, 10, 0x334, 0
	return

SilphCo_EventScript_Close7F2::
	setmetatile 24, 7, 0x3B0, 1
	setmetatile 25, 7, 0x3B1, 1
	setmetatile 24, 8, 0x3B8, 1
	setmetatile 25, 8, 0x3B9, 1
	setmetatile 25, 9, 0x335, 0
	return

SilphCo_EventScript_Open7F2::
	setmetatile 24, 7, 0x335, 0
	setmetatile 25, 7, 0x334, 0
	setmetatile 24, 8, 0x335, 0
	setmetatile 25, 8, 0x334, 0
	setmetatile 25, 9, 0x334, 0
	return

SilphCo_EventScript_Close7F3::
	setmetatile 25, 13, 0x3B0, 1
	setmetatile 26, 13, 0x3B1, 1
	setmetatile 25, 14, 0x3B8, 1
	setmetatile 26, 14, 0x3B9, 1
	setmetatile 26, 15, 0x335, 0
	return

SilphCo_EventScript_Open7F3::
	setmetatile 25, 13, 0x335, 0
	setmetatile 26, 13, 0x334, 0
	setmetatile 25, 14, 0x335, 0
	setmetatile 26, 14, 0x334, 0
	setmetatile 26, 15, 0x334, 0
	return

SilphCo_EventScript_Close8F::
	setmetatile 5, 9, 0x3C0, 1
	setmetatile 6, 9, 0x3C1, 1
	setmetatile 5, 10, 0x3C2, 1
	setmetatile 6, 10, 0x3C3, 1
	setmetatile 5, 11, 0x3C4, 1
	setmetatile 6, 11, 0x3C5, 1
	return

SilphCo_EventScript_Open8F::
	setmetatile 5, 9, 0x347, 1
	setmetatile 6, 9, 0x346, 1
	setmetatile 5, 10, 0x335, 0
	setmetatile 6, 10, 0x335, 0
	setmetatile 5, 11, 0x339, 0
	setmetatile 6, 11, 0x33A, 0
	return

SilphCo_EventScript_Close9F1::
	setmetatile 2, 9, 0x3C0, 1
	setmetatile 3, 9, 0x3C1, 1
	setmetatile 2, 10, 0x3C2, 1
	setmetatile 3, 10, 0x3C3, 1
	setmetatile 2, 11, 0x3C4, 1
	setmetatile 3, 11, 0x3C5, 1
	return

SilphCo_EventScript_Open9F1::
	setmetatile 2, 9, 0x347, 1
	setmetatile 3, 9, 0x346, 1
	setmetatile 2, 10, 0x335, 0
	setmetatile 3, 10, 0x335, 0
	setmetatile 2, 11, 0x339, 0
	setmetatile 3, 11, 0x33A, 0
	return

SilphCo_EventScript_Close9F2::
	setmetatile 12, 15, 0x3C0, 1
	setmetatile 13, 15, 0x3C1, 1
	setmetatile 12, 16, 0x3C2, 1
	setmetatile 13, 16, 0x3C3, 1
	setmetatile 12, 17, 0x3C4, 1
	setmetatile 13, 17, 0x3C5, 1
	return

SilphCo_EventScript_Open9F2::
	setmetatile 12, 15, 0x347, 1
	setmetatile 13, 15, 0x346, 1
	setmetatile 12, 16, 0x335, 0
	setmetatile 13, 16, 0x335, 0
	setmetatile 12, 17, 0x339, 0
	setmetatile 13, 17, 0x33A, 0
	return

SilphCo_EventScript_Close9F3::
	setmetatile 21, 6, 0x3B0, 1
	setmetatile 22, 6, 0x3B1, 1
	setmetatile 21, 7, 0x3B8, 1
	setmetatile 22, 7, 0x3B9, 1
	setmetatile 22, 8, 0x335, 0
	return

SilphCo_EventScript_Open9F3::
	setmetatile 21, 6, 0x335, 0
	setmetatile 22, 6, 0x334, 0
	setmetatile 21, 7, 0x335, 0
	setmetatile 22, 7, 0x334, 0
	setmetatile 22, 8, 0x334, 0
	return

SilphCo_EventScript_Close9F4::
	setmetatile 21, 12, 0x3B0, 1
	setmetatile 22, 12, 0x3B1, 1
	setmetatile 21, 13, 0x3B8, 1
	setmetatile 22, 13, 0x3B9, 1
	setmetatile 22, 14, 0x335, 0
	return

SilphCo_EventScript_Open9F4::
	setmetatile 21, 12, 0x335, 0
	setmetatile 22, 12, 0x334, 0
	setmetatile 21, 13, 0x335, 0
	setmetatile 22, 13, 0x334, 0
	setmetatile 22, 14, 0x334, 0
	return

SilphCo_EventScript_Close10F::
	setmetatile 12, 11, 0x3B0, 1
	setmetatile 13, 11, 0x3B1, 1
	setmetatile 12, 12, 0x3B8, 1
	setmetatile 13, 12, 0x3B9, 1
	setmetatile 13, 13, 0x335, 0
	return

SilphCo_EventScript_Open10F::
	setmetatile 12, 11, 0x335, 0
	setmetatile 13, 11, 0x334, 0
	setmetatile 12, 12, 0x335, 0
	setmetatile 13, 12, 0x334, 0
	setmetatile 13, 13, 0x334, 0
	return

SilphCo_EventScript_Close11F::
	setmetatile 5, 16, 0x3B0, 1
	setmetatile 6, 16, 0x3B1, 1
	setmetatile 5, 17, 0x3B8, 1
	setmetatile 6, 17, 0x3B9, 1
	setmetatile 6, 18, 0x335, 0
	return

SilphCo_EventScript_Open11F::
	setmetatile 5, 16, 0x335, 0
	setmetatile 6, 16, 0x334, 0
	setmetatile 5, 17, 0x335, 0
	setmetatile 6, 17, 0x334, 0
	setmetatile 6, 18, 0x334, 0
	return

SilphCo_EventScript_NeedCardKey::
	msgbox SilphCo_Text_ItNeedsCardKey, MSGBOX_DEFAULT
	releaseall
	end

SilphCo_EventScript_DoorAlreadyOpen::
	msgbox SilphCo_Text_TheDoorIsOpen, MSGBOX_DEFAULT
	releaseall
	end

@ The CARD KEY is FireRed's FLAG_HIDE_SILPH_CO_5F_CARD_KEY: the item ball on 5F picked up.
SilphCo_EventScript_CardKeyOpensDoor::
	playfanfare MUS_LEVEL_UP
	msgbox SilphCo_Text_CardKeyOpenedDoor, MSGBOX_DEFAULT
	waitfanfare
	return

SilphCo_EventScript_DoorOpened::
	waitse
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

SilphCo_Text_CardKeyOpenedDoor:
	.string "Bingo!\n"
	.string "The CARD KEY opened the door!$"

SilphCo_Text_ItNeedsCardKey:
	.string "No!\n"
	.string "It needs a CARD KEY!$"

SilphCo_Text_TheDoorIsOpen:
	.string "The door is open…$"
