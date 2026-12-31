#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 pad[0x2e]; s16 idx; u8 pad2[2]; u8 row; } In_02065D54;
extern u8 g_arm9_cb_02170F38[];
extern u8 g_arm9_cb_02173DC0[];
extern u8 *func_arm9_02062338(s32);

void func_arm9_02065D54(void)
{
    u8 *p = func_arm9_02062338(*(u16 *)(g_arm9_cb_02170F38 + 0xc));
    In_02065D54 *q;
    if (p == 0) {
        return;
    }
    q = (In_02065D54 *)(p + 0xf0);
    *(u16 *)(g_arm9_cb_02173DC0 + q->row * 0x200 + q->idx * 2) = 6;
    q->idx = q->idx + 1;
}
