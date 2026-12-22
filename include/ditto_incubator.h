#ifndef GUARD_DITTO_INCUBATOR_H
#define GUARD_DITTO_INCUBATOR_H

// Project Ditto: the Pokemon Centers' shared egg incubator.

u16 DittoHasRoomForEgg(void);
u16 DittoEggWentToPC(void);
u8 DittoGiveEggMon(struct Pokemon *egg);
void DittoIncubatorTick(u8 cyclesToSubtract);
bool8 DittoIncubatorTryHatch(void);

#endif // GUARD_DITTO_INCUBATOR_H
