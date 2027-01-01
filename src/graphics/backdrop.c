/* arm9 0x020D2EE8-0x020D3598, 6 functions: the pictures behind the menus on the two screens. One task keeps them. */
#include "types.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"

/* BackdropTask.kind: 0 to 8 have pictures, see Backdrop_Load */
enum {
    BACKDROP_NONE = 9
};

/* work area of Backdrop_Task */
typedef struct BackdropTask {
    u8 pad0[0x10];
    void (*destroy)(void);  /* 0x10: runs when the task ends */
    u8 pad14[8];
    s32 kind;               /* 0x1c */
    u16 paletteMain;        /* 0x20: first palette row of the picture on the main screen */
    u16 paletteSub;         /* 0x22 */
    s32 unread24;           /* 0x24: only set to 0 */
    u8 graphicsMain[0x18];  /* 0x28: BgGraphics */
    u8 graphicsSub[0x18];   /* 0x40 */
    s32 cycleMain;          /* 0x58: numbers of the palette cycles that make the picture move */
    s32 cycleMain2;
    s32 cycleSub;
    s32 cycleSub2;
} BackdropTask;

void Backdrop_Load(BackdropTask *task);
void Backdrop_End(void);
void Backdrop_Task(void);

/* 0x021F8148 .bss: id of the task, 0 = there is none */
u32 gBackdropTask;

/* 0x020D2EE8 shows the pictures behind a menu. kind: 0 to 8, which pictures and on which layers (Backdrop_Load); most menus take 0.
 * paletteMain, paletteSub: their first palette rows */
void Backdrop_Start(s32 kind, s16 paletteMain, s16 paletteSub)
{
    BackdropTask *task = Task_Create(Backdrop_Task, 0x110);

    task->destroy = Backdrop_End;
    if (kind >= BACKDROP_NONE) {
        kind = BACKDROP_NONE;
    } else if (kind <= 0) {
        kind = 0;
    }
    task->kind = kind;
    task->paletteMain = paletteMain;
    task->paletteSub = paletteSub;
    Backdrop_Load(task);
    gBackdropTask = Task_GetId(task);
}

/* 0x020D2F58 takes them away */
void Backdrop_Stop(void)
{
    if (gBackdropTask != 0) {
        Task_EndById(gBackdropTask);
    }
}

/* 0x020D2F78 are they gone? */
s32 Backdrop_IsOver(void)
{
    return gBackdropTask == 0;
}

/* 0x020D2F94 loads the pictures and starts the palette cycles. Kind 5 has a picture on the main screen only; 9 has none. */
void Backdrop_Load(BackdropTask *task)
{
    task->unread24 = 0;

    switch ((u32)task->kind) {
    case 0:
        Background_LoadMain(task->graphicsMain, 0xbc, 3, task->paletteMain);
        task->cycleMain = PaletteCycle_StartMain(task->paletteMain * 16 + 1, 12, 6, 1, PALETTE_ENDLESS);
        task->cycleMain2 = PaletteCycle_StartMain((task->paletteMain + 1) * 16 + 1, 8, 6, 1, PALETTE_ENDLESS);
        Background_LoadSub(task->graphicsSub, 0xbc, 3, task->paletteSub);
        task->cycleSub = PaletteCycle_StartSub(task->paletteSub * 16 + 1, 12, 6, 1, PALETTE_ENDLESS);
        task->cycleSub2 = PaletteCycle_StartSub((task->paletteSub + 1) * 16 + 1, 8, 6, 1, PALETTE_ENDLESS);
        return;
    case 1:
        Background_LoadMain(task->graphicsMain, BACKGROUND_PATTERN, 3, task->paletteMain);
        task->cycleMain = PaletteCycle_StartMain(task->paletteMain * 16 + 2, 14, 6, 1, PALETTE_ENDLESS);
        Background_LoadSub(task->graphicsSub, BACKGROUND_PATTERN, 3, task->paletteSub);
        task->cycleSub = PaletteCycle_StartSub(task->paletteSub * 16 + 2, 14, 6, 1, PALETTE_ENDLESS);
        return;
    case 2:
        Background_LoadMain(task->graphicsMain, 0xc5, 3, task->paletteMain);
        task->cycleMain = Screen_StartPaletteCycle(SCREEN_MAIN, task->paletteMain, 1, 12, 6);
        Background_LoadSub(task->graphicsSub, 0xc7, 3, task->paletteSub);
        task->cycleSub = Screen_StartPaletteCycle(SCREEN_SUB, task->paletteSub, 6, 9, 8);
        task->cycleSub2 = Screen_StartPaletteCycle(SCREEN_SUB, task->paletteSub + 1, 11, 15, 8);
        return;
    case 3:
        Background_LoadMain(task->graphicsMain, 0xc5, 3, task->paletteMain);
        task->cycleMain = Screen_StartPaletteCycle(SCREEN_MAIN, task->paletteMain, 1, 12, 6);
        Background_LoadSub(task->graphicsSub, 0xc9, 3, task->paletteSub);
        task->cycleSub = Screen_StartPaletteCycle(SCREEN_SUB, task->paletteSub, 6, 9, 8);
        task->cycleSub2 = Screen_StartPaletteCycle(SCREEN_SUB, task->paletteSub + 1, 11, 15, 8);
        return;
    case 4:
        Background_LoadMain(task->graphicsMain, 0x80, 3, task->paletteMain);
        task->cycleMain = Screen_StartPaletteCycle(SCREEN_MAIN, task->paletteMain, 2, 15, 6);
        Background_LoadSub(task->graphicsSub, 0x80, 3, task->paletteSub);
        task->cycleSub = Screen_StartPaletteCycle(SCREEN_SUB, task->paletteSub, 2, 15, 6);
        return;
    case 5:
        Background_LoadMain(task->graphicsMain, 0x95, 3, task->paletteMain);
        return;
    case 6:
        Background_LoadSub(task->graphicsSub, 0x105, 3, task->paletteSub);
        task->cycleSub = Screen_StartPaletteCycle(SCREEN_SUB, task->paletteSub, 2, 15, 6);
        Background_LoadPartMain((struct BgGraphics *)task->graphicsMain, 0x10b, 0, task->paletteMain, 0, 0, 0, 0, 64, 32,
                                64, 32);
        return;
    case 7:
        Background_LoadMain(task->graphicsMain, 0x108, 1, task->paletteMain);
        Background_LoadSub(task->graphicsSub, 0x106, 0, task->paletteSub);
        return;
    case 8:
        Background_LoadMain(task->graphicsMain, 0x95, 3, task->paletteMain);
        Background_LoadSub(task->graphicsSub, 0x95, 3, task->paletteSub);
        return;
    default:
        return;
    }
}

/* 0x020D33FC end of the task: frees what Backdrop_Load took for this kind */
void Backdrop_End(void)
{
    BackdropTask *task = Task_GetCurrent();

    switch (task->kind) {
    case 0:
        PaletteCycle_StopMain(task->cycleMain);
        PaletteCycle_StopMain(task->cycleMain2);
        Background_Free(task->graphicsMain);
        PaletteCycle_StopSub(task->cycleSub);
        PaletteCycle_StopSub(task->cycleSub2);
        Background_Free(task->graphicsSub);
        break;
    case 1:
        PaletteCycle_StopMain(task->cycleMain);
        Background_Free(task->graphicsMain);
        PaletteCycle_StopSub(task->cycleSub);
        Background_Free(task->graphicsSub);
        break;
    case 2:
        Screen_StopPaletteCycle(SCREEN_MAIN, task->cycleMain);
        Background_Free(task->graphicsMain);
        Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
        Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub2);
        Background_Free(task->graphicsSub);
        break;
    case 3:
        Screen_StopPaletteCycle(SCREEN_MAIN, task->cycleMain);
        Background_Free(task->graphicsMain);
        Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
        Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub2);
        Background_Free(task->graphicsSub);
        break;
    case 4:
        Screen_StopPaletteCycle(SCREEN_MAIN, task->cycleMain);
        Background_Free(task->graphicsMain);
        Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
        Background_Free(task->graphicsSub);
        break;
    case 5:
        Background_Free(task->graphicsMain);
        break;
    case 6:
        Screen_StopPaletteCycle(SCREEN_SUB, task->cycleSub);
        Background_Free(task->graphicsSub);
        Background_Free(task->graphicsMain);
        break;
    case 7:
        Background_Free(task->graphicsMain);
        Background_Free(task->graphicsSub);
        break;
    case 8:
        Background_Free(task->graphicsMain);
        Background_Free(task->graphicsSub);
        break;
    }
    gBackdropTask = 0;
}

/* 0x020D3594 nothing to do from frame to frame */
void Backdrop_Task(void)
{
}
