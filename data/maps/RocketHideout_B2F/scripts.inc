@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for RocketHideout_B2F, translated by tools/ditto/import_frlg_events.py.

RocketHideout_B2F_MapScripts::
	.byte 0

RocketHideout_B2F_EventScript_Grunt::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_13, RocketHideout_B2F_Text_GruntIntro, RocketHideout_B2F_Text_GruntDefeat
	msgbox RocketHideout_B2F_Text_GruntPostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B2F_EventScript_ItemXSpeed::
	finditem ITEM_X_SPEED
	end

RocketHideout_B2F_EventScript_ItemMoonStone::
	finditem ITEM_MOON_STONE
	end

RocketHideout_B2F_EventScript_ItemTM12::
	finditem ITEM_TM12
	end

RocketHideout_B2F_EventScript_ItemSuperPotion::
	finditem ITEM_SUPER_POTION
	end

RocketHideout_B2F_Text_GruntIntro:
	.string "BOSS said you can see ghosts with\n"
	.string "the SILPH SCOPE.$"

RocketHideout_B2F_Text_GruntDefeat:
	.string "I surrender!$"

RocketHideout_B2F_Text_GruntPostBattle:
	.string "The TEAM ROCKET HQ has four\n"
	.string "underground floors.\p"
	.string "Think you can reach the BOSS?$"
@ END ditto:import_frlg_events
