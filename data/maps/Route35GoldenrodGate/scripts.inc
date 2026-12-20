@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route35GoldenrodGate, translated by tools/ditto/import_crystal_events.py.

Route35GoldenrodGate_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal RandyScript)
Route35GoldenrodGate_RandyScript::
	msgbox Route35GoldenrodGate_RandyAskTakeThisMonToMyFriendText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal Route35GoldenrodGatePokefanFScript)
Route35GoldenrodGate_PokefanFScript::
	msgbox Route35GoldenrodGate_PokefanFText_Placeholder, MSGBOX_NPC
	end

Route35GoldenrodGate_FisherScript::
	msgbox Route35GoldenrodGate_FisherText, MSGBOX_NPC
	end

Route35GoldenrodGate_RandyAskTakeThisMonToMyFriendText_Placeholder:
	.string "Excuse me, kid! Can you do a guy a\n"
	.string "favor?$"

Route35GoldenrodGate_PokefanFText_Placeholder:
	.string "A strange tree is blocking the road.$"

Route35GoldenrodGate_FisherText:
	.string "I wonder how many kinds of POKéMON\p"
	.string "there are in the world.\p"
	.string "Three years ago, PROF.OAK said that\p"
	.string "there were 150 different kinds.$"
@ END ditto:import_crystal_events
