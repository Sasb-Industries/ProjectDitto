#include "global.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "ditto_incubator.h"
#include "event_data.h"
#include "pokemon_storage_system.h"
#include "pokemon.h"
#include "string_util.h"
#include "strings.h"
#include "constants/pokemon.h"

// Project Ditto: six eggs, shared by every Pokemon Center. They count steps with the eggs in the
// party (TryProduceOrHatchEgg in daycare.c). A finished egg hatches in the field as soon as the party
// has room; until then it waits here.

static bool8 sEggSentToIncubator;
static EWRAM_DATA bool8 sEggSentToPC = FALSE;

static bool8 IsSlotFull(u32 slot)
{
    return GetBoxMonData(&gSaveBlock1Ptr->incubator[slot], MON_DATA_SANITY_HAS_SPECIES);
}

static u32 CountEggs(void)
{
    u32 i, count = 0;

    for (i = 0; i < DITTO_INCUBATOR_SIZE; i++)
    {
        if (IsSlotFull(i))
            count++;
    }
    return count;
}

static bool8 StoreEgg(struct Pokemon *egg)
{
    u32 i;

    for (i = 0; i < DITTO_INCUBATOR_SIZE; i++)
    {
        if (!IsSlotFull(i))
        {
            gSaveBlock1Ptr->incubator[i] = egg->box;
            gSaveBlock1Ptr->incubatorReady &= ~(1 << i);
            return TRUE;
        }
    }
    return FALSE;
}

// Moves the egg in `slot` to the end of the party, which must have room. Returns its party slot.
static u8 MoveEggToParty(u32 slot)
{
    u8 partyId = CalculatePlayerPartyCount();

    BoxMonToMon(&gSaveBlock1Ptr->incubator[slot], &gPlayerParty[partyId]);
    ZeroBoxMonData(&gSaveBlock1Ptr->incubator[slot]);
    gSaveBlock1Ptr->incubatorReady &= ~(1 << slot);
    CalculatePlayerPartyCount();
    return partyId;
}

// The shared way to hand the player an egg: the party, else the incubator, else the PC.
// MON_CANT_GIVE only if all three are full.
u8 DittoGiveEggMon(struct Pokemon *egg)
{
    u8 given;

    sEggSentToIncubator = FALSE;
    sEggSentToPC = FALSE;
    if (CalculatePlayerPartyCount() < PARTY_SIZE)
    {
        gPlayerParty[gPlayerPartyCount] = *egg;
        CalculatePlayerPartyCount();
        return MON_GIVEN_TO_PARTY;
    }
    if (StoreEgg(egg))
    {
        sEggSentToIncubator = TRUE;
        return MON_GIVEN_TO_INCUBATOR;
    }
    given = GiveMonToPlayer(egg);
    sEggSentToPC = (given == MON_GIVEN_TO_PC);
    return given;
}

// Called once per egg cycle, as for the eggs in the party.
void DittoIncubatorTick(u8 cyclesToSubtract)
{
    u32 i;

    for (i = 0; i < DITTO_INCUBATOR_SIZE; i++)
    {
        struct BoxPokemon *egg = &gSaveBlock1Ptr->incubator[i];
        u32 cycles;

        if (!IsSlotFull(i) || GetBoxMonData(egg, MON_DATA_SANITY_IS_BAD_EGG))
            continue;

        cycles = GetBoxMonData(egg, MON_DATA_FRIENDSHIP);
        if (cycles == 0)
        {
            gSaveBlock1Ptr->incubatorReady |= 1 << i;
        }
        else
        {
            cycles -= (cycles >= cyclesToSubtract) ? cyclesToSubtract : 1;
            SetBoxMonData(egg, MON_DATA_FRIENDSHIP, &cycles);
        }
    }
}

// On a step: moves one finished egg into the party to hatch (gSpecialVar_0x8004 is its slot).
bool8 DittoIncubatorTryHatch(void)
{
    u32 i;

    // The Pike and Pyramid restore the party afterwards, which would lose the egg.
    if (gSaveBlock1Ptr->incubatorReady == 0 || InBattlePike() || InBattlePyramid_())
        return FALSE;
    if (CalculatePlayerPartyCount() >= PARTY_SIZE)
        return FALSE;

    for (i = 0; i < DITTO_INCUBATOR_SIZE; i++)
    {
        if ((gSaveBlock1Ptr->incubatorReady & (1 << i)) && IsSlotFull(i))
        {
            gSpecialVar_0x8004 = MoveEggToParty(i);
            return TRUE;
        }
    }
    return FALSE;
}

// The nth egg in the incubator, or DITTO_INCUBATOR_SIZE.
static u32 NthEggSlot(u32 n)
{
    u32 i;

    for (i = 0; i < DITTO_INCUBATOR_SIZE; i++)
    {
        if (IsSlotFull(i) && n-- == 0)
            return i;
    }
    return DITTO_INCUBATOR_SIZE;
}

u16 DittoIncubatorEggCount(void)
{
    return CountEggs();
}

u16 DittoIncubatorAnyReady(void)
{
    return gSaveBlock1Ptr->incubatorReady != 0;
}

u16 DittoHasRoomForEgg(void)
{
    return CalculatePlayerPartyCount() < PARTY_SIZE || CountEggs() < DITTO_INCUBATOR_SIZE
        || CheckFreePokemonStorageSpace();
}

u16 DittoEggWentToIncubator(void)
{
    bool8 sent = sEggSentToIncubator;

    sEggSentToIncubator = FALSE;
    return sent;
}

u16 DittoEggWentToPC(void)
{
    bool8 sent = sEggSentToPC;

    sEggSentToPC = FALSE;
    return sent;
}

u16 DittoPartyHasEgg(void)
{
    u32 i;

    for (i = 0; i < CalculatePlayerPartyCount(); i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            return TRUE;
    }
    return FALSE;
}

// gSpecialVar_0x8004: the party slot picked. Only eggs go in, so the last usable Pokemon never can.
u16 DittoIncubatorPutIn(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];

    if (!GetMonData(mon, MON_DATA_IS_EGG) || !StoreEgg(mon))
        return FALSE;

    ZeroMonData(mon);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    return TRUE;
}

// gSpecialVar_0x8005: which egg in the list was picked. Buffers how close it is in gStringVar4,
// in the summary screen's words, and leaves its incubator slot in gSpecialVar_0x8006.
void DittoIncubatorLook(void)
{
    u32 slot = NthEggSlot(gSpecialVar_0x8005);
    struct BoxPokemon *egg;
    u32 cycles;
    const u8 *text;

    gSpecialVar_0x8006 = slot;
    if (slot == DITTO_INCUBATOR_SIZE)
        return;

    egg = &gSaveBlock1Ptr->incubator[slot];
    cycles = GetBoxMonData(egg, MON_DATA_FRIENDSHIP);
    if (GetBoxMonData(egg, MON_DATA_SANITY_IS_BAD_EGG))
        text = gText_EggWillTakeALongTime;
    else if (cycles <= 5)
        text = gText_EggAboutToHatch;
    else if (cycles <= 10)
        text = gText_EggWillHatchSoon;
    else if (cycles <= 40)
        text = gText_EggWillTakeSomeTime;
    else
        text = gText_EggWillTakeALongTime;
    StringCopy(gStringVar4, text);
}

// Takes out the egg in slot gSpecialVar_0x8006. 0: the party is full. 1: taken. 2: taken and finished,
// so it hatches now (gSpecialVar_0x8004 is its party slot).
u16 DittoIncubatorTakeOut(void)
{
    u32 slot = gSpecialVar_0x8006;
    bool8 ready;

    if (slot >= DITTO_INCUBATOR_SIZE || !IsSlotFull(slot) || CalculatePlayerPartyCount() >= PARTY_SIZE)
        return 0;

    ready = (gSaveBlock1Ptr->incubatorReady >> slot) & 1;
    gSpecialVar_0x8004 = MoveEggToParty(slot);
    return ready ? 2 : 1;
}

#ifdef DITTO_TEST_HOOKS
// Where the tests find these in SaveBlock1, so that appending to the struct moves nothing by hand.
const u32 gDittoTestRoute5StepsOffset = offsetof(struct SaveBlock1, route5Daycare.steps);
const u32 gDittoTestIncubatorOffset = offsetof(struct SaveBlock1, incubator);
const u32 gDittoTestDaycareOffset = offsetof(struct SaveBlock1, daycare);
const u32 gDittoTestTowerOffset = offsetof(struct SaveBlock1, dittoTower);
const u32 gDittoTestBerryTreesOffset = offsetof(struct SaveBlock1, berryTrees);
const u32 gDittoTestStepCounterOffset = offsetof(struct SaveBlock1, daycare.stepCounter);
#endif
