@ Project Ditto: what people attached to link and other unbuilt features say, so none promises one.

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_UnionRoom::
	.string "I'm sorry, the UNION ROOM is closed.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_Wireless::
	.string "Hello, {PLAYER}! I'm afraid this counter\n"
	.string "offers no service.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_DirectCorner::
	.string "I'm sorry, the DIRECT CORNER is closed.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoTower_Text_NoChallenge::
	.string "No challenges are being held in the\n"
	.string "TRAINER TOWER just now.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoTower_Text_Owner::
	.string "Hello… No challenges just now, but do\n"
	.string "enjoy the view.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_WhichLevel::
	.string "Which level rule would you like?$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_WrongGame::
	.string "The other game doesn't match this\n"
	.string "one, so we can't link you.\p"
	.string "Both players need the same version\n"
	.string "of this game.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_LinkContestClosed::
	.string "I'm sorry, link CONTESTS aren't\n"
	.string "being held.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_LinkBlenderClosed::
	.string "The machine for blending with friends\n"
	.string "is out of service.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_MinigamesClosed::
	.string "Sorry, the games for friends are\n"
	.string "closed.$"

@ Project Ditto: NEW LINE for Sasha's review
DittoLink_Text_MultiTowerClosed::
	.string "I'm sorry, link challenges aren't\n"
	.string "being held.$"

@ Johto's Centers have no upper floor, so the cable counter is downstairs.
DittoLink_EventScript_JohtoCounter::
	call CableClub_EventScript_DirectCornerAttendant
	end
