#include "types.h"

extern u8 *g_arm9_0212AA5C;
extern u8 g_arm9_0212AA60[];

void sub_020aa5bc(u8 *, s32);
void sub_020b1758(s32, s32);
void sub_020b1c04(s32);
void sub_0209b9e0(u8 *);

void func_arm9_020AB900(u8 *p)
{
    if (p == 0) {
        p = g_arm9_0212AA5C;
    }
    if (*(s32 *)(p + 0xbc) != 0) {
        sub_020aa5bc(p, 2);
    }
    if (*(s32 *)p != -1 && *(s32 *)(p + 0xc4) != 0) {
        sub_020b1758(*(s32 *)p, *(s32 *)(p + 0xc4));
    }
    *(s32 *)p = -1;
    *(s32 *)(p + 0xac) = 0;
    if (*(s32 *)(p + 0xc4) != 0) {
        sub_020b1c04(*(s32 *)(p + 0xc4));
    }
    if (p != g_arm9_0212AA60) {
        sub_0209b9e0(p);
    }
}
