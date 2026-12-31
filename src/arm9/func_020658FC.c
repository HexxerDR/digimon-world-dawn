#include "types.h"
#include "arm9_cb.h"

typedef struct { u8 pad[0x2e]; s16 idx; u8 pad2[2]; u8 row; } In_020658FC;
typedef struct { u8 pad[2]; s16 x; u8 pad2[2]; s16 y; } Obj_020658FC;
extern u8 g_arm9_cb_02170F38[];
extern u8 g_arm9_cb_02173DC0[];
extern u8 *func_arm9_02062338(s32);

void func_arm9_020658FC(u16 a, s32 b, s32 c, u16 d)
{
    u8 *p = func_arm9_02062338(*(u16 *)(g_arm9_cb_02170F38 + 0xc));
    In_020658FC *q;
    u16 *t;
    if (p == 0) {
        return;
    }
    q = (In_020658FC *)(p + 0xf0);
    t = (u16 *)(g_arm9_cb_02173DC0 + q->row * 0x200);
    t[q->idx] = 1;
    t[q->idx + 1] = a;
    t[q->idx + 2] = ((Obj_020658FC *)p)->x + b;
    t[q->idx + 3] = ((Obj_020658FC *)p)->y + c;
    t[q->idx + 4] = d;
    t[q->idx + 5] = 2;
    q->idx = q->idx + 6;
}
