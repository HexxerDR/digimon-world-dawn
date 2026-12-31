#include "types.h"

/* template: ArrayReplaceAt (gamespy darray.c), relative shape 0.81; extra bounds assert up front */
extern u8 g_arm9_0212B2FC[];
extern u8 g_arm9_0212B2F0[];

void func_02019AD4(void *a, void *b, s32 c, s32 d);
void func_020B0BFC(void *array, s32 index);
void func_020B0B74(void *array, void *element, s32 index);

void func_arm9_020B06E4(s32 *array, void *element, s32 index)
{
    if (index < 0 || index >= array[0]) {
        func_02019AD4(g_arm9_0212B2FC, g_arm9_0212B2F0, 0, 0xd3);
    }
    func_020B0BFC(array, index);
    func_020B0B74(array, element, index);
}
