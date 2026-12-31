#include "types.h"

/* template: ArrayDeleteAt (gamespy darray.c), relative shape 0.76; extra bounds assert up front */
extern u8 g_arm9_0212B2FC[];
extern u8 g_arm9_0212B2F0[];

void func_02019AD4(void *a, void *b, s32 c, s32 d);
void func_020B0BFC(void *array, s32 index);
void func_020B079C(void *array, s32 index);

void func_arm9_020B0740(s32 *array, s32 index)
{
    s32 pad;

    if (index < 0 || index >= array[0]) {
        func_02019AD4(g_arm9_0212B2FC, g_arm9_0212B2F0, 0, 0xca);
    }
    func_020B0BFC(array, index);
    func_020B079C(array, index);
}
