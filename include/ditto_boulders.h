#ifndef GUARD_DITTO_BOULDERS_H
#define GUARD_DITTO_BOULDERS_H

// Project Ditto: Strength boulders that fall through holes (Seafoam Islands). See src/ditto_boulders.c.

struct ObjectEvent;

bool8 DittoBoulderCanEnterHole(struct ObjectEvent *boulder, s16 x, s16 y);
void DittoBoulderCheckFall(struct ObjectEvent *boulder);
void DittoBoulderCheckSwitch(struct ObjectEvent *boulder);

#endif // GUARD_DITTO_BOULDERS_H
