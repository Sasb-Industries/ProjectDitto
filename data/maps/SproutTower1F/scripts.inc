SproutTower1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SproutTower1F, translated by tools/ditto/import_crystal_events.py.

SproutTower1F_Sage1Script::
	msgbox SproutTower1F_Sage1Text, MSGBOX_NPC
	end

SproutTower1F_Sage2Script::
	msgbox SproutTower1F_Sage2Text, MSGBOX_NPC
	end

SproutTower1F_GrannyScript::
	msgbox SproutTower1F_GrannyText, MSGBOX_NPC
	end

SproutTower1F_TeacherScript::
	msgbox SproutTower1F_TeacherText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageChow)
SproutTower1F_TrainerSageChow::
	msgbox SproutTower1F_SageChowSeenText_Placeholder, MSGBOX_NPC
	end

SproutTower1F_ParlyzHeal::
	finditem ITEM_PARALYZE_HEAL
	end

SproutTower1F_Statue::
	msgbox SproutTower1F_StatueText, MSGBOX_SIGN
	end

SproutTower1F_Sage1Text:
	.string "Only if you reach the top will you\n"
	.string "obtain an HM.$"

SproutTower1F_Sage2Text:
	.string "SPROUT TOWER was built long ago\p"
	.string "as a place for POKéMON training.$"

SproutTower1F_GrannyText:
	.string "A BELLSPROUT over 100 feet tall…\p"
	.string "People say that it became the center\n"
	.string "pillar here.$"

SproutTower1F_TeacherText:
	.string "See the pillar shaking?\p"
	.string "People are train-ing upstairs.$"

SproutTower1F_SageChowSeenText_Placeholder:
	.string "We stand guard in this tower.$"

SproutTower1F_StatueText:
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"
@ END ditto:import_crystal_events
