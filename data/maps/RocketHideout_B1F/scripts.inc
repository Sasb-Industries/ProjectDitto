@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for RocketHideout_B1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD RocketHideout_B1F_OnLoad; MAP_SCRIPT_ON_TRANSITION RocketHideout_B1F_OnTransition

RocketHideout_B1F_MapScripts::
	.byte 0

RocketHideout_B1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_9, RocketHideout_B1F_Text_Grunt2Intro, RocketHideout_B1F_Text_Grunt2Defeat
	msgbox RocketHideout_B1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_8, RocketHideout_B1F_Text_Grunt1Intro, RocketHideout_B1F_Text_Grunt1Defeat
	msgbox RocketHideout_B1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B1F_EventScript_Grunt4::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_11, RocketHideout_B1F_Text_Grunt4Intro, RocketHideout_B1F_Text_Grunt4Defeat
	msgbox RocketHideout_B1F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

RocketHideout_B1F_EventScript_Grunt3::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_10, RocketHideout_B1F_Text_Grunt3Intro, RocketHideout_B1F_Text_Grunt3Defeat
	msgbox RocketHideout_B1F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed RocketHideout_B1F_EventScript_Grunt5)
RocketHideout_B1F_EventScript_Grunt5::
	msgbox RocketHideout_B1F_Text_Grunt5Intro_Placeholder, MSGBOX_NPC
	end

RocketHideout_B1F_EventScript_ItemEscapeRope::
	finditem ITEM_ESCAPE_ROPE
	end

RocketHideout_B1F_EventScript_ItemHyperPotion::
	finditem ITEM_HYPER_POTION
	end

RocketHideout_B1F_Text_Grunt2Intro:
	.string "You broke into TEAM ROCKET's\n"
	.string "operation? What nerve!$"

RocketHideout_B1F_Text_Grunt2Defeat:
	.string "Boom!$"

RocketHideout_B1F_Text_Grunt2PostBattle:
	.string "You're not going to get away with\n"
	.string "this, brat!$"

RocketHideout_B1F_Text_Grunt1Intro:
	.string "Who are you?\n"
	.string "How did you get here?$"

RocketHideout_B1F_Text_Grunt1Defeat:
	.string "Oww!\n"
	.string "Beaten!$"

RocketHideout_B1F_Text_Grunt1PostBattle:
	.string "Blast it… You're dissing TEAM\n"
	.string "ROCKET, aren't you?$"

RocketHideout_B1F_Text_Grunt4Intro:
	.string "Why did you come here?$"

RocketHideout_B1F_Text_Grunt4Defeat:
	.string "This won't do!$"

RocketHideout_B1F_Text_Grunt4PostBattle:
	.string "Okay, I'll talk…\n"
	.string "Take the elevator to see my BOSS.$"

RocketHideout_B1F_Text_Grunt3Intro:
	.string "Intruder alert!$"

RocketHideout_B1F_Text_Grunt3Defeat:
	.string "I can't do it!$"

RocketHideout_B1F_Text_Grunt3PostBattle:
	.string "SILPH SCOPE? Humph!\n"
	.string "I don't know where it is.$"

RocketHideout_B1F_Text_Grunt5Intro_Placeholder:
	.string "Are you lost, you little mouse?$"
@ END ditto:import_frlg_events
