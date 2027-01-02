@ Hand-written (Project Ditto, Johto area 3). Randy's favour is Crystal's: take KENYA (a Spearow, with mail in
@ Crystal) to his sleepy friend on Route 31. Mail is not built here, so the Spearow carries none and the
@ "you can read it" line is gone. Route 31 (area 1) is where it is delivered: that script sets
@ FLAG_JOHTO_STORY_GAVE_KENYA, which turns Randy's thanks into the HP UP reward below.

Route35GoldenrodGate_RandyScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_HP_UP_FROM_RANDY, Route35GoldenrodGate_Randy_GotHPUp
	goto_if_set FLAG_JOHTO_STORY_GAVE_KENYA, Route35GoldenrodGate_Randy_QuestComplete
	goto_if_set FLAG_JOHTO_STORY_GOT_KENYA, Route35GoldenrodGate_Randy_AlreadyHaveKenya
	msgbox Route35GoldenrodGate_Text_RandyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route35GoldenrodGate_Randy_Refused
	msgbox Route35GoldenrodGate_Text_RandyThanks, MSGBOX_DEFAULT
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, PARTY_SIZE, Route35GoldenrodGate_Randy_PartyFull
	givemon SPECIES_SPEAROW, 60
	message Route35GoldenrodGate_Text_RandyReceived
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	waitbuttonpress
	setflag FLAG_JOHTO_STORY_GOT_KENYA
Route35GoldenrodGate_Randy_AlreadyHaveKenya::
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO, Route35GoldenrodGate_Randy_TreeGone
	msgbox Route35GoldenrodGate_Text_RandyWeirdTree, MSGBOX_DEFAULT
	release
	end

Route35GoldenrodGate_Randy_TreeGone::
	msgbox Route35GoldenrodGate_Text_RandyTreeGone, MSGBOX_DEFAULT
	release
	end

Route35GoldenrodGate_Randy_PartyFull::
	msgbox Route35GoldenrodGate_Text_RandyCantCarry, MSGBOX_DEFAULT
	release
	end

Route35GoldenrodGate_Randy_Refused::
	msgbox Route35GoldenrodGate_Text_RandyNeverMind, MSGBOX_DEFAULT
	release
	end

Route35GoldenrodGate_Randy_QuestComplete::
	msgbox Route35GoldenrodGate_Text_RandyForYourTrouble, MSGBOX_DEFAULT
	checkitemspace ITEM_HP_UP
	goto_if_eq VAR_RESULT, FALSE, Route35GoldenrodGate_Randy_BagFull
	giveitem ITEM_HP_UP
	setflag FLAG_JOHTO_STORY_GOT_HP_UP_FROM_RANDY
Route35GoldenrodGate_Randy_GotHPUp::
	msgbox Route35GoldenrodGate_Text_RandyPalSnoozing, MSGBOX_DEFAULT
	release
	end

Route35GoldenrodGate_Randy_BagFull::
	goto Common_EventScript_ShowBagIsFull
	end

Route35GoldenrodGate_PokefanFScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO, Route35GoldenrodGate_PokefanF_FoughtSudowoodo
	msgbox Route35GoldenrodGate_Text_PokefanFTree, MSGBOX_DEFAULT
	release
	end

Route35GoldenrodGate_PokefanF_FoughtSudowoodo::
	msgbox Route35GoldenrodGate_Text_PokefanFLullaby, MSGBOX_DEFAULT
	release
	end

Route35GoldenrodGate_Text_RandyReceived:
	.string "{PLAYER} received a POKéMON.$"

@ Project Ditto: NEW LINE for Sasha's review
Route35GoldenrodGate_Text_RandyAsk:
	.string "Excuse me, kid! Can you do a guy a\n"
	.string "favor?\p"
	.string "Can you take this POKéMON to my friend?\p"
	.string "He's on ROUTE 31.$"

Route35GoldenrodGate_Text_RandyThanks:
	.string "You will? Perfect! Thanks, kid!\p"
	.string "My pal's a chubby guy who snoozes all\n"
	.string "the time.\p"
	.string "You'll recognize him right away!$"

Route35GoldenrodGate_Text_RandyWeirdTree:
	@ Project Ditto: NEW LINE for Sasha's review (Crystal's "You can read it, but don't lose it!" dropped: no mail here)
	.string "Oh, yeah. There was a weird tree\n"
	.string "blocking the road.\p"
	.string "I wonder if it's been cleared?$"

@ Project Ditto: NEW LINE for Sasha's review
Route35GoldenrodGate_Text_RandyTreeGone:
	.string "Oh, yeah. That weird tree is gone from\n"
	.string "the road now.\p"
	.string "So you've got a clear walk!$"

Route35GoldenrodGate_Text_RandyCantCarry:
	.string "You can't carry another POKéMON…$"

Route35GoldenrodGate_Text_RandyNeverMind:
	.string "Oh… Never mind, then…$"

Route35GoldenrodGate_Text_RandyForYourTrouble:
	.string "Thanks, kid! You made the delivery for\n"
	.string "me!\p"
	.string "Here's something for your trouble!$"

Route35GoldenrodGate_Text_RandyPalSnoozing:
	.string "My pal was snoozing, right? Heh, what'd\n"
	.string "I say?$"

Route35GoldenrodGate_Text_PokefanFTree:
	.string "A strange tree is blocking the road.\p"
	.string "It wriggles around if you talk to it.\p"
	.string "I heard it became wild when someone\n"
	.string "watered it with a SQUIRTBOTTLE.$"

@ Project Ditto: NEW LINE for Sasha's review
Route35GoldenrodGate_Text_PokefanFLullaby:
	.string "I like the POKéMON Lullaby. My mother\n"
	.string "used to hum it to me.$"

Route35GoldenrodGate_FisherScript::
	msgbox Route35GoldenrodGate_Text_Fisher, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
Route35GoldenrodGate_Text_Fisher:
	.string "I wonder how many kinds of POKéMON there\n"
	.string "are in the world.\p"
	.string "PROF.OAK used to say 150. Then he\n"
	.string "started counting again.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route35GoldenrodGate, translated by tools/ditto/import_crystal_events.py.

Route35GoldenrodGate_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
