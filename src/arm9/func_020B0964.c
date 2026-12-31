#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_020b08ac(void *, void *, s32);
extern u8 g_arm9_0212B348[];
extern u8 g_arm9_0212B2F0[];

/* newer-version template: ArrayAppend (null check, then insert at count) */
void func_arm9_020B0964(u8 *a, u8 *b)
{
    if (a == 0) {
        sub_02019ad4(g_arm9_0212B348, g_arm9_0212B2F0, 0, 0xa0);
    }
    if (a == 0) {
        return;
    }
    sub_020b08ac(a, b, *(s32 *)a);
}
