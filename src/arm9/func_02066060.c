#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 pad[0x2e]; s16 idx; u8 pad2[2]; u8 row; } In_02066060;
extern u8 g_arm9_cb_02170F38[];
extern u8 g_arm9_cb_02173DC0[];
extern u8 *func_arm9_02062370(s32);

void func_arm9_02066060(u16 v)
{
    u8 *p = func_arm9_02062370(*(u16 *)(g_arm9_cb_02170F38 + 6));
    In_02066060 *q;
    u16 *t;
    if (p == 0) {
        return;
    }
    q = (In_02066060 *)(p + 0xf0);
    t = (u16 *)(g_arm9_cb_02173DC0 + q->row * 0x200);
    t[q->idx] = 0xa;
    t[q->idx + 1] = v;
    q->idx = q->idx + 2;
}
