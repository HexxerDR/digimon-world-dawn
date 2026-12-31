#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    u32 *w14;
    s32 w18;
    s32 w1c;
} Ent4EF08;

typedef struct {
    s32 w0;
    s32 w4;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
} Tab4EF08;

extern Tab4EF08 g_arm9_0211827C[];
extern s32 sub_0204f0b4(s32, s8);
extern Ent4EF08 *sub_0204f4fc(s32);
extern s32 sub_0204f114(void);
extern s32 sub_02081d00(s32);
extern void sub_0204cbb4(s32, s32, void *);

s32 func_arm9_0204EF08(s32 idx, s32 slot, s32 p3)
{
    Tab4EF08 *t;
    Ent4EF08 *e;
    s32 r;
    u32 *q;

    t = &g_arm9_0211827C[idx];
    if (slot == -1) {
        r = sub_0204f0b4(idx, p3);
        if (r != -1) {
            e = sub_0204f4fc(r);
            e->h8 = e->h8 + 1;
            return r;
        }
        slot = sub_0204f114();
    }
    e = sub_0204f4fc(slot);
    e->h8 = 1;
    e->h0 = 0x15;
    e->h6 = -1;
    e->ha = p3;
    e->hc = t->h8;
    e->he = t->ha;
    e->h10 = t->hc;
    e->h2 = idx;
    e->w18 = 0;
    e->w14 = 0;
    e->w1c = 0;
    if (t->w4 != 0) {
        e->w18 = sub_02081d00(t->w4);
    }
    if (t->w0 != 0 && p3 != -1) {
        q = e->w14 = (u32 *)sub_02081d00(t->w0);
        if (e->ha < 0x10) {
            sub_0204cbb4(e->ha << 4, *q >> 1, q + 1);
        } else {
            e->h0 |= 0x20;
            e->ha = e->ha - 0x10;
            sub_0204cbb4(e->ha * 0x10 + 0x900, *q >> 1, q + 1);
        }
    }
    return slot;
}
