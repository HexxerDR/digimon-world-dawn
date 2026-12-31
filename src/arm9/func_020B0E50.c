#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b05f8(s32, s32, s32, s32, s32);
void sub_020b0964(s32, s32);
void sub_020b06e4(s32, s32, s32);
extern u8 g_arm9_0212B378[];
extern u8 g_arm9_0212B36C[];

typedef struct {
    s32 *arr;
    s32 f04;
    s32 f08;
    s32 (*fn0c)(s32, s32);
    s32 f10;
} TableS;

/* same lookup as func_arm9_020B0D14; a -1 result goes to sub_020b0964, any other to sub_020b06e4 */
void func_arm9_020B0E50(TableS *p, s32 key)
{
    s32 r;
    s32 idx;

    if (p == 0) {
        sub_02019ad4(g_arm9_0212B378, g_arm9_0212B36C, 0, 0x71);
    }
    if (p == 0) {
        return;
    }
    idx = p->fn0c(key, p->f04);
    r = sub_020b05f8(p->arr[idx], key, p->f10, 0, 0);
    if (r == -1) {
        sub_020b0964(p->arr[idx], key);
    } else {
        sub_020b06e4(p->arr[idx], key, r);
    }
}
