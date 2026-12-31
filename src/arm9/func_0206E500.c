#include "types.h"

typedef struct {
    u8 pad0[0x22];
    u16 id[4];
} Src0206E500;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    Src0206E500 *p8;
    u8 padc[0xb0];
    s32 wbc[4];
    s16 hcc[4];
    s32 wd4;
} Ent0206E500;

extern Ent0206E500 g_0217EEE8[];
extern u8 *func_arm9_02032E70(u16);
extern s32 sub_0203d800(s16);

void func_arm9_0206E500(s16 idx, Src0206E500 *src)
{
    s32 i;
    s16 m;
    Ent0206E500 *e;
    e = &g_0217EEE8[idx];
    if ((e->b1 & 1) == 0) return;
    e->b1 |= 2;
    e->p8 = src;
    i = 0;
    m = -1;
    for (; i < 4; i++) {
        if (func_arm9_02032E70(e->p8->id[i]) != 0) {
            e->wbc[i] = sub_0203d800((s16)e->p8->id[i]);
            e->hcc[i] = i;
        } else {
            e->hcc[i] = m;
        }
    }
}







