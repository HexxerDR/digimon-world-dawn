#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b05f8(s32, s32, s32, s32, s32);
void sub_020b0740(s32, s32);
extern u8 g_arm9_0212B378[];
extern u8 g_arm9_0212B36C[];

typedef struct {
    s32 *arr;
    s32 f04;
    s32 f08;
    s32 (*fn0c)(s32, s32);
    s32 f10;
} TableS;

/* same lookup as func_arm9_020B0D14, then passes the entry to sub_020b0740 and reports success (1) */
s32 func_arm9_020B0DB0(TableS *p, s32 key)
{
    s32 idx;
    s32 r;

    if (p == 0) {
        sub_02019ad4(g_arm9_0212B378, g_arm9_0212B36C, 0, 0x82);
    }
    if (p == 0) {
        return 0;
    }
    idx = p->fn0c(key, p->f04);
    r = sub_020b05f8(p->arr[idx], key, p->f10, 0, 0);
    if (r == -1) {
        return 0;
    }
    sub_020b0740(p->arr[idx], r);
    return 1;
}
