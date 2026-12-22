@ Project Ditto: shared parts of Kanto's in-game trades (FireRed's data/scripts and text).
@ Call with VAR_0x8008 = INGAME_TRADE_*.

.set DITTO_TRADE_NONE, 0
.set DITTO_TRADE_WRONG, 1
.set DITTO_TRADE_DONE, 2

DittoKanto_Trade_GetInfo::
	copyvar VAR_0x8004, VAR_0x8008
	specialvar VAR_RESULT, GetInGameTradeSpeciesInfo
	copyvar VAR_0x8009, VAR_RESULT
	return

@ Returns VAR_RESULT: DITTO_TRADE_NONE (nothing chosen), DITTO_TRADE_WRONG (VAR_0x8009 = wanted
@ species) or DITTO_TRADE_DONE (the scene has played).
DittoKanto_Trade_Try::
	special ChoosePartyMon
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, DittoKanto_Trade_None
	copyvar VAR_0x8005, VAR_0x800A
	specialvar VAR_RESULT, GetTradeSpecies
	copyvar VAR_0x800B, VAR_RESULT
	goto_if_ne VAR_RESULT, VAR_0x8009, DittoKanto_Trade_Wrong
	copyvar VAR_0x8004, VAR_0x8008
	copyvar VAR_0x8005, VAR_0x800A
	special CreateInGameTradePokemon
	special DoInGameTradeScene
	setvar VAR_RESULT, DITTO_TRADE_DONE
	return

DittoKanto_Trade_None::
	setvar VAR_RESULT, DITTO_TRADE_NONE
	return

DittoKanto_Trade_Wrong::
	setvar VAR_RESULT, DITTO_TRADE_WRONG
	return

DittoKanto_Trade_Text_LookingFor::
	.string "I'm looking for the POKéMON\n"
	.string "{STR_VAR_1}!\p"
	.string "Wanna trade one for my\n"
	.string "{STR_VAR_2}?$"

DittoKanto_Trade_Text_AwwOhWell::
	.string "Awww!\n"
	.string "Oh, well…$"

DittoKanto_Trade_Text_WhatThatsNoMon::
	.string "What?\n"
	.string "That's no {STR_VAR_1}!$"

DittoKanto_Trade_Text_HeyThanks::
	.string "Hey, thanks!$"

DittoKanto_Trade_Text_IsntMyOldMonGreat::
	.string "Isn't my old {STR_VAR_2} great?$"

DittoKanto_Trade_Text_DoYouHaveWould::
	.string "Hello, there! Do you happen to\n"
	.string "have a {STR_VAR_1}?\p"
	.string "Would you agree to a trade for\n"
	.string "my {STR_VAR_2}?$"

DittoKanto_Trade_Text_WellIfYouDont::
	.string "Well, if you don't want to…$"

DittoKanto_Trade_Text_ThisIsntMon::
	.string "Hmmm?\n"
	.string "This isn't a {STR_VAR_1}.\p"
	.string "Think of me if you get one.$"

DittoKanto_Trade_Text_Thanks::
	.string "Thanks!$"

DittoKanto_Trade_Text_HasGrownStronger::
	.string "The {STR_VAR_2} that I traded you,\n"
	.string "has it grown stronger?$"

DittoKanto_Trade_Text_DoYouHaveWant::
	.string "Hi!\n"
	.string "Do you have a {STR_VAR_1}?\p"
	.string "Want to trade it for my\n"
	.string "{STR_VAR_2}?$"

DittoKanto_Trade_Text_ThatsTooBad::
	.string "That's too bad.$"

DittoKanto_Trade_Text_ThisIsNoMon::
	.string "…This is no {STR_VAR_1}.\p"
	.string "If you get one, trade it with me.$"

DittoKanto_Trade_Text_YoureAPal::
	.string "Thanks, you're a pal!$"

DittoKanto_Trade_Text_HowIsMyOldMon::
	.string "How is my old {STR_VAR_2}?\n"
	.string "My {STR_VAR_1} is doing great!$"
