@ Project Ditto: clock for scripts. Script writers use the macros gettimeofday,
@ getweekday and gethour (asm/macros/event.inc); constants are in
@ include/constants/ditto_clock.h.

@ Used by the test hooks (DITTO_TEST_RUN_CLOCK_SCRIPT) to check the three specials from a script.
Ditto_EventScript_ClockProbe::
	gettimeofday
	copyvar VAR_0x8004, VAR_RESULT
	getweekday
	copyvar VAR_0x8005, VAR_RESULT
	gethour
	copyvar VAR_0x8006, VAR_RESULT
	end
