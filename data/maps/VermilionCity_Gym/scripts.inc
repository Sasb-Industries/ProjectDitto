
@ Project Ditto placeholder: LT. SURGE hands over the badge with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
@ Stands south of the electric barrier at (5, 8): the barrier tiles are closed in the imported
@ layout and the trash-can switch puzzle is not scripted, so FireRed's spot (5, 2) is unreachable.
VermilionCity_Gym_EventScript_LtSurge::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_3_GET, VermilionCity_Gym_EventScript_LtSurge_HaveBadge
	msgbox VermilionCity_Gym_Text_LtSurge_Placeholder, MSGBOX_DEFAULT
	message VermilionCity_Gym_Text_LtSurge_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_KANTO_3_GET
	waitbuttonpress
	release
	end

VermilionCity_Gym_EventScript_LtSurge_HaveBadge::
	msgbox VermilionCity_Gym_Text_LtSurge_HaveBadge, MSGBOX_DEFAULT
	release
	end

VermilionCity_Gym_Text_LtSurge_Placeholder:
	.string "LT. SURGE: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the THUNDERBADGE.$"

VermilionCity_Gym_Text_LtSurge_ReceivedBadge:
	.string "{PLAYER} received the THUNDERBADGE\n"
	.string "from LT. SURGE.$"

VermilionCity_Gym_Text_LtSurge_HaveBadge:
	.string "LT. SURGE: You already have the\n"
	.string "THUNDERBADGE.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VermilionCity_Gym, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD VermilionCity_Gym_OnLoad; MAP_SCRIPT_ON_TRANSITION VermilionCity_Gym_OnTransition

VermilionCity_Gym_MapScripts::
	.byte 0

VermilionCity_Gym_EventScript_Baily::
	trainerbattle_single TRAINER_KANTO_ENGINEER_BAILY, VermilionCity_Gym_Text_BailyIntro, VermilionCity_Gym_Text_BailyDefeat
	msgbox VermilionCity_Gym_Text_BailyPostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_EventScript_Dwayne::
	trainerbattle_single TRAINER_KANTO_SAILOR_DWAYNE, VermilionCity_Gym_Text_DwayneIntro, VermilionCity_Gym_Text_DwayneDefeat
	msgbox VermilionCity_Gym_Text_DwaynePostBattle, MSGBOX_AUTOCLOSE
	end

VermilionCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_3_GET, VermilionCity_Gym_EventScript_GymGuyPostVictory
	msgbox VermilionCity_Gym_Text_GymGuyAdvice
	release
	end

VermilionCity_Gym_EventScript_GymGuyPostVictory::
	msgbox VermilionCity_Gym_Text_GymGuyPostVictory
	release
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed VermilionCity_Gym_EventScript_Tucker)
VermilionCity_Gym_EventScript_Tucker::
	msgbox VermilionCity_Gym_Text_TuckerIntro_Placeholder, MSGBOX_NPC
	end

VermilionCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE_KANTO_3_GET, VermilionCity_Gym_EventScript_GymStatuePostVictory
	msgbox VermilionCity_Gym_Text_GymStatue
	releaseall
	end

VermilionCity_Gym_EventScript_GymStatuePostVictory::
	msgbox VermilionCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan1)
VermilionCity_Gym_EventScript_TrashCan1::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan2)
VermilionCity_Gym_EventScript_TrashCan2::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan3)
VermilionCity_Gym_EventScript_TrashCan3::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan4)
VermilionCity_Gym_EventScript_TrashCan4::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan5)
VermilionCity_Gym_EventScript_TrashCan5::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan6)
VermilionCity_Gym_EventScript_TrashCan6::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan7)
VermilionCity_Gym_EventScript_TrashCan7::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan8)
VermilionCity_Gym_EventScript_TrashCan8::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan9)
VermilionCity_Gym_EventScript_TrashCan9::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan10)
VermilionCity_Gym_EventScript_TrashCan10::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan11)
VermilionCity_Gym_EventScript_TrashCan11::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan12)
VermilionCity_Gym_EventScript_TrashCan12::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan13)
VermilionCity_Gym_EventScript_TrashCan13::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan14)
VermilionCity_Gym_EventScript_TrashCan14::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Vermilion Gym trash cans: special SetVermilionTrashCans; FireRed VermilionCity_Gym_EventScript_TrashCan15)
VermilionCity_Gym_EventScript_TrashCan15::
	msgbox VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder, MSGBOX_SIGN
	end

VermilionCity_Gym_Text_BailyIntro:
	.string "I'm a lightweight, but I'm good\n"
	.string "with electricity!\p"
	.string "That's why I joined this GYM.$"

VermilionCity_Gym_Text_BailyDefeat:
	.string "Fried!$"

VermilionCity_Gym_Text_BailyPostBattle:
	.string "Okay, I'll talk!\p"
	.string "LT. SURGE said he hid door\n"
	.string "switches inside something.$"

VermilionCity_Gym_Text_DwayneIntro:
	.string "This is no place for kids!\n"
	.string "Not even if you're good!$"

VermilionCity_Gym_Text_DwayneDefeat:
	.string "Wow!\n"
	.string "Surprised me!$"

VermilionCity_Gym_Text_DwaynePostBattle:
	.string "LT. SURGE installed the traps in\n"
	.string "the GYM himself.\p"
	.string "He set up double locks everywhere.\n"
	.string "Let me give you a hint.\p"
	.string "When you open the first lock, the\n"
	.string "second lock is right next to it.$"

VermilionCity_Gym_Text_GymGuyAdvice:
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "LT. SURGE has a nickname.\p"
	.string "People refer to him as the\n"
	.string "Lightning American!\p"
	.string "He's an expert on electric\n"
	.string "POKéMON.\p"
	.string "BIRD/WATER-type POKéMON match\n"
	.string "poorly against the ELECTRIC type.\p"
	.string "Beware of paralysis, too.\p"
	.string "LT. SURGE is very cautious.\p"
	.string "He's locked himself in, so it won't\n"
	.string "be easy getting to him.$"

VermilionCity_Gym_Text_GymGuyPostVictory:
	.string "Whew!\n"
	.string "That match was electric!$"

VermilionCity_Gym_Text_TuckerIntro_Placeholder:
	.string "When I was in the Army, LT. SURGE\n"
	.string "was my strict CO.$"

VermilionCity_Gym_Text_GymStatue:
	.string "VERMILION POKéMON GYM\n"
	.string "LEADER: LT. SURGE\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}$"

VermilionCity_Gym_Text_GymStatuePlayerWon:
	.string "VERMILION POKéMON GYM\n"
	.string "LEADER: LT. SURGE\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}, {PLAYER}$"

VermilionCity_Gym_Text_NopeOnlyTrashHere_Placeholder:
	.string "Nope!\n"
	.string "There's only trash here.$"
@ END ditto:import_frlg_events
