#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u16 h0;
    u8 b2;
    u8 b3;
    s16 h4;
    s16 h6;
    s16 h8;
} Eff68064;

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad16[0xa];
    s32 w20;
    u8 pad24[5];
    u8 b29;
    s16 h2a;
    s16 h2c;
} Ent68064;

typedef struct {
    u16 h0;
    u16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    u8 arr[1];
} Rec68064;

typedef struct {
    u8 pad0[6];
    s16 h6;
    u8 pad8[2];
    s16 ha;
    u8 padc[0x1c];
    Rec68064 *w28;
} Grp68064;

extern Ent68064 *sub_0204fbdc(u8);
extern Grp68064 *sub_0204f4fc(u8);
extern void sub_0204add4(s16, s16, s16, s16, s16, u8 *, s32, s32, u16);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_020684b8(s32, s32, s16, s16, s16);
extern void sub_020682c4(s32, s32, s16, s16, s16);
extern void sub_0204ff40(u8);
extern void sub_0204f99c(u8);
extern void sub_0201a154(void *, s32, s32);

s32 func_arm9_02068064(Eff68064 *o)
{
    Ent68064 *e;
    Grp68064 *g;
    s16 n;

    e = sub_0204fbdc(o->b3);
    g = sub_0204f4fc(e->b29);
    if (((Rec68064 *)(g->w28)) == 0) {
        return 1;
    }
    n = 0;
    if (((Rec68064 *)(g->w28))->h0 > 0x100) {
        n += 1;
    }
    if (((Rec68064 *)(g->w28))->h2 > 0x100) {
        n += 2;
    }
    sub_0204add4(e->h2a, e->h2c, e->h12, e->h14, ((Rec68064 *)(g->w28))->h0 >> 3, (u8 *)((Rec68064 *)(g->w28)) + 0xc, e->w20, n, g->h6 | (g->ha << 12));
    switch (o->h0) {
    case 0:
        if (o->b2 & 2) {
            sub_0204fe74(o->b3, 0, 0, e->h12, e->h14, 0);
        }
        o->h0 = o->h0 + 1;
    case 1:
        o->h6 = o->h6 + o->h8;
        if (o->h6 <= 10) {
            o->h6 = 10;
            o->h0 = o->h0 + 1;
        }
        sub_020684b8(e->w20, 0, o->h6, e->h12, e->h14);
        sub_0204ff40(o->b3);
        break;
    case 2:
        o->h4 = o->h4 + o->h8;
        if (o->h4 <= 0) {
            o->h4 = 0;
            o->h0 = o->h0 + 1;
        }
        sub_020684b8(e->w20, 0, o->h6, e->h12, e->h14);
        sub_020682c4(e->w20, 0, o->h4, e->h12, e->h14);
        sub_0204ff40(o->b3);
        break;
    case 3:
        if (o->b2 & 4) {
            o->b2 = o->b2 & ~4;
            if (o->b3 != 0xff) {
                sub_0204f99c(o->b3);
                o->b3 = 0xff;
            }
        }
        sub_0201a154(o, -1, 10);
        o->b2 = 0;
        return 1;
    }
    return 0;
}
