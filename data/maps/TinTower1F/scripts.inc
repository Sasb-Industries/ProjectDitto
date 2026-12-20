@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TinTower1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): TinTower1FSuicuneBattleScene, SCENE_TINTOWER1F_SUICUNE_BATTLE
@ Crystal scene script not ported (story state): TinTower1FNoopScene, SCENE_TINTOWER1F_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, TinTower1FNPCsCallback
@ Crystal map callback not ported: MAPCALLBACK_TILES, TinTower1FStairsCallback

TinTower1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
TinTower1F_ObjectEvent::
	end

TinTower1F_Eusine::
	msgbox TinTower1F_EusineHoOhText, MSGBOX_NPC
	end

TinTower1F_Sage1Script::
	msgbox TinTower1F_Sage1Text, MSGBOX_NPC
	end

TinTower1F_Sage2Script::
	msgbox TinTower1F_Sage2Text, MSGBOX_NPC
	end

TinTower1F_Sage3Script::
	msgbox TinTower1F_Sage3Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal TinTower1FSage4Script)
TinTower1F_Sage4Script::
	msgbox TinTower1F_Sage4Text1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal TinTower1FSage5Script)
TinTower1F_Sage5Script::
	msgbox TinTower1F_Sage5Text1_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal TinTower1FSage6Script)
TinTower1F_Sage6Script::
	msgbox TinTower1F_Sage6Text1_Placeholder, MSGBOX_NPC
	end

TinTower1F_EusineHoOhText:
	.string "I knew it.\p"
	.string "I knew you'd get to see the POKéMON of\n"
	.string "rainbow colors, {PLAYER}.\p"
	.string "It happened just as I envisioned.\p"
	.string "My research isn't bad, I might say.\p"
	.string "I'm going to keep studying POKéMON to\n"
	.string "become a famous POKéMANIAC!$"

TinTower1F_Sage1Text:
	.string "According to legend…\p"
	.string "When the souls of POKéMON and humans\n"
	.string "commune, from the heavens descends a\l"
	.string "POKéMON of rainbow colors…\p"
	.string "Could it mean the legendary POKéMON are\n"
	.string "testing us humans?$"

TinTower1F_Sage2Text:
	.string "When the BRASS TOWER burned down,\n"
	.string "three nameless POKéMON were said to\l"
	.string "have perished. It was tragic.\p"
	.string "However…\p"
	.string "A rainbow-colored POKéMON…\p"
	.string "In other words…\p"
	.string "HO-OH descended from the sky and gave\n"
	.string "new life to the three POKéMON.\p"
	.string "They are…\p"
	.string "SUICUNE, ENTEI and RAIKOU.\p"
	.string "That is what they say.$"

TinTower1F_Sage3Text:
	.string "The two TOWERS are said to have been\n"
	.string "built to foster friendship and hope\l"
	.string "between POKé MON and people.\p"
	.string "That was 700 years ago, but the ideal\n"
	.string "still remains important today.$"

TinTower1F_Sage4Text1_Placeholder:
	.string "HO-OH appears to have descended upon\n"
	.string "this, the TIN TOWER!$"

TinTower1F_Sage5Text1_Placeholder:
	.string "This will protect you. Take it.$"

TinTower1F_Sage6Text1_Placeholder:
	.string "I believe you are being tested.$"
@ END ditto:import_crystal_events
