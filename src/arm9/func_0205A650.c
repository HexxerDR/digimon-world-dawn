#include "types.h"

extern u8 g_arm9_0216FD60[];
extern u8 g_arm9_0216FB80[];
extern s32 sub_0205a3f8(void);
extern u8 *func_arm9_02032AE4(s32);
extern u32 sub_0205487c(void);
extern u8 *sub_02032c38(s32);
extern u8 *sub_02053e6c(s32);
extern void sub_020590cc(u8, u16);

void func_arm9_0205A650(void)
{
    s32 idx = sub_0205a3f8();
    u8 *o = g_arm9_0216FD60 + idx * 0x220;
    u8 *e = g_arm9_0216FB80 + *(s8 *)(o + 1) * 0x28;
    u8 v;
    s32 t;

    o[0] |= 0x10;
    if (*(s8 *)(o + 1) <= 5) {
        v = func_arm9_02032AE4(*(s32 *)(e + 0x14))[0x1a];
    } else if ((sub_0205487c() & 0x40) == 0) {
        v = sub_02032c38(*(s32 *)(e + 0x14))[3];
    } else {
        v = sub_02053e6c(*(s32 *)(e + 0x14))[0x1a];
    }
    t = e[0x10];
    if (t == 0xff) {
        sub_020590cc(o[6], v);
        return;
    }
    if (t != 5) {
        sub_020590cc(o[6], t + 9);
    } else {
        sub_020590cc(o[6], v);
    }
}
