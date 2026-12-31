#include "types.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    u16 hc;
    s16 he;
    u16 h10;
    s16 h12;
    u16 h14;
} Cur020732AC;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Rec020732AC;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} Dst020732AC;

extern u8 g_arm9_0217EA10[];
extern Cur020732AC g_arm9_0217EB74;
extern Rec020732AC *sub_0204fbdc(u8);
extern Dst020732AC *sub_0207c338(s32);
extern Dst020732AC *sub_0207c2f4_r(s32);

void func_arm9_020732AC(void)
{
    Cur020732AC *g = &g_arm9_0217EB74;
    Rec020732AC *rec;
    Dst020732AC *d;
    if ((g_arm9_0217EA10[0x165] & 1) == 0) return;
    rec = sub_0204fbdc(g->b0);
    if (g->h14 & 1) {
        d = sub_0207c338(g->w8);
    } else {
        d = sub_0207c2f4_r(g->w8);
    }
    if (d == 0) return;
    d->h2 = (rec->he + (g->h2 - 2)) * 8;
    d->h6 = (rec->h10 + g->h4) * 8;
}
