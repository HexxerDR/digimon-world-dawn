#include "types.h"
#include "arm9_bb.h"

extern void sub_02051a04(u8, s32, s32, s32, s16, u16 *, s32, s32, s32, s32, u16);
extern u16 g_arm9_0211F820[];
extern u16 g_arm9_0211F540[];
extern u16 g_arm9_0211F558[];

void func_arm9_02056FF8(u8 *p)
{
    u16 buf[22];
    s32 i;
    s32 j;
    u8 n;
    u8 c;
    u16 *t;

    t = g_arm9_0211F820;
    if (p[0x21] <= 3) {
        c = p[0x22] + 1;
    } else {
        c = p[0x22] + 2;
    }
    for (i = 0; i < 7; i++) {
        n = 0;
        for (j = 0; j < 11; j++) {
            buf[n++] = *t;
            if (j != 5) {
                buf[n++] = 0;
            }
            t++;
        }
        buf[n] = 0xffff;
        sub_02051a04(p[0x26], 1, i * 2 + 1, 0x14, 2, buf, i * 0x2a, c, 3, 2, 2);
    }
    if (p[0x29] == 2) {
        t = g_arm9_0211F540;
    } else {
        t = g_arm9_0211F558;
    }
    for (i = 0; i < 4; i++) {
        n = 0;
        for (j = 0; j < 3; j++) {
            buf[n++] = *t++;
            buf[n++] = 0;
        }
        buf[n] = 0xffff;
        sub_02051a04(p[0x26], 0x17, i * 2 + 1, 5, 2, buf, i * 10 + 0x126, p[0x22] + 1, 3, 2, 2);
    }
}
