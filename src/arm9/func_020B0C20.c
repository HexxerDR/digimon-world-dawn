#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b051c(s32, s32, s32);
extern u8 g_arm9_0212B368[];
extern u8 g_arm9_0212B36C[];

typedef struct {
    s32 *arr;
    s32 count;
} ListS;

/* calls sub_020b051c per entry until one returns non-zero; a NULL key reports an error first */
s32 func_arm9_020B0C20(ListS *p, s32 key, s32 b)
{
    s32 i;
    s32 r;

    if (key == 0) {
        sub_02019ad4(g_arm9_0212B368, g_arm9_0212B36C, 0, 0xd3);
    }
    for (i = 0; i < p->count; i++) {
        r = sub_020b051c(p->arr[i], key, b);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
