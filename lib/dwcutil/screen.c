/* ov03_02243294: a copy of the screen of BG 2 of the main screen, and loads of its BG palettes, both done in the VBlank, for the Wi-Fi
 * setup screen (screen.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_f.h"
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
} data_02253B40;
Ov03ScreenCopy *data_02253B3C;

void func_ov03_02243294(Ov03Task *task, void *arg);
void func_ov03_022432F0(Ov03Task *task, void *arg);
void func_ov03_0224335C(Ov03Task *task, void *arg);

/* 0x0224345C DWCi_SCREENlInit */
void func_ov03_0224345C(const void *screen)
{
    data_02253B3C = func_ov03_0224BB24(sizeof(Ov03ScreenCopy), 4);
    sub_020074f0(screen, data_02253B3C->screen, sizeof(data_02253B3C->screen));
    data_02253B3C->task = func_ov03_0224CD08(1, func_ov03_0224335C, 0, 0x78);
}

/* 0x0224342C DWCi_SCREENlEnd */
void func_ov03_0224342C(void)
{
    func_ov03_0224CC48(1, data_02253B3C->task);
    func_ov03_0224BAD4(&data_02253B3C);
}

/* 0x02243414 DWCi_SCREENlRenew */
void func_ov03_02243414(void)
{
    data_02253B3C->changed = TRUE;
}

/* 0x022433BC DWCi_SCREENlCopy */
void func_ov03_022433BC(const u16 *src, s32 offset, s32 width, s32 rows)
{
    u16 *dst = data_02253B3C->screen + offset;
    s32 i;

    for (i = 0; i < rows; i++) {
        sub_0200745c(src, dst, width * 2);
        src += 32;
        dst += 32;
    }
}

/* 0x0224335C taskLoad */
void func_ov03_0224335C(Ov03Task *task, void *arg)
{
    if (data_02253B3C->changed) {
        sub_02005ce4(data_02253B3C->screen, sizeof(data_02253B3C->screen));
        sub_02003294(data_02253B3C->screen, 0, sizeof(data_02253B3C->screen));
        data_02253B3C->changed = FALSE;
    }
}

/* 0x02243320 DWCi_SCREENlCopyPalette */
void func_ov03_02243320(const void *palette, s32 from, s32 to)
{
    data_02253B40.src = (const u8 *)palette + from * 32;
    data_02253B40.dst = (void *)(BG_PALETTES + to * 32);
    func_ov03_0224CD08(1, func_ov03_022432F0, 0, 0x78);
}

/* 0x022432F0 taskCopyPltt */
void func_ov03_022432F0(Ov03Task *task, void *arg)
{
    sub_0200745c(data_02253B40.src, data_02253B40.dst, 32);
    func_ov03_0224CC54(1, task);
}

/* 0x022432C4 DWCi_SCREENlSetPalette */
void func_ov03_022432C4(const void *palette)
{
    data_02253B40.src = palette;
    func_ov03_0224CD08(1, func_ov03_02243294, 0, 0x78);
}

/* 0x02243294 taskSetPltt */
void func_ov03_02243294(Ov03Task *task, void *arg)
{
    sub_0200745c(data_02253B40.src, (void *)BG_PALETTES, 0x200);
    func_ov03_0224CC54(1, task);
}
