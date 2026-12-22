#ifndef GUARD_DITTO_TRAINER_TOWER_H
#define GUARD_DITTO_TRAINER_TOWER_H

// Project Ditto: FireRed's Trainer Tower on Seven Island (src/ditto_trainer_tower.c).

extern u8 gDittoTowerBattle; // TRUE during a tower battle (read by the battle scripts)

void DittoTrainerTower(void); // special, VAR_0x8004 picks the function
void DittoTowerResumeBattleTimer(void);
bool32 DittoTowerHandleWhiteOut(void);
u8 DittoTowerOpponentClass(void);
u8 DittoTowerOpponentPic(void);
void DittoTowerOpponentName(u8 *dest);
void DittoTowerOpponentSpeech(u8 *dest, bool32 playerWon);

#endif // GUARD_DITTO_TRAINER_TOWER_H
