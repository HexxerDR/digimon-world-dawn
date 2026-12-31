#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[2];
    u16 h2;
    u8 pad4[4];
    u16 h8;
    u8 padA[6];
    u16 h10;
} P020DA4A8;

typedef struct {
    u8 pad0[6];
    u16 h6;
    u8 pad8[0x10];
    void (*cb18)();
    u8 pad1c[0x18];
    s32 (*cb34)(void *);
} G020DA4A8;

extern void sub_020da2f8();
extern void sub_020da294(s32);
extern s32 sub_020114e4(s32, u16);
extern s32 sub_020da630(void);
extern G020DA4A8 g_021F81E0;
extern u8 g_arm9_0212F3E0[];
extern u8 g_arm9_0212F410[];
extern u8 g_arm9_0212F440[];
extern u8 g_arm9_0212F47C[];

void func_arm9_020DA4A8(P020DA4A8 *p)
{
    u16 m;
    u16 k;

    m = 1 << p->h10;
    if (p->h2 != 0) {
        sub_020da2f8();
        sub_020da294(9);
        return;
    }
    k = p->h8;
    switch (k) {
    case 7:
        if (g_021F81E0.cb18 != 0) {
            g_021F81E0.cb18(g_arm9_0212F3E0, p->h10);
        }
        if (g_021F81E0.cb34 != 0 && g_021F81E0.cb34(p) == 0) {
            if (sub_020114e4(0, p->h10) == 2) {
                return;
            }
            sub_020da2f8();
            sub_020da294(9);
            return;
        }
        g_021F81E0.h6 = g_021F81E0.h6 | m;
        return;
    case 9:
        if (g_021F81E0.cb18 != 0) {
            g_021F81E0.cb18(g_arm9_0212F410, p->h10);
        }
        g_021F81E0.h6 = g_021F81E0.h6 & ~m;
        return;
    case 0x1a:
        if (g_021F81E0.cb18 == 0) {
            return;
        }
        g_021F81E0.cb18(g_arm9_0212F440, p->h10);
        return;
    case 0:
        if (sub_020da630() != 0) {
            return;
        }
        sub_020da294(9);
        return;
    case 2:
        return;
    default:
        if (g_021F81E0.cb18 == 0) {
            return;
        }
        g_021F81E0.cb18(g_arm9_0212F47C, k);
        return;
    }
}
