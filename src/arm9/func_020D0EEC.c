#include "types.h"
#include "arm9_cb.h"

typedef struct { s32 v; u8 pad[0x1c]; } T_020D0EEC;
typedef struct { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 pad[7]; T_020D0EEC *tbl; u8 pad2[0x24]; s32 st; } S_020D0EEC;

void func_arm9_020D0EEC(S_020D0EEC *o, s16 *q)
{
    sub_020d10c4(o->b1 != 1, o->tbl[q[1]].v, (u16)q[2]);
    o->st = 1;
    sub_020d05f8(q);
}
