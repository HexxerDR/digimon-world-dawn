#include "types.h"

extern s32 g_arm9_021F50BC[];

void sub_02007528(void *, u8, s32);
void sub_0209bf04(s32);
void sub_020916bc(s32);

void func_arm9_0209BF80(u8 *p, u16 v, s32 w, s32 x)
{

    if (g_arm9_021F50BC[0] != 0) {
        return;
    }
    sub_02007528(p, 0, 12);
    *(u16 *)(p + 8) = v;
    *(u16 *)(p + 0xa) = 1;
    *(u16 *)(p + 4) = 1;
    *(u16 *)(p + 6) = 0;
    g_arm9_021F50BC[0] = (s32)p;
    sub_0209bf04(0);
    sub_020916bc(x);
}


