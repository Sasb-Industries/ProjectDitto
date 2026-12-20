@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for RocketHideout_B4F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD RocketHideout_B4F_OnLoad

RocketHideout_B4F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_no_intro; FireRed RocketHideout_B4F_EventScript_Giovanni)
RocketHideout_B4F_EventScript_Giovanni::
	msgbox RocketHideout_B4F_Text_GiovanniIntro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; FireRed RocketHideout_B4F_EventScript_SilphScope)
RocketHideout_B4F_EventScript_SilphScope::
	msgbox RocketHideout_B4F_Text_TooBadBagFull_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed RocketHideout_B4F_EventScript_Grunt1)
RocketHideout_B4F_EventScript_Grunt1::
	msgbox RocketHideout_B4F_Text_Grunt1Intro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; FireRed RocketHideout_B4F_EventScript_LiftKey)
RocketHideout_B4F_EventScript_LiftKey::
	msgbox RocketHideout_B4F_Text_TooBadBagFull_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed RocketHideout_B4F_EventScript_Grunt3)
RocketHideout_B4F_EventScript_Grunt3::
	msgbox RocketHideout_B4F_Text_Grunt3Intro_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer battle with a scripted outcome: trainerbattle_single; FireRed RocketHideout_B4F_EventScript_Grunt2)
RocketHideout_B4F_EventScript_Grunt2::
	msgbox RocketHideout_B4F_Text_Grunt2Intro_Placeholder, MSGBOX_NPC
	end

RocketHideout_B4F_EventScript_ItemTM49::
	finditem ITEM_TM49
	end

RocketHideout_B4F_EventScript_ItemMaxEther::
	finditem ITEM_MAX_ETHER
	end

RocketHideout_B4F_EventScript_ItemCalcium::
	finditem ITEM_CALCIUM
	end

RocketHideout_B4F_Text_GiovanniIntro_Placeholder:
	.string "So! I must say, I am impressed you\n"
	.string "got here.$"

RocketHideout_B4F_Text_TooBadBagFull_Placeholder:
	.string "Too bad!\n"
	.string "The BAG is full…$"

RocketHideout_B4F_Text_Grunt1Intro_Placeholder:
	.string "The elevator doesn't work?\n"
	.string "Who has the LIFT KEY?$"

RocketHideout_B4F_Text_Grunt3Intro_Placeholder:
	.string "How can you not see the beauty of\n"
	.string "our evil?$"

RocketHideout_B4F_Text_Grunt2Intro_Placeholder:
	.string "I know you!\n"
	.string "You ruined our plans at MT. MOON!$"
@ END ditto:import_frlg_events
