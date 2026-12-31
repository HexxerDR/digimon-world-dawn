#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 pad[0x2e]; s16 idx; u8 pad2[2]; u8 row; } In_02065FAC;
extern u8 g_arm9_cb_02170F38[];
extern u8 g_arm9_cb_02173DC0[];
extern u8 *func_arm9_02062370(s32);

void func_arm9_02065FAC(void)
{
    u8 *p = func_arm9_02062370(*(u16 *)(g_arm9_cb_02170F38 + 6));
    In_02065FAC *q;
    if (p == 0) {
        return;
    }
    q = (In_02065FAC *)(p + 0xf0);
    *(u16 *)(g_arm9_cb_02173DC0 + q->row * 0x200 + q->idx * 2) = 9;
    q->idx = q->idx + 1;
}
