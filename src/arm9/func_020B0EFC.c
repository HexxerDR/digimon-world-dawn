#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b0a28(s32);
extern u8 g_arm9_0212B378[];
extern u8 g_arm9_0212B36C[];

typedef struct {
    s32 *arr;
    s32 count;
} SumListS;

/* sums sub_020b0a28 over every entry; NULL reports an error and returns 0 */
s32 func_arm9_020B0EFC(SumListS *p)
{
    s32 i;
    s32 sum;

    sum = 0;
    if (p == 0) {
        sub_02019ad4(g_arm9_0212B378, g_arm9_0212B36C, sum, 0x61);
    }
    if (p == 0) {
        return 0;
    }
    for (i = 0; i < p->count; i++) {
        sum += sub_020b0a28(p->arr[i]);
    }
    return sum;
}
