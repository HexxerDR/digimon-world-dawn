#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_020b0590(s32, s32, s32);
extern u8 g_arm9_0212B368[];
extern u8 g_arm9_0212B36C[];

typedef struct {
    s32 *arr;
    s32 count;
} ListS;

/* calls sub_020b0590 for every entry with the key; a NULL key reports an error and the loop still runs */
void func_arm9_020B0CA0(ListS *p, s32 key, s32 b)
{
    s32 i;

    if (key == 0) {
        sub_02019ad4(g_arm9_0212B368, g_arm9_0212B36C, 0, 0xb6);
    }
    for (i = 0; i < p->count; i++) {
        sub_020b0590(p->arr[i], key, b);
    }
}
