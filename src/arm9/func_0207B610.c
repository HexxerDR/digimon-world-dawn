#include "types.h"
#include "arm9_aa.h"

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    s32 wc;
    s32 *w10;
    s32 w14;
    s8 b18;
} Slot7B610;

typedef struct {
    u8 pad0[0x22];
    s16 h22;
    u8 pad24[0x24];
    s32 w48;
    s32 w4c;
    s32 w50;
} Obj7B610;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u8 g_arm9_02126CC0[];
extern u8 g_arm9_02126CD4[];
extern s32 sub_0207b26c(s16);
extern s32 sub_0207b230(void);
extern Slot7B610 *sub_0207b178(s16);
extern s16 sub_0207b13c(s32);
extern void sub_0208031c(s32 *, u8 *, s32);
extern void sub_020c791c(s32, s32 *);
extern void sub_020c77e8(s32, s32 *);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_020c80cc(s32, s32, s32);

s32 func_arm9_0207B610(Obj7B610 *o, s32 id)
{
    s32 r;
    Slot7B610 *p;
    s32 m;
    u32 v;

    r = sub_0207b26c(id);
    if (r == -1) {
        r = sub_0207b230();
        if (r == -1) {
            return 0;
        }
    }
    p = sub_0207b178(r);
    p->h0 = sub_0207b13c(id);
    o->h22 = p->h0;
    if (p->wc == 0 && p->b18 == 0) {
        sub_0208031c(&p->w4, g_arm9_02126CC0, p->h0);
        sub_020c791c(p->w4, &p->wc);
        sub_0208031c(&p->w8, g_arm9_02126CD4, p->h0);
        sub_020c77e8(p->w8, (s32 *)&p->w10);
        m = sub_020c6d68(g_arm9_0218EA0C[0], 0x54, 4);
        if (m != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            v = sub_020807f4();
            if (v <= g_arm9_0218EA10[0]) {
                v = g_arm9_0218EA10[0];
            }
            g_arm9_0218EA10[0] = v;
        }
        p->w14 = m;
        sub_020c80cc(m, p->w10[1], p->wc);
    }
    p->b18 = p->b18 + 1;
    o->h22 = p->h0;
    o->w48 = p->wc;
    o->w50 = (s32)p->w10;
    o->w4c = p->w14;
    return 1;
}
