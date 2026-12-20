@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SaffronCity_Dojo, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (5, 5) VAR_MAP_SCENE_SAFFRON_CITY_DOJO == 0 -> SaffronCity_Dojo_EventScript_TriggerMasterBattleLeft
@ FireRed trigger not placed: (7, 5) VAR_MAP_SCENE_SAFFRON_CITY_DOJO == 0 -> SaffronCity_Dojo_EventScript_TriggerMasterBattleRight

SaffronCity_Dojo_MapScripts::
	.byte 0

SaffronCity_Dojo_EventScript_Hitoshi::
	trainerbattle_single TRAINER_KANTO_BLACK_BELT_HITOSHI, SaffronCity_Dojo_Text_HitoshiIntro, SaffronCity_Dojo_Text_HitoshiDefeat
	msgbox SaffronCity_Dojo_Text_HitoshiPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_EventScript_Hideki::
	trainerbattle_single TRAINER_KANTO_BLACK_BELT_HIDEKI, SaffronCity_Dojo_Text_HidekiIntro, SaffronCity_Dojo_Text_HidekiDefeat
	msgbox SaffronCity_Dojo_Text_HidekiPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_EventScript_Aaron::
	trainerbattle_single TRAINER_KANTO_BLACK_BELT_AARON, SaffronCity_Dojo_Text_AaronIntro, SaffronCity_Dojo_Text_AaronDefeat
	msgbox SaffronCity_Dojo_Text_AaronPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Dojo_EventScript_Mike::
	trainerbattle_single TRAINER_KANTO_BLACK_BELT_MIKE, SaffronCity_Dojo_Text_MikeIntro, SaffronCity_Dojo_Text_MikeDefeat
	msgbox SaffronCity_Dojo_Text_MikePostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed SaffronCity_Dojo_EventScript_MasterKoichi)
SaffronCity_Dojo_EventScript_MasterKoichi::
	msgbox SaffronCity_Dojo_Text_MasterKoichiIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed SaffronCity_Dojo_EventScript_HitmonleeBall)
SaffronCity_Dojo_EventScript_HitmonleeBall::
	msgbox SaffronCity_Dojo_Text_YouWantHitmonlee_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed SaffronCity_Dojo_EventScript_HitmonchanBall)
SaffronCity_Dojo_EventScript_HitmonchanBall::
	msgbox SaffronCity_Dojo_Text_YouWantHitmonchan_Placeholder, MSGBOX_NPC
	end

SaffronCity_Dojo_EventScript_Statue::
	msgbox SaffronCity_Dojo_Text_FightingDojo, MSGBOX_SIGN
	end

SaffronCity_Dojo_EventScript_LeftScroll::
	msgbox SaffronCity_Dojo_Text_EnemiesOnEverySide, MSGBOX_SIGN
	end

SaffronCity_Dojo_EventScript_RightScroll::
	msgbox SaffronCity_Dojo_Text_GoesAroundComesAround, MSGBOX_SIGN
	end

SaffronCity_Dojo_Text_HitoshiIntro:
	.string "Hwaah!\p"
	.string "You're trespassing in our\n"
	.string "FIGHTING DOJO!$"

SaffronCity_Dojo_Text_HitoshiDefeat:
	.string "Oof!\n"
	.string "I give up!$"

SaffronCity_Dojo_Text_HitoshiPostBattle:
	.string "The prime fighters across the land\n"
	.string "train here.$"

SaffronCity_Dojo_Text_HidekiIntro:
	.string "I hear you're good!\n"
	.string "Show me!$"

SaffronCity_Dojo_Text_HidekiDefeat:
	.string "Judge!\n"
	.string "One point!$"

SaffronCity_Dojo_Text_HidekiPostBattle:
	.string "Our MASTER is a pro fighter.\n"
	.string "Be prepared to lose!$"

SaffronCity_Dojo_Text_AaronIntro:
	.string "Hiyah!\n"
	.string "I have no fear for anything tough!\p"
	.string "I shatter boulders for training\n"
	.string "every day!$"

SaffronCity_Dojo_Text_AaronDefeat:
	.string "Yow!\n"
	.string "Stubbed fingers!$"

SaffronCity_Dojo_Text_AaronPostBattle:
	.string "The only thing that frightens us is\n"
	.string "psychic power!$"

SaffronCity_Dojo_Text_MikeIntro:
	.string "Hoargh!\n"
	.string "Take your shoes off!$"

SaffronCity_Dojo_Text_MikeDefeat:
	.string "I give up!$"

SaffronCity_Dojo_Text_MikePostBattle:
	.string "You wait 'til you see our MASTER!\n"
	.string "I'm a small fry compared to him!$"

SaffronCity_Dojo_Text_MasterKoichiIntro_Placeholder:
	.string "Grunt!$"

SaffronCity_Dojo_Text_YouWantHitmonlee_Placeholder:
	.string "You want the hard-kicking\n"
	.string "HITMONLEE?$"

SaffronCity_Dojo_Text_YouWantHitmonchan_Placeholder:
	.string "You want the piston-punching\n"
	.string "HITMONCHAN?$"

SaffronCity_Dojo_Text_FightingDojo:
	.string "FIGHTING DOJO$"

SaffronCity_Dojo_Text_EnemiesOnEverySide:
	.string "Enemies on every side!$"

SaffronCity_Dojo_Text_GoesAroundComesAround:
	.string "What goes around comes around.$"
@ END ditto:import_frlg_events
