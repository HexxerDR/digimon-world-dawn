#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_021F7F80;
extern u32 func_arm9_02082478_r(s32);

typedef struct {
    s32 v;
    u8 pad4[2];
    s16 h6;
    u8 pad8[2];
    s16 ha;
    u8 padc[2];
    s16 he;
    u8 pad[0x10];
} Sub;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad1[7];
    Sub *w8;
    s32 wc;
    u8 pad10[0x28];
} Ent;

typedef struct {
    u8 pad[0x1c];
    Ent *ents;
} Mgr;

void func_arm9_020CFEC4(s32 a, s32 b, s16 c, s16 d)
{
    Ent *e;
    Mgr *m = (Mgr *)func_arm9_02082478_r(g_arm9_021F7F80);
    if (a < 0 || a > 8) {
        return;
    }
    e = (Ent *)((u8 *)m->ents + a * 0x38);
    if (e->b0 == 0) {
        return;
    }
    if (b < 0 || b >= e->wc) {
        return;
    }
    if (e->w8[b].v < 0) {
        return;
    }
    e->w8[b].h6 = c;
    e->w8[b].ha = d;
    e->w8[b].he = 0;
}


