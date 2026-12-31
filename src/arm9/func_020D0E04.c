#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad1[7];
    u8 *tbl;
    u32 pad_c;
    u32 slot[8];
    s32 w30;
} O_020D0E04;

typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
} Q_020D0E04;

extern s16 *sub_020d05f8(s16 *);
extern u32 sub_020d0fc8(s32, u32);

void func_arm9_020D0E04(O_020D0E04 *o, Q_020D0E04 *q)
{
    s32 i = q->h2;
    o->slot[i] = sub_020d0fc8(o->b1 != 1, *(u32 *)(o->tbl + q->h4 * 0x20));
    o->w30 = 1;
    sub_020d05f8((s16 *)q);
}
