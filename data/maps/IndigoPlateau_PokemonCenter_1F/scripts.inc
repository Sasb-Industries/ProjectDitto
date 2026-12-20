
@ Project Ditto placeholder: the ELITE FOUR are not built.
@ Stands on (4, 2), the only tile in front of the door to LORELEI's room at (4, 1), so the
@ empty league rooms stay shut. With all eight Kanto badges and the eighth Johto badge he
@ sets FLAG_DITTO_INDIGO_CLEARED. Replace with FireRed's door guard and the real league.
IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_Cleared
	goto_if_unset FLAG_BADGE_KANTO_1_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_KANTO_2_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_KANTO_3_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_KANTO_4_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_KANTO_5_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_KANTO_6_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_KANTO_7_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_KANTO_8_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedJohto
	msgbox IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_Placeholder, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_BADGE
	waitfanfare
	setflag FLAG_DITTO_INDIGO_CLEARED
	msgbox IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_Champion, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedKanto::
	msgbox IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_NeedKanto, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_NeedJohto::
	msgbox IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_NeedJohto, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_LeagueGuard_Cleared::
	msgbox IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_Cleared, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_NeedKanto:
	.string "Only trainers with all eight\n"
	.string "KANTO GYM BADGES may challenge\l"
	.string "the ELITE FOUR.\p"
	.string "You still need more of them.\n"
	.string "Come back when you have all eight.$"

IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_NeedJohto:
	.string "You have all eight KANTO BADGES.\p"
	.string "But the LEAGUE also wants proof\n"
	.string "from JOHTO. Come back with the\l"
	.string "eighth JOHTO BADGE.$"

IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_Placeholder:
	.string "You have every BADGE we ask for.\p"
	.string "The ELITE FOUR are a placeholder\n"
	.string "for now, so there are no battles.\p"
	.string "Consider the INDIGO LEAGUE beaten!$"

IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_Champion:
	.string "Congratulations, CHAMPION!$"

IndigoPlateau_PokemonCenter_1F_Text_LeagueGuard_Cleared:
	.string "You've already beaten the INDIGO\n"
	.string "LEAGUE. Congratulations again!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for IndigoPlateau_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION IndigoPlateau_PokemonCenter_1F_OnTransition

IndigoPlateau_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, IndigoPlateau_PokemonCenter_1F_OnTransition_Respawn
	.byte 0

IndigoPlateau_PokemonCenter_1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_KANTO_INDIGO_PLATEAU
	end

IndigoPlateau_PokemonCenter_1F_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart IndigoPlateau_PokemonCenter_1F_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_KANTO_LEAGUE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_GymGuy::
	msgbox IndigoPlateau_PokemonCenter_1F_Text_GymGuyAdvice, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (FireRed special: specialvar IsNationalPokedexEnabled; FireRed IndigoPlateau_PokemonCenter_1F_EventScript_DoorGuard)
IndigoPlateau_PokemonCenter_1F_EventScript_DoorGuard::
	msgbox IndigoPlateau_PokemonCenter_1F_Text_FaceEliteFourGoodLuck_Placeholder, MSGBOX_NPC
	end

IndigoPlateau_PokemonCenter_1F_EventScript_BlackBelt::
	lock
	faceplayer
	msgbox IndigoPlateau_PokemonCenter_1F_Text_AgathaWhuppedUs
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_PokemonJournal::
	lock
	faceplayer
	msgbox IndigoPlateau_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureLance
	release
	end

IndigoPlateau_PokemonCenter_1F_EventScript_CooltrainerM::
	lock
	faceplayer
	msgbox IndigoPlateau_PokemonCenter_1F_Text_LancesCousinGymLeaderFarAway
	release
	end

	.align 2
IndigoPlateau_PokemonCenter_1F_Items:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_MAX_POTION
	.2byte ITEM_REVIVE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_MAX_REPEL
	pokemartlistend

IndigoPlateau_PokemonCenter_1F_Text_GymGuyAdvice:
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "At the POKéMON LEAGUE, you will\n"
	.string "face the ELITE FOUR all in a row.\p"
	.string "If you lose, you have to start all\n"
	.string "over again!\p"
	.string "This is it!\n"
	.string "Go for it!$"

IndigoPlateau_PokemonCenter_1F_Text_FaceEliteFourGoodLuck_Placeholder:
	.string "From here on, you face the\n"
	.string "ELITE FOUR one by one.$"

IndigoPlateau_PokemonCenter_1F_Text_AgathaWhuppedUs:
	.string "AGATHA's GHOST-type POKéMON are\n"
	.string "horrifically terrifying in toughness.\p"
	.string "I took my FIGHTING-type POKéMON\n"
	.string "and raised them to the max.\p"
	.string "I went at AGATHA feeling pretty\n"
	.string "confident, but she whupped us.\p"
	.string "That old lady's also got a really\n"
	.string "short fuse, too.\p"
	.string "It doesn't take anything to get\n"
	.string "that scary lady hollering.$"

IndigoPlateau_PokemonCenter_1F_PokemonJournal_Text_SpecialFeatureLance:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature:\n"
	.string "ELITE FOUR's LANCE!\p"
	.string "LANCE's grandfather is thought to\n"
	.string "be the elder of a famous clan of\l"
	.string "dragon masters.$"

IndigoPlateau_PokemonCenter_1F_Text_LancesCousinGymLeaderFarAway:
	.string "Maybe becoming an ELITE FOUR\n"
	.string "member is in the blood.\p"
	.string "From what I've heard, LANCE has\n"
	.string "a cousin who's a GYM LEADER\l"
	.string "somewhere far away.$"
@ END ditto:import_frlg_events
