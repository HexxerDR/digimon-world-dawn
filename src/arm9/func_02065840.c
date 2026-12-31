#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 pad[0x2e]; s16 idx; u8 pad2[2]; u8 row; } In_02065840;
extern u8 g_arm9_cb_02170F38[];
extern u8 g_arm9_cb_02173DC0[];
extern u8 *func_arm9_02062370(s32);

void func_arm9_02065840(u16 a, u16 b, u16 c, s32 d)
{
    u8 *p;
    In_02065840 *q;
    u16 *t;
    if (d < 1) {
        d = 1;
    }
    p = func_arm9_02062370(*(u16 *)(g_arm9_cb_02170F38 + 0xc));
    if (p == 0) {
        return;
    }
    q = (In_02065840 *)(p + 0xf0);
    t = (u16 *)(g_arm9_cb_02173DC0 + q->row * 0x200);
    t[q->idx] = 0xb;
    t[q->idx + 1] = a;
    t[q->idx + 2] = b;
    t[q->idx + 3] = c;
    t[q->idx + 4] = d;
    t[q->idx + 5] = 2;
    q->idx = q->idx + 6;
}




