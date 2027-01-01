/* screen.c (ov03, 0x02243294): a copy of the screen of BG 2 of the main screen, and loads of its BG palettes, both done in the VBlank, for the Wi-Fi
 * setup screen (screen.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

#define BG_PALETTES 0x05000000 /* nitro/hw, HW_BG_PLTT */

typedef struct {
    Ov03Task *task; /* the VBlank task that loads the screen */
    u16 screen[32 * 24]; /* 0x004 */
    u8 changed; /* 0x604 */
} Ov03ScreenCopy;

/* the palette that the next VBlank copies */
struct {
    const void *src;
    void *dst;
} screen_Pltt;
/* 0x02253B3C */
Ov03ScreenCopy *MemScr;

void taskSetPltt(Ov03Task *task, void *arg);
void taskCopyPltt(Ov03Task *task, void *arg);
void screen_taskLoad(Ov03Task *task, void *arg);

/* 0x0224345C DWCi_SCREENlInit */
void DWCi_SCREENlInit(const void *screen)
{
    MemScr = DWCi_HEAPlAllocEx(sizeof(Ov03ScreenCopy), 4);
    MIi_CpuCopyFast(screen, MemScr->screen, sizeof(MemScr->screen));
    MemScr->task = DWCi_TSKlForm(1, screen_taskLoad, 0, 0x78);
}

/* 0x0224342C DWCi_SCREENlEnd */
void DWCi_SCREENlEnd(void)
{
    DWCi_TSKlDeleteEx(1, MemScr->task);
    DWCi_HEAPlFree_(&MemScr);
}

/* 0x02243414 DWCi_SCREENlRenew */
void DWCi_SCREENlRenew(void)
{
    MemScr->changed = TRUE;
}

/* 0x022433BC DWCi_SCREENlCopy */
void DWCi_SCREENlCopy(const u16 *src, s32 offset, s32 width, s32 rows)
{
    u16 *dst = MemScr->screen + offset;
    s32 i;

    for (i = 0; i < rows; i++) {
        MIi_CpuCopy16(src, dst, width * 2);
        src += 32;
        dst += 32;
    }
}

/* 0x0224335C taskLoad */
void screen_taskLoad(Ov03Task *task, void *arg)
{
    if (MemScr->changed) {
        DC_FlushRange(MemScr->screen, sizeof(MemScr->screen));
        GX_LoadBG2Scr(MemScr->screen, 0, sizeof(MemScr->screen));
        MemScr->changed = FALSE;
    }
}

/* 0x02243320 DWCi_SCREENlCopyPalette */
void DWCi_SCREENlCopyPalette(const void *palette, s32 from, s32 to)
{
    screen_Pltt.src = (const u8 *)palette + from * 32;
    screen_Pltt.dst = (void *)(BG_PALETTES + to * 32);
    DWCi_TSKlForm(1, taskCopyPltt, 0, 0x78);
}

/* 0x022432F0 taskCopyPltt */
void taskCopyPltt(Ov03Task *task, void *arg)
{
    MIi_CpuCopy16(screen_Pltt.src, screen_Pltt.dst, 32);
    DWCi_TSKlDelete(1, task);
}

/* 0x022432C4 DWCi_SCREENlSetPalette */
void DWCi_SCREENlSetPalette(const void *palette)
{
    screen_Pltt.src = palette;
    DWCi_TSKlForm(1, taskSetPltt, 0, 0x78);
}

/* 0x02243294 taskSetPltt */
void taskSetPltt(Ov03Task *task, void *arg)
{
    MIi_CpuCopy16(screen_Pltt.src, (void *)BG_PALETTES, 0x200);
    DWCi_TSKlDelete(1, task);
}
