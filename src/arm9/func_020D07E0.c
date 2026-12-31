#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[6];
    s16 h4;
    u8 pad8[2];
    s16 h8;
    u8 pad_c[2];
    s16 hc;
    u8 pad_10[0x10];
} E_020D07E0;

typedef struct {
    u8 pad0[8];
    E_020D07E0 *tbl;
    u8 pad_c[0x24];
    s32 w30;
} O_020D07E0;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
} Q_020D07E0;

extern s16 *sub_020d05f8(s16 *);

void func_arm9_020D07E0(O_020D07E0 *o, Q_020D07E0 *q)
{
    s32 i;
    s16 a;
    s16 b;
    s16 c;
    i = q->h2;
    c = q->h8;
    a = q->h4;
    b = q->h6;
    if (c < 0) {
        c = 0;
    }
    o->tbl[i].h4 = a;
    o->tbl[i].h8 = b;
    o->tbl[i].hc = c;
    o->w30 = 1;
    sub_020d05f8((s16 *)q);
}
