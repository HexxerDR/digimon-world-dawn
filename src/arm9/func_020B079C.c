#include "types.h"

/* template: ArrayDeleteAt-style bounds assert, then shift the tail down with a memmove and drop the count */
extern u8 g_arm9_0212B2FC[];
extern u8 g_arm9_0212B2F0[];

void func_02019AD4(void *a, void *b, s32 c, s32 d);
s32 *func_020B09B8(s32 *arr, s32 i);
s32 func_0201A108(u8 *a, u8 *b, s32 c);

void func_arm9_020B079C(s32 *arr, s32 i)
{
    s32 last;
    s32 *e1;
    s32 *e2;

    if (i < 0 || i >= arr[0]) {
        func_02019AD4(g_arm9_0212B2FC, g_arm9_0212B2F0, 0, 0xc0);
    }
    last = arr[0] - 1;
    if (i < last) {
        e1 = func_020B09B8(arr, i);
        e2 = func_020B09B8(arr, i + 1);
        func_0201A108((u8 *)e1, (u8 *)e2, arr[2] * (last - i));
    }
    arr[0] = arr[0] - 1;
}
