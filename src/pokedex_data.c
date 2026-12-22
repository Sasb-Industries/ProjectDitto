// Project Ditto: the Pokedex's data pages (MOVES, EVOLUTION, TYPES) and its type chart.
// Everything shown is read from the game's own tables, so it cannot disagree with them.
// All memory is allocated when the screen opens and freed when it closes; nothing is saved.
#include "global.h"
#include "battle_main.h"
#include "bg.h"
#include "data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "item.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "palette.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokedex_data.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_summary_screen.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/abilities.h"
#include "constants/battle.h"
#include "constants/daycare.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum { PAGE_MOVES, PAGE_EVOLUTION, PAGE_TYPES, PAGE_COUNT };
enum { LIST_LEVEL, LIST_TMHM, LIST_TUTOR, LIST_EGG, LIST_COUNT };
enum { STATE_DRAW, STATE_FADE_IN, STATE_INPUT, STATE_FADE_OUT };

// Colours of gMenuInfoElements2_Pal, which the type icons need. The pages use the same ones.
#define COL_RED    1
#define COL_GREEN  5
#define COL_GRAY   9
#define COL_PALE   10
#define COL_PINK   12
#define COL_NAVY   13
#define COL_DARK   14
#define COL_WHITE  15

#define ROWS_SHOWN   5
#define MAX_MOVES_LISTED 80
#define MAX_FAMILY   8
#define TAG_SILHOUETTE 0x7A00

struct FamilyMember
{
    u16 species;
    u16 param;
    u8 method;
    u8 depth;
};

struct DexData
{
    u8 mode;
    u8 state;
    u8 page;
    u8 list;
    bool8 caught;
    bool8 showingChart; // the chart was opened over a species' pages
    u16 species;
    u16 cursor;
    u16 scroll;
    u16 count;
    u16 moves[MAX_MOVES_LISTED];
    u16 keys[MAX_MOVES_LISTED]; // the level, or the TM/HM index
    u8 chartAttack;
    u8 chartDefend;
    u8 familyCount;
    struct FamilyMember family[MAX_FAMILY];
    u8 iconIds[MAX_FAMILY];
    u8 typeCount;
    u8 types[NUMBER_OF_MON_TYPES];
    MainCallback vblank;
    u8 tilemap[BG_SCREEN_SIZE];
    u8 text[128];
};

extern const struct Evolution gEvolutionTable[][EVOS_PER_MON];

static EWRAM_DATA struct DexData *sDexData = NULL;

static void Task_DexData(u8 taskId);
static void Draw(void);

static const struct BgTemplate sBgTemplate[] =
{
    { .bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31, .priority = 1 },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    { .bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 30, .height = 20, .paletteNum = 15, .baseBlock = 1 },
    DUMMY_WIN_TEMPLATE
};

static const u16 sSilhouettePal[16] =
{
    0, RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8),
    RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8), RGB(6, 6, 8),
};

static const u8 sText_Moves[] = _("MOVES");
static const u8 sText_Evolution[] = _("EVOLUTION");
static const u8 sText_Types[] = _("TYPES");
static const u8 *const sPageNames[PAGE_COUNT] = {sText_Moves, sText_Evolution, sText_Types};
static const u8 sPageX[PAGE_COUNT + 1] = {2, 46, 116, 158};

static const u8 sText_Level[] = _("LEVEL");
static const u8 sText_TmHm[] = _("TM/HM");
static const u8 sText_Tutor[] = _("TUTOR");
static const u8 sText_Egg[] = _("EGG");
static const u8 *const sListNames[LIST_COUNT] = {sText_Level, sText_TmHm, sText_Tutor, sText_Egg};

static const u8 sText_Lv[] = _("Lv");
static const u8 sText_TM[] = _("TM");
static const u8 sText_HM[] = _("HM");
static const u8 sText_NoMoves[] = _("No moves in this list.");
static const u8 sText_CatchIt[] = _("Catch this POKéMON to see its moves.");
static const u8 sText_Power[] = _("POWER ");
static const u8 sText_Accuracy[] = _("ACCURACY ");
static const u8 sText_PP[] = _("PP ");
static const u8 sText_Dashes[] = _("---");
static const u8 sText_Slash[] = _("/");
static const u8 sText_Buttons[] = _("{L_BUTTON}{R_BUTTON}");

static const u8 sText_Unknown[] = _("?????");
static const u8 sText_NoEvolution[] = _("Does not evolve.");
static const u8 sText_FirstStage[] = _("First stage");
static const u8 sText_EvoLv[] = _("Lv ");
static const u8 sText_EvoUse[] = _("Use ");
static const u8 sText_EvoFriend[] = _("Level up with high friendship");
// EVO_FRIENDSHIP_DAY and _NIGHT split the clock at noon (src/pokemon.c)
static const u8 sText_EvoFriendDay[] = _("High friendship, noon to midnight");
static const u8 sText_EvoFriendNight[] = _("High friendship, midnight to noon");
static const u8 sText_EvoAtkHigher[] = _(", ATTACK above DEFENSE");
static const u8 sText_EvoAtkEqual[] = _(", ATTACK equal to DEFENSE");
static const u8 sText_EvoAtkLower[] = _(", ATTACK below DEFENSE");
static const u8 sText_EvoByChance[] = _(", by chance (set at birth)");
static const u8 sText_EvoShedinja[] = _(", if your party has room");
static const u8 sText_EvoBeauty[] = _("Level up with BEAUTY of ");
static const u8 sText_EvoOrMore[] = _("+");

static const u8 sText_Against[] = _("Attacks against ");
static const u8 sText_4x[] = _("4x");
static const u8 sText_2x[] = _("2x");
static const u8 sText_Half[] = _("1/2");
static const u8 sText_Quarter[] = _("1/4");
static const u8 sText_0x[] = _("0x");
static const u8 sText_1x[] = _("1x");
static const u8 sText_Levitate[] = _("LEVITATE: GROUND does nothing.");
static const u8 sText_VoltAbsorb[] = _("VOLT ABSORB: ELECTR heals it.");
static const u8 sText_WaterAbsorb[] = _("WATER ABSORB: WATER heals it.");
static const u8 sText_FlashFire[] = _("FLASH FIRE: FIRE does nothing.");
static const u8 sText_ThickFat[] = _("THICK FAT: FIRE and ICE do half.");
static const u8 sText_WonderGuard[] = _("WONDER GUARD: only 2x or 4x hits.");
static const u8 sText_With[] = _("With ");

static const u8 sText_TypeChart[] = _("TYPE CHART");
static const u8 sText_Attack[] = _("ATTACK");
static const u8 sText_Defend[] = _("TARGET");

void OpenDexDataScreen(u8 mode, u16 species, bool8 caught)
{
    u32 i;

    sDexData = AllocZeroed(sizeof(*sDexData));
    sDexData->mode = mode;
    sDexData->species = species;
    sDexData->caught = caught;
    sDexData->vblank = gMain.vblankCallback;
    for (i = 0; i < NUMBER_OF_MON_TYPES; i++)
    {
        if (i != TYPE_MYSTERY)
            sDexData->types[sDexData->typeCount++] = i;
    }
    CreateTask(Task_DexData, 0);
}

bool8 IsDexDataScreenActive(void)
{
    return sDexData != NULL;
}

// ---- drawing helpers ----

static void Rect(u32 color, u32 x, u32 y, u32 width, u32 height)
{
    FillWindowPixelRect(0, PIXEL_FILL(color), x, y, width, height);
}

static void Print(u32 font, const u8 *str, u32 x, u32 y, u32 fg)
{
    u8 color[3];

    color[0] = TEXT_COLOR_TRANSPARENT;
    color[1] = fg;
    color[2] = (fg == COL_WHITE) ? COL_DARK : COL_PALE;
    AddTextPrinterParameterized4(0, font, x, y, 0, 0, color, TEXT_SKIP_DRAW, str);
}

static u8 *AppendNumber(u8 *dest, u32 value)
{
    return ConvertIntToDecimalStringN(dest, value, STR_CONV_MODE_LEFT_ALIGN, 4);
}

static void TypeIcon(u32 type, u32 x, u32 y)
{
    BlitMenuInfoIcon(0, type + 1, x, y);
}

// Physical, special or status: a small box beside the type icon, lettered as on the summary screen.
static void CategoryIcon(u32 category, u32 x, u32 y)
{
    static const u8 colors[] =
    {
        [MOVE_CATEGORY_PHYSICAL] = COL_RED,
        [MOVE_CATEGORY_SPECIAL] = COL_NAVY,
        [MOVE_CATEGORY_STATUS] = COL_GRAY,
    };
    const u8 *name = gMoveCategoryNames[category];

    Rect(colors[category], x, y, 24, 12);
    Print(FONT_SMALL, name, x + (24 - GetStringWidth(FONT_SMALL, name, 0)) / 2, y, COL_WHITE);
}

// ---- MOVES ----

static void AddMove(u16 move, u16 key)
{
    if (sDexData->count < MAX_MOVES_LISTED)
    {
        sDexData->moves[sDexData->count] = move;
        sDexData->keys[sDexData->count] = key;
        sDexData->count++;
    }
}

static void AddMoveOnce(u16 move)
{
    u32 i;

    for (i = 0; i < sDexData->count; i++)
    {
        if (sDexData->moves[i] == move)
            return;
    }
    AddMove(move, 0);
}

// The species an egg of this one hatches as: the start of its evolution line
static u16 GetFirstStage(u16 species)
{
    u32 step, i, j;

    for (step = 0; step < EVOS_PER_MON; step++)
    {
        for (i = 1; i < NUM_SPECIES; i++)
        {
            for (j = 0; j < EVOS_PER_MON; j++)
            {
                if (gEvolutionTable[i][j].method && gEvolutionTable[i][j].targetSpecies == species)
                    break;
            }
            if (j != EVOS_PER_MON)
                break;
        }
        if (i == NUM_SPECIES)
            break;
        species = i;
    }
    return species;
}

static void AddEggMoves(u16 species)
{
    u16 moves[EGG_MOVES_ARRAY_COUNT * 2];
    u32 i, count;

    count = DittoGetEggMoves(species, moves, ARRAY_COUNT(moves));
    for (i = 0; i < count; i++)
        AddMoveOnce(moves[i]);
}

static void BuildMoveList(void)
{
    u32 i;
    u16 species = sDexData->species;

    sDexData->count = 0;
    sDexData->cursor = 0;
    sDexData->scroll = 0;
    switch (sDexData->list)
    {
    case LIST_LEVEL:
        for (i = 0; gLevelUpLearnsets[species][i] != LEVEL_UP_END; i++)
            AddMove(gLevelUpLearnsets[species][i] & LEVEL_UP_MOVE_ID, gLevelUpLearnsets[species][i] >> 9);
        break;
    case LIST_TMHM:
        for (i = 0; i < NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES; i++)
        {
            if (CanSpeciesLearnTMHM(species, i))
                AddMove(ItemIdToBattleMoveId(TMHM_INDEX_TO_ITEM(i)), i);
        }
        break;
    case LIST_TUTOR:
        for (i = 0; i < DEX_TUTOR_COUNT; i++)
        {
            if (DittoCanSpeciesLearnTutor(species, i))
                AddMoveOnce(DittoGetTutorMoveById(i));
        }
        break;
    case LIST_EGG:
        species = GetFirstStage(species);
        AddEggMoves(species);
        // without its incense the family hatches one stage up (src/daycare.c)
        if (species == SPECIES_AZURILL)
            AddEggMoves(SPECIES_MARILL);
        if (species == SPECIES_WYNAUT)
            AddEggMoves(SPECIES_WOBBUFFET);
        if (species == SPECIES_PICHU)
            AddMoveOnce(MOVE_VOLT_TACKLE); // a parent holding a LIGHT BALL
        break;
    }
}

static void DrawMoveRow(u32 index, u32 y)
{
    u16 move = sDexData->moves[index];
    u32 key = sDexData->keys[index];
    u8 *str = sDexData->text;

    if (index == sDexData->cursor)
        Rect(COL_PALE, 2, y, 236, 13);
    if (sDexData->list == LIST_LEVEL)
    {
        str = StringCopy(str, sText_Lv);
        AppendNumber(str, key);
        Print(FONT_NARROW, sDexData->text, 8, y, COL_DARK);
    }
    else if (sDexData->list == LIST_TMHM)
    {
        bool32 hm = key >= NUM_TECHNICAL_MACHINES;

        str = StringCopy(str, hm ? sText_HM : sText_TM);
        ConvertIntToDecimalStringN(str, hm ? key - NUM_TECHNICAL_MACHINES + 1 : key + 1, STR_CONV_MODE_LEADING_ZEROS, 2);
        Print(FONT_NARROW, sDexData->text, 8, y, COL_DARK);
    }
    Print(FONT_NARROW, gMoveNames[move], 40, y, COL_DARK);
    TypeIcon(gBattleMoves[move].type, 128, y);
    CategoryIcon(gBattleMoves[move].category, 164, y);
}

static void DrawMoveDetail(u16 move)
{
    const struct BattleMove *info = &gBattleMoves[move];
    u8 *str;

    str = StringCopy(sDexData->text, sText_Power);
    if (info->power < 2)
        StringCopy(str, sText_Dashes);
    else
        AppendNumber(str, info->power);
    Print(FONT_NARROW, sDexData->text, 8, 99, COL_DARK);
    str = StringCopy(sDexData->text, sText_Accuracy);
    if (info->accuracy == 0)
        StringCopy(str, sText_Dashes);
    else
        AppendNumber(str, info->accuracy);
    Print(FONT_NARROW, sDexData->text, 70, 99, COL_DARK);
    str = StringCopy(sDexData->text, sText_PP);
    AppendNumber(str, info->pp);
    Print(FONT_NARROW, sDexData->text, 150, 99, COL_DARK);
    Print(FONT_NARROW, gMoveDescriptionPointers[move - 1], 8, 112, COL_DARK);
}

static void DrawMovesPage(void)
{
    u32 i;
    u8 *str;

    if (!sDexData->caught)
    {
        Print(FONT_NORMAL, sText_CatchIt, 16, 72, COL_DARK);
        return;
    }
    Rect(COL_NAVY, 0, 16, 240, 16);
    for (i = 0; i < LIST_COUNT; i++)
    {
        u32 x = 4 + i * 44;

        Rect(i == sDexData->list ? COL_PINK : COL_GREEN, x, 18, 42, 12);
        Print(FONT_NARROW, sListNames[i], x + (42 - GetStringWidth(FONT_NARROW, sListNames[i], 0)) / 2, 17, COL_WHITE);
    }
    Print(FONT_SMALL, sText_Buttons, 179, 18, COL_WHITE);
    Rect(COL_GRAY, 0, 98, 240, 1);
    if (sDexData->count == 0)
    {
        Print(FONT_NARROW, sText_NoMoves, 8, 34, COL_DARK);
        return;
    }
    str = AppendNumber(sDexData->text, sDexData->cursor + 1);
    str = StringCopy(str, sText_Slash);
    AppendNumber(str, sDexData->count);
    Print(FONT_SMALL, sDexData->text, 236 - GetStringWidth(FONT_SMALL, sDexData->text, 0), 18, COL_WHITE);
    for (i = 0; i < ROWS_SHOWN && sDexData->scroll + i < sDexData->count; i++)
        DrawMoveRow(sDexData->scroll + i, 33 + i * 13);
    DrawMoveDetail(sDexData->moves[sDexData->cursor]);
}

// ---- EVOLUTION ----

static void AddFamily(u16 species, u8 method, u16 param, u8 depth)
{
    u32 i;

    if (sDexData->familyCount >= MAX_FAMILY || depth > 3)
        return;
    sDexData->family[sDexData->familyCount].species = species;
    sDexData->family[sDexData->familyCount].method = method;
    sDexData->family[sDexData->familyCount].param = param;
    sDexData->family[sDexData->familyCount].depth = depth;
    sDexData->familyCount++;
    for (i = 0; i < EVOS_PER_MON; i++)
    {
        const struct Evolution *evo = &gEvolutionTable[species][i];

        if (evo->method && evo->targetSpecies != SPECIES_NONE)
            AddFamily(evo->targetSpecies, evo->method, evo->param, depth + 1);
    }
}

static void DescribeEvolution(u8 *str, u8 method, u16 param)
{
    switch (method)
    {
    case EVO_FRIENDSHIP:
        StringCopy(str, sText_EvoFriend);
        return;
    case EVO_FRIENDSHIP_DAY:
        StringCopy(str, sText_EvoFriendDay);
        return;
    case EVO_FRIENDSHIP_NIGHT:
        StringCopy(str, sText_EvoFriendNight);
        return;
    case EVO_ITEM:
        str = StringCopy(str, sText_EvoUse);
        StringCopy(str, GetItemName(param));
        return;
    case EVO_BEAUTY:
        str = StringCopy(str, sText_EvoBeauty);
        str = AppendNumber(str, param);
        StringCopy(str, sText_EvoOrMore);
        return;
    }
    str = StringCopy(str, sText_EvoLv);
    str = AppendNumber(str, param);
    switch (method)
    {
    case EVO_LEVEL_ATK_GT_DEF:
        StringCopy(str, sText_EvoAtkHigher);
        break;
    case EVO_LEVEL_ATK_EQ_DEF:
        StringCopy(str, sText_EvoAtkEqual);
        break;
    case EVO_LEVEL_ATK_LT_DEF:
        StringCopy(str, sText_EvoAtkLower);
        break;
    case EVO_LEVEL_SILCOON:
    case EVO_LEVEL_CASCOON:
        StringCopy(str, sText_EvoByChance);
        break;
    case EVO_LEVEL_SHEDINJA:
        StringCopy(str, sText_EvoShedinja);
        break;
    }
}

static bool32 IsSeen(u16 species)
{
    return GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_SEEN);
}

static void DestroyIcons(void)
{
    u32 i;

    for (i = 0; i < MAX_FAMILY; i++)
    {
        if (sDexData->iconIds[i] != 0)
        {
            FreeAndDestroyMonIconSprite(&gSprites[sDexData->iconIds[i] - 1]);
            sDexData->iconIds[i] = 0;
        }
    }
}

static void DrawEvolutionPage(void)
{
    u32 i;

    for (i = 0; i < sDexData->familyCount; i++)
    {
        const struct FamilyMember *member = &sDexData->family[i];
        u32 y = 16 + i * 24;
        u32 x = member->depth * 20;
        bool32 seen = IsSeen(member->species);
        u8 spriteId;

        if (member->species == sDexData->species)
            Rect(COL_PALE, 0, y, 240, 24);
        spriteId = CreateMonIcon(member->species, SpriteCallbackDummy, x + 18, y + 7, 7 - i, 0, TRUE);
        gSprites[spriteId].oam.priority = 0;
        if (!seen)
            gSprites[spriteId].oam.paletteNum = IndexOfSpritePaletteTag(TAG_SILHOUETTE);
        sDexData->iconIds[i] = spriteId + 1;
        Print(FONT_NARROW, seen ? gSpeciesNames[member->species] : sText_Unknown, x + 38, y - 1, COL_DARK);
        if (member->depth != 0)
            DescribeEvolution(sDexData->text, member->method, member->param);
        else
            StringCopy(sDexData->text, sDexData->familyCount == 1 ? sText_NoEvolution : sText_FirstStage);
        Print(FONT_NARROW, sDexData->text, x + 38, y + 9, COL_NAVY);
    }
}

// ---- TYPES ----

// Damage of an attacking type against a pair of types, in quarters (4 is normal damage)
static u32 Effectiveness(u8 attack, u8 type1, u8 type2)
{
    u32 i, quarters = 4;

    for (i = 0; TYPE_EFFECT_ATK_TYPE(i) != TYPE_ENDTABLE; i += 3)
    {
        if (TYPE_EFFECT_ATK_TYPE(i) != attack) // also skips the Foresight marker
            continue;
        if (TYPE_EFFECT_DEF_TYPE(i) == type1)
            quarters = quarters * TYPE_EFFECT_MULTIPLIER(i) / 10;
        if (TYPE_EFFECT_DEF_TYPE(i) == type2 && type1 != type2)
            quarters = quarters * TYPE_EFFECT_MULTIPLIER(i) / 10;
    }
    return quarters;
}

static const u8 *GetAbilityNote(u8 ability)
{
    switch (ability)
    {
    case ABILITY_LEVITATE:     return sText_Levitate;
    case ABILITY_VOLT_ABSORB:  return sText_VoltAbsorb;
    case ABILITY_WATER_ABSORB: return sText_WaterAbsorb;
    case ABILITY_FLASH_FIRE:   return sText_FlashFire;
    case ABILITY_THICK_FAT:    return sText_ThickFat;
    case ABILITY_WONDER_GUARD: return sText_WonderGuard;
    }
    return NULL;
}

static void DrawTypesPage(void)
{
    static const u8 sGroups[] = {16, 8, 2, 1, 0};
    static const u8 *const sGroupNames[] = {sText_4x, sText_2x, sText_Half, sText_Quarter, sText_0x};
    static const u8 sGroupColors[] = {COL_GREEN, COL_GREEN, COL_RED, COL_RED, COL_DARK};
    u32 type1 = gSpeciesInfo[sDexData->species].types[0];
    u32 type2 = gSpeciesInfo[sDexData->species].types[1];
    u32 group, i, x, y, width;
    u8 *str;

    str = StringCopy(sDexData->text, sText_Against);
    StringCopy(str, gSpeciesNames[sDexData->species]);
    Print(FONT_NARROW, sDexData->text, 4, 18, COL_DARK);
    width = GetStringWidth(FONT_NARROW, sDexData->text, 0);
    TypeIcon(type1, width + 12, 19);
    if (type2 != type1)
        TypeIcon(type2, width + 46, 19);
    Rect(COL_GRAY, 0, 33, 240, 1);

    y = 36;
    for (group = 0; group < ARRAY_COUNT(sGroups); group++)
    {
        x = 34;
        for (i = 0; i < sDexData->typeCount; i++)
        {
            if (Effectiveness(sDexData->types[i], type1, type2) != sGroups[group])
                continue;
            if (x == 34)
            {
                Rect(sGroupColors[group], 4, y, 26, 12);
                Print(FONT_NARROW, sGroupNames[group], 17 - GetStringWidth(FONT_NARROW, sGroupNames[group], 0) / 2, y - 1, COL_WHITE);
            }
            else if (x > 206)
            {
                x = 34;
                y += 13;
            }
            TypeIcon(sDexData->types[i], x, y);
            x += 34;
        }
        if (x != 34)
            y += 15;
    }

    // The abilities that change the table above
    y = 134;
    for (i = 0; i < 2; i++)
    {
        u8 ability = gSpeciesInfo[sDexData->species].abilities[i];
        const u8 *note = GetAbilityNote(ability);

        if (note == NULL || (i == 1 && ability == gSpeciesInfo[sDexData->species].abilities[0]))
            continue;
        // a species with two abilities only has it some of the time
        if (gSpeciesInfo[sDexData->species].abilities[1] != ABILITY_NONE
         && gSpeciesInfo[sDexData->species].abilities[1] != gSpeciesInfo[sDexData->species].abilities[0])
        {
            str = StringCopy(sDexData->text, sText_With);
            StringCopy(str, note);
        }
        else
        {
            StringCopy(sDexData->text, note);
        }
        Print(FONT_NARROW, sDexData->text, 4, y, COL_NAVY);
        y += 13;
    }
}

// ---- TYPE CHART ----

#define CHART_X 18
#define CHART_Y 34
#define CELL_W  10
#define CELL_H  7

// 3x5 glyphs, a row of three bits from the top row down: A-Z, 0-9, '.'
static const u16 sTiny[] =
{
    0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x126A, // A-J
    0x5BAD, 0x4927, 0x5FED, 0x6B6D, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, // K-T
    0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7,                                 // U-Z
    0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, // 0-9
};

static void TinyChar(u32 index, u32 x, u32 y, u32 color)
{
    u32 row, col;

    for (row = 0; row < 5; row++)
    {
        for (col = 0; col < 3; col++)
        {
            if (sTiny[index] & (1 << (14 - row * 3 - col)))
                Rect(color, x + col, y + row, 1, 1);
        }
    }
}

// The first three letters of a type's name, across or stacked
static void TinyTypeName(u32 type, u32 x, u32 y, bool32 stacked, u32 color)
{
    u32 i;

    for (i = 0; i < 3 && gTypeNames[type][i] != EOS; i++)
    {
        u8 c = gTypeNames[type][i];

        if (c >= CHAR_A && c <= CHAR_Z)
            TinyChar(c - CHAR_A, stacked ? x : x + i * 4, stacked ? y + i * 6 : y, color);
    }
}

static void DrawCell(u32 attack, u32 defend, u32 x, u32 y)
{
    u32 value = Effectiveness(attack, defend, defend);

    if (value == 8)
    {
        Rect(COL_GREEN, x, y, CELL_W - 1, CELL_H - 1);
        TinyChar(26 + 2, x + 3, y, COL_DARK);
    }
    else if (value == 2)
    {
        Rect(COL_RED, x, y, CELL_W - 1, CELL_H - 1);
        Rect(COL_WHITE, x + 2, y + 4, 1, 1); // ".5"
        TinyChar(26 + 5, x + 4, y, COL_WHITE);
    }
    else if (value == 0)
    {
        Rect(COL_DARK, x, y, CELL_W - 1, CELL_H - 1);
        TinyChar(26 + 0, x + 3, y, COL_WHITE);
    }
}

static void DrawChartLabels(u32 attack, u32 defend)
{
    bool32 onRow = (attack == sDexData->chartAttack);
    bool32 onColumn = (defend == sDexData->chartDefend);

    Rect(onColumn ? COL_PINK : COL_WHITE, CHART_X + defend * CELL_W, 16, CELL_W - 1, 17);
    TinyTypeName(sDexData->types[defend], CHART_X + 3 + defend * CELL_W, 16, TRUE, onColumn ? COL_WHITE : COL_DARK);
    Rect(onRow ? COL_PINK : COL_WHITE, 0, CHART_Y + attack * CELL_H, CHART_X - 2, CELL_H - 1);
    TinyTypeName(sDexData->types[attack], 3, CHART_Y + attack * CELL_H, FALSE, onRow ? COL_WHITE : COL_DARK);
}

static void DrawCellBorder(u32 attack, u32 defend, u32 color)
{
    u32 x = CHART_X - 1 + defend * CELL_W;
    u32 y = CHART_Y - 1 + attack * CELL_H;

    Rect(color, x, y, CELL_W + 1, 1);
    Rect(color, x, y + CELL_H, CELL_W + 1, 1);
    Rect(color, x, y, 1, CELL_H + 1);
    Rect(color, x + CELL_W, y, 1, CELL_H + 1);
}

static void DrawChartPanel(void)
{
    u32 attack = sDexData->types[sDexData->chartAttack];
    u32 defend = sDexData->types[sDexData->chartDefend];
    u32 value = Effectiveness(attack, defend, defend);
    const u8 *mult = value == 8 ? sText_2x : value == 2 ? sText_Half : value == 0 ? sText_0x : sText_1x;

    TypeIcon(attack, 204, 48);
    TypeIcon(defend, 204, 82);
    Rect(value == 8 ? COL_GREEN : value == 2 ? COL_RED : value == 0 ? COL_DARK : COL_NAVY, 204, 104, 32, 16);
    Print(FONT_NORMAL, mult, 220 - GetStringWidth(FONT_NORMAL, mult, 0) / 2, 104, COL_WHITE);
}

static void DrawChartPage(void)
{
    u32 a, d, n = sDexData->typeCount;

    Rect(COL_NAVY, 0, 0, 240, 15);
    Print(FONT_NARROW, sText_TypeChart, 6, 1, COL_WHITE);
    for (a = 0; a <= n; a++)
        Rect(COL_GRAY, CHART_X - 1, CHART_Y - 1 + a * CELL_H, n * CELL_W + 1, 1);
    for (d = 0; d <= n; d++)
        Rect(COL_GRAY, CHART_X - 1 + d * CELL_W, CHART_Y - 1, 1, n * CELL_H + 1);
    for (a = 0; a < n; a++)
    {
        DrawChartLabels(a, a);
        for (d = 0; d < n; d++)
            DrawCell(sDexData->types[a], sDexData->types[d], CHART_X + d * CELL_W, CHART_Y + a * CELL_H);
    }
    DrawCellBorder(sDexData->chartAttack, sDexData->chartDefend, COL_PINK);
    Print(FONT_SMALL, sText_Attack, 204, 34, COL_DARK);
    Print(FONT_SMALL, sText_Defend, 204, 68, COL_DARK);
    DrawChartPanel();
}

// Redraws only what a move of the chart's cursor changes; the whole grid is too slow for that
static void MoveChartCursor(u32 attack, u32 defend)
{
    u32 oldAttack = sDexData->chartAttack;
    u32 oldDefend = sDexData->chartDefend;

    DrawCellBorder(oldAttack, oldDefend, COL_GRAY);
    sDexData->chartAttack = attack;
    sDexData->chartDefend = defend;
    DrawChartLabels(oldAttack, oldDefend);
    DrawChartLabels(attack, defend);
    DrawCellBorder(attack, defend, COL_PINK);
    DrawChartPanel();
    CopyWindowToVram(0, COPYWIN_GFX);
}

// ---- the screen ----

static void DrawHeader(void)
{
    u32 i;

    Rect(COL_NAVY, 0, 0, 240, 16);
    for (i = 0; i < PAGE_COUNT; i++)
    {
        u32 width = sPageX[i + 1] - sPageX[i] - 2;

        Rect(i == sDexData->page ? COL_PINK : COL_GREEN, sPageX[i], 1, width, 14);
        Print(FONT_NARROW, sPageNames[i], sPageX[i] + (width - GetStringWidth(FONT_NARROW, sPageNames[i], 0)) / 2, 1, COL_WHITE);
    }
    Print(FONT_NARROW, gSpeciesNames[sDexData->species], 236 - GetStringWidth(FONT_NARROW, gSpeciesNames[sDexData->species], 0), 1, COL_WHITE);
}

static void Draw(void)
{
    DestroyIcons();
    FillWindowPixelBuffer(0, PIXEL_FILL(COL_WHITE));
    if (sDexData->mode == DEXDATA_CHART || sDexData->showingChart)
    {
        DrawChartPage();
    }
    else
    {
        DrawHeader();
        switch (sDexData->page)
        {
        case PAGE_MOVES:
            DrawMovesPage();
            break;
        case PAGE_EVOLUTION:
            DrawEvolutionPage();
            break;
        case PAGE_TYPES:
            DrawTypesPage();
            break;
        }
    }
    CopyWindowToVram(0, COPYWIN_GFX);
}

static void Setup(void)
{
    static const struct SpritePalette sSilhouette = {sSilhouettePal, TAG_SILHOUETTE};

    SetVBlankCallback(NULL);
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 0;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplate, ARRAY_COUNT(sBgTemplate));
    SetBgTilemapBuffer(0, sDexData->tilemap);
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    LoadPalette(gMenuInfoElements2_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    FillPalette(RGB_WHITE, 0, PLTT_SIZEOF(1));
    LoadMonIconPalettes();
    LoadSpritePalette(&sSilhouette);
    PutWindowTilemap(0);
    CopyBgTilemapBufferToVram(0);
    if (sDexData->mode == DEXDATA_ENTRY)
    {
        AddFamily(GetFirstStage(sDexData->species), 0, 0, 0);
        if (sDexData->caught)
            BuildMoveList();
    }
}

static void Teardown(void)
{
    DestroyIcons();
    FreeMonIconPalettes();
    FreeSpritePaletteByTag(TAG_SILHOUETTE);
    gReservedSpritePaletteCount = 8;
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(0);
    FREE_AND_SET_NULL(sDexData);
}

static void MoveCursor(s32 delta)
{
    sDexData->cursor = (sDexData->cursor + sDexData->count + delta) % sDexData->count;
    if (sDexData->cursor < sDexData->scroll)
        sDexData->scroll = sDexData->cursor;
    else if (sDexData->cursor >= sDexData->scroll + ROWS_SHOWN)
        sDexData->scroll = sDexData->cursor - ROWS_SHOWN + 1;
}

// Returns TRUE when the screen is to close
static bool32 HandleInput(void)
{
    u32 n = sDexData->typeCount;
    s32 turn = 0;

    if (sDexData->mode == DEXDATA_CHART || sDexData->showingChart)
    {
        u32 attack = sDexData->chartAttack;
        u32 defend = sDexData->chartDefend;

        if (JOY_NEW(B_BUTTON))
        {
            if (!sDexData->showingChart)
                return TRUE;
            sDexData->showingChart = FALSE;
            PlaySE(SE_SELECT);
            Draw();
            return FALSE;
        }
        if (JOY_REPEAT(DPAD_UP))
            attack = (attack + n - 1) % n;
        else if (JOY_REPEAT(DPAD_DOWN))
            attack = (attack + 1) % n;
        else if (JOY_REPEAT(DPAD_LEFT))
            defend = (defend + n - 1) % n;
        else if (JOY_REPEAT(DPAD_RIGHT))
            defend = (defend + 1) % n;
        else
            return FALSE;
        PlaySE(SE_SELECT);
        MoveChartCursor(attack, defend);
        return FALSE;
    }

    if (JOY_NEW(B_BUTTON))
        return TRUE;
    if (JOY_NEW(SELECT_BUTTON))
    {
        sDexData->showingChart = TRUE;
    }
    else if (JOY_NEW(DPAD_LEFT) && sDexData->page > 0)
    {
        sDexData->page--;
    }
    else if (JOY_NEW(DPAD_RIGHT) && sDexData->page < PAGE_COUNT - 1)
    {
        sDexData->page++;
    }
    else if (sDexData->page == PAGE_MOVES && sDexData->caught)
    {
        if (JOY_NEW(A_BUTTON | R_BUTTON))
            turn = 1;
        else if (JOY_NEW(L_BUTTON))
            turn = LIST_COUNT - 1;

        if (turn != 0)
        {
            sDexData->list = (sDexData->list + turn) % LIST_COUNT;
            BuildMoveList();
        }
        else if (JOY_REPEAT(DPAD_UP) && sDexData->count != 0)
            MoveCursor(-1);
        else if (JOY_REPEAT(DPAD_DOWN) && sDexData->count != 0)
            MoveCursor(1);
        else
            return FALSE;
    }
    else
    {
        return FALSE;
    }
    PlaySE(SE_DEX_PAGE);
    Draw();
    return FALSE;
}

static void Task_DexData(u8 taskId)
{
    switch (sDexData->state)
    {
    case STATE_DRAW:
        Setup();
        Draw();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(sDexData->vblank);
        sDexData->state++;
        break;
    case STATE_FADE_IN:
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        ShowBg(0);
        if (!gPaletteFade.active)
            sDexData->state++;
        break;
    case STATE_INPUT:
        if (HandleInput())
        {
            PlaySE(SE_PC_OFF);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sDexData->state++;
        }
        break;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
        {
            Teardown();
            DestroyTask(taskId);
        }
        break;
    }
}
