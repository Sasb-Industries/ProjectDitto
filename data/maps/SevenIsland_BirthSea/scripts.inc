SevenIsland_BirthSea_MapScripts::
	.byte 0

@ Project Ditto: until Mossdeep's Space Center has read the signal, the swell turns the player back.
@ Project Ditto: NEW LINE for Sasha's review.
SevenIsland_BirthSea_EventScript_Swell::
	goto_if_set FLAG_DITTO_DEOXYS_SIGNAL, SevenIsland_BirthSea_EventScript_Pass
	lockall
	msgbox SevenIsland_BirthSea_Text_Swell, MSGBOX_DEFAULT
	applywaitmovement LOCALID_PLAYER, SevenIsland_BirthSea_Movement_Back
	releaseall
	end

SevenIsland_BirthSea_EventScript_Pass::
	lockall
	releaseall
	end

SevenIsland_BirthSea_Movement_Back:
	walk_left
	step_end

@ The end of the maze: the current puts the player ashore on Birth Island's dock.
@ Project Ditto: NEW LINE for Sasha's review.
SevenIsland_BirthSea_EventScript_Ashore::
	lockall
	msgbox SevenIsland_BirthSea_Text_Ashore, MSGBOX_DEFAULT
	closemessage
	warp MAP_KANTO_BIRTH_ISLAND_EXTERIOR, 15, 23
	waitstate
	releaseall
	end

SevenIsland_BirthSea_Text_Swell:
	.string "A heavy swell pushes you back.\n"
	.string "The sea beyond is uncharted.$"

SevenIsland_BirthSea_Text_Ashore:
	.string "The current carries you toward\n"
	.string "a lonely island!$"
