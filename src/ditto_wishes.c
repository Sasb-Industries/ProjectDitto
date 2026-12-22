// Project Ditto: the list of Jirachi's seven wishes, opened from the STAR CHART
// (data/scripts/ditto_wishes.inc). `special DittoShowWishList` then `waitstate`: VAR_RESULT is the
// wish chosen (0 to 6), or 7 for CLOSE or the B button.
#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "list_menu.h"
#include "menu.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/flags.h"
#include "constants/ditto_johto_story.h"
#include "constants/songs.h"

#define WISH_COUNT 7
#define LINE_SIZE 48

static const u8 sText_Wish1[] = _("I wish a tree would grow.");
static const u8 sText_Wish2[] = _("I wish to hear from a friend.");
static const u8 sText_Wish3[] = _("I wish to leave flowers.");
static const u8 sText_Wish4[] = _("I wish for one more battle.");
static const u8 sText_Wish5[] = _("I wish to ring that bell.");
static const u8 sText_Wish6[] = _("I wish to hear a lullaby.");
static const u8 sText_Wish7[] = _("I wish to see those skies.");
static const u8 sText_Close[] = _("CLOSE");
static const u8 sText_Done[] = _("{CLEAR_TO 176}DONE");

static const u8 *const sWishes[WISH_COUNT] =
{
    sText_Wish1, sText_Wish2, sText_Wish3, sText_Wish4, sText_Wish5, sText_Wish6, sText_Wish7,
};

static const u16 sDoneFlags[WISH_COUNT] =
{
    FLAG_JOHTO_WISH_DONE_TREE,
    FLAG_JOHTO_WISH_DONE_LETTER,
    FLAG_JOHTO_WISH_DONE_FLOWERS,
    FLAG_JOHTO_WISH_DONE_BATTLE,
    FLAG_JOHTO_WISH_DONE_BELL,
    FLAG_JOHTO_WISH_DONE_SONG,
    FLAG_JOHTO_WISH_DONE_SKIES,
};

static EWRAM_DATA u8 sLines[WISH_COUNT][LINE_SIZE] = {0};
static EWRAM_DATA struct ListMenuItem sItems[WISH_COUNT + 1] = {0};

static const struct WindowTemplate sWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 2,
    .tilemapTop = 1,
    .width = 26,
    .height = 16,
    .paletteNum = 15,
    .baseBlock = 0x64,
};

#define tListTaskId data[0]
#define tWindowId   data[1]

static void Task_WishList(u8 taskId)
{
    s32 input = ListMenu_ProcessInput(gTasks[taskId].tListTaskId);

    if (input == LIST_NOTHING_CHOSEN)
        return;
    gSpecialVar_Result = (input == LIST_CANCEL) ? WISH_COUNT : input;
    PlaySE(SE_SELECT);
    DestroyListMenuTask(gTasks[taskId].tListTaskId, NULL, NULL);
    ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

void DittoShowWishList(void)
{
    struct ListMenuTemplate template = {0};
    u32 i;
    u8 taskId = CreateTask(Task_WishList, 8);
    u8 windowId = AddWindow(&sWindowTemplate);

    for (i = 0; i < WISH_COUNT; i++)
    {
        StringCopy(sLines[i], sWishes[i]);
        if (FlagGet(sDoneFlags[i]))
            StringAppend(sLines[i], sText_Done);
        sItems[i].name = sLines[i];
        sItems[i].id = i;
    }
    sItems[WISH_COUNT].name = sText_Close;
    sItems[WISH_COUNT].id = WISH_COUNT;

    SetStandardWindowBorderStyle(windowId, FALSE);
    template.items = sItems;
    template.totalItems = WISH_COUNT + 1;
    template.maxShowed = WISH_COUNT + 1;
    template.windowId = windowId;
    template.item_X = 8;
    template.upText_Y = 1;
    template.cursorPal = 2;
    template.fillValue = 1;
    template.cursorShadowPal = 3;
    template.fontId = FONT_NORMAL;
    template.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    template.cursorKind = CURSOR_BLACK_ARROW;
    gTasks[taskId].tListTaskId = ListMenuInit(&template, 0, 0);
    gTasks[taskId].tWindowId = windowId;
    CopyWindowToVram(windowId, COPYWIN_FULL);
    ScheduleBgCopyTilemapToVram(0);
}
