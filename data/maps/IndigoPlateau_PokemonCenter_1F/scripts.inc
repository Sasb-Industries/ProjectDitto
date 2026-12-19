IndigoPlateau_PokemonCenter_1F_MapScripts::
	.byte 0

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
