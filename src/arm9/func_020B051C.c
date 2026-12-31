#include "types.h"

/* no template: back-to-front search; returns the first element the callback accepts (cb returns 0) */
extern u8 g_arm9_0212B2EC[];
extern u8 g_arm9_0212B2F0[];

void func_02019AD4(void *a, void *b, s32 c, s32 d);
s32 *func_020B09B8(s32 *arr, s32 i);

s32 *func_arm9_020B051C(s32 *arr, s32 (*cb)(s32 *, s32), s32 ctx)
{
    s32 i;
    s32 *e;

    if (cb == NULL) {
        func_02019AD4(g_arm9_0212B2EC, g_arm9_0212B2F0, 0, 0x121);
    }
    i = arr[0] - 1;
    while (i >= 0) {
        e = func_020B09B8(arr, i);
        if (cb(e, ctx) == 0) {
            return e;
        }
        i--;
    }
    return NULL;
}
