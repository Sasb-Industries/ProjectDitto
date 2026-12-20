@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Condominiums_2F, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Condominiums_2F_MapScripts::
	.byte 0

CeladonCity_Condominiums_2F_EventScript_PokemonJournalErika::
	lock
	faceplayer
	msgbox CeladonCity_Condominiums_2F_PokemonJournal_Text_SpecialFeatureErika
	release
	end

CeladonCity_Condominiums_2F_EventScript_MeetingRoomSign::
	msgbox CeladonCity_Condominiums_2F_Text_GameFreakMeetingRoom, MSGBOX_SIGN
	end

CeladonCity_Condominiums_2F_PokemonJournal_Text_SpecialFeatureErika:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: CELADON GYM\n"
	.string "LEADER ERIKA!\p"
	.string "Rumor has it that if you peek into\n"
	.string "CELADON GYM, you can often\l"
	.string "see ERIKA snoozing.$"

CeladonCity_Condominiums_2F_Text_GameFreakMeetingRoom:
	.string "GAME FREAK Meeting Room$"
@ END ditto:import_frlg_events
