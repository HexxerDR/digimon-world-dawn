#include "types.h"
#include "arm9_d.h"

extern s16 func_arm9_02049800_a(s32);
extern void sub_0207c37c(u16, s16, s16);
extern void sub_0207c3c8(u16, s16, s16);
extern void sub_0207ed64(s16 *, s16 *, s32, s32);
extern void sub_0207edac(s16 *, s16 *, s32, s32);

void func_arm9_02044334(u8 *p)
{
    s16 a[2];
    s16 b[2];
    s16 x;
    s16 y;

    x = func_arm9_02049800_a((s32)p);
    y = func_arm9_02049800_a((s32)p);
    if (*(u16 *)(p + 0x20) != 0xffff) {
        sub_0207ed64(&a[0], &b[0], 0, 0);
        if (x >= 10000 && x <= 12000) {
            x = (s16)((x - a[1]) - 11000);
        }
        if (y >= 10000 && y <= 12000) {
            y = (s16)((y - b[1]) - 11000);
        }
        sub_0207c37c(*(u16 *)(p + 0x20), x, y);
        return;
    }
    if (*(u16 *)(p + 0x22) != 0xffff) {
        sub_0207edac(&a[0], &b[0], 0, 0);
        if (x >= 10000 && x <= 12000) {
            x = (s16)((x - a[1]) - 11000);
        }
        if (y >= 10000 && y <= 12000) {
            y = (s16)((y - b[1]) - 11000);
        }
        sub_0207c3c8(*(u16 *)(p + 0x22), x, y);
        return;
    }
}
