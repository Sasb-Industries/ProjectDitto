#ifndef GUARD_DITTO_BUG_CONTEST_H
#define GUARD_DITTO_BUG_CONTEST_H

// Project Ditto: the Bug-Catching Contest (Area 3b). See src/ditto_bug_contest.c.

extern u8 gDittoBugContestBattle; // TRUE during a contest battle (read by the battle scripts)

bool8 DittoBugContestActive(void);
bool8 DittoBugContestTakeStep(void);
void DittoBugContestRetirePrompt(void);
void DittoBugContestPickWildMon(u16 *species, u8 *level);
bool8 DittoBugContestEncounterRoll(void);
void DittoBugContestStartBattle(void);
void DittoBugContestEndBattle(void);
const u8 *DittoBugContestAfterBattleScript(void);
bool8 DittoBugContestHandleWhiteOut(void);
void DittoBugContestStoreCandidate(void);

// Script specials
void DittoBugContestCheckEntry(void);
void DittoBugContestWeekdayName(void);
void DittoBugContestBegin(void);
void DittoBugContestAfterBattle(void);
void DittoBugContestKeepNew(void);
void DittoBugContestFinish(void);
void DittoBugContestGateSetup(void);
void DittoBugContestJudge(void);
void DittoBugContestLoadPlace(void);
void DittoBugContestDeliver(void);
void DittoBugContestCleanup(void);
void DittoBugContestPrize(void);

#endif // GUARD_DITTO_BUG_CONTEST_H
