MeteorSummit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DittoWish_EventScript_PeakTransition
	.byte 0

@ The steps on the peak's south side lead back to the foot of the cliff on Route 114.
MeteorSummit_EventScript_StepsDown::
	lockall
	warp MAP_ROUTE114, 5
	waitstate
	releaseall
	end
