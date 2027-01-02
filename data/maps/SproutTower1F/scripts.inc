@ Project Ditto: NEW LINE for Sasha's review (there is no HM to win here)
SproutTower1F_Sage1Script::
	msgbox SproutTower1F_Text_Elder, MSGBOX_NPC
	end

SproutTower1F_Text_Elder:
	.string "Only if you reach the top will the\n"
	.string "ELDER reward you.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SproutTower1F, translated by tools/ditto/import_crystal_events.py.

SproutTower1F_MapScripts::
	.byte 0

SproutTower1F_Sage2Script::
	msgbox SproutTower1F_Sage2Text, MSGBOX_NPC
	end

SproutTower1F_GrannyScript::
	msgbox SproutTower1F_GrannyText, MSGBOX_NPC
	end

SproutTower1F_TeacherScript::
	msgbox SproutTower1F_TeacherText, MSGBOX_NPC
	end

SproutTower1F_TrainerSageChow::
	trainerbattle_single TRAINER_JOHTO_SAGE_CHOW, SproutTower1F_SageChowSeenText, SproutTower1F_SageChowBeatenText
	msgbox SproutTower1F_SageChowAfterBattleText, MSGBOX_AUTOCLOSE
	end

SproutTower1F_ParlyzHeal::
	finditem ITEM_FULL_RESTORE
	end

SproutTower1F_Statue::
	msgbox SproutTower1F_StatueText, MSGBOX_SIGN
	end

SproutTower1F_Sage2Text:
	.string "SPROUT TOWER was built long ago as a\n"
	.string "place for POKéMON training.$"

SproutTower1F_GrannyText:
	.string "A BELLSPROUT over 100 feet tall…\p"
	.string "People say that it became the center\n"
	.string "pillar here.$"

SproutTower1F_TeacherText:
	.string "See the pillar shaking?\p"
	.string "People are training upstairs.$"

SproutTower1F_SageChowSeenText:
	.string "We stand guard in this tower.\p"
	.string "Here, we express our gratitude to honor\n"
	.string "all POKéMON.$"

SproutTower1F_SageChowBeatenText:
	.string "Th-Thank you!$"

SproutTower1F_SageChowAfterBattleText:
	.string "All living beings coexist through\n"
	.string "cooperation.\p"
	.string "We must always be thankful for this.$"

SproutTower1F_StatueText:
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"
@ END ditto:import_crystal_events
