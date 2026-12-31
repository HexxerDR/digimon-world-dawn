#include "types.h"

/* no template: assert on a null callback, then walk the list back to front calling cb(elem, ctx) */
extern u8 g_arm9_0212B2EC[];
extern u8 g_arm9_0212B2F0[];

void func_02019AD4(void *a, void *b, s32 c, s32 d);
s32 *func_020B09B8(s32 *arr, s32 i);

void func_arm9_020B0590(s32 *arr, void (*cb)(s32 *, s32), s32 ctx)
{
    s32 i;

    if (cb == NULL) {
        func_02019AD4(g_arm9_0212B2EC, g_arm9_0212B2F0, 0, 0x104);
    }
    i = arr[0] - 1;
    while (i >= 0) {
        cb(func_020B09B8(arr, i), ctx);
        i--;
    }
}
