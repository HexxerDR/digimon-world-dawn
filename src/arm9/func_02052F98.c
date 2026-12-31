#include "types.h"

extern s32 sub_0204b90c(u8, s32);
extern u16 sub_0204baa0(u8, s32);
extern void sub_0204cbb4(u16, u16, s32);
extern u8 g_arm9_0211823C[];
extern u8 g_arm9_0211825C[];

void func_arm9_02052F98(u8 *p)
{
    u16 t;

    if (p[1] < 4) {
        t = p[4] << 4;
    } else {
        t = (p[4] << 4) + 0x900;
    }
    p[0x9c] = 2;
    if (*(u16 *)(p + 2) == 0xffff) {
        if (p[1] < 4) {
            *(u16 *)(p + 2) = sub_0204b90c(p[1], *(s8 *)(p + 6));
        } else {
            *(u16 *)(p + 2) = sub_0204baa0(p[1], (*(s8 *)(p + 6) + 1) / 2);
        }
        p[0x9c] |= 1;
    }
    switch (p[0]) {
    case 0:
    case 1:
        sub_0204cbb4(t, 0x10, (s32)g_arm9_0211823C);
        break;
    case 2:
    case 3:
    case 4:
        sub_0204cbb4(t, 0x10, (s32)g_arm9_0211825C);
        break;
    }
}

