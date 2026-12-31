#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn020DB5D8)(void *, s32, s32);

typedef struct {
    u16 h0;
    u16 h2;
    u8 pad4[0x14];
    Fn020DB5D8 f18;
} G020DB5D8;

typedef struct {
    u8 pad0[2];
    u16 h2;
    u8 pad4[4];
    u16 h8;
    u16 ha;
} O020DB5D8;

extern G020DB5D8 g_arm9_021F81E0;
extern u8 g_arm9_0212F714[];
extern s32 sub_020db53c(u16);

void func_arm9_020DB5D8(O020DB5D8 *o)
{
    s32 r;
    u16 v;
    u16 k;
    if (o->h2 != 0) {
        sub_020da2f8(o->h2);
        sub_020da294(9);
        return;
    }
    if (g_arm9_021F81E0.f18 != 0) {
        g_arm9_021F81E0.f18(g_arm9_0212F714, o->h8, o->ha);
    }
    v = o->ha;
    k = o->h8;
    if (g_arm9_021F81E0.h2 > v) {
        g_arm9_021F81E0.h2 = v;
        g_arm9_021F81E0.h0 = 1 << (k - 1);
    } else if (g_arm9_021F81E0.h2 == v) {
        g_arm9_021F81E0.h0 |= 1 << (k - 1);
    }
    r = sub_020db53c(k + 1);
    if (r == 0x18) {
        sub_020da294(7);
        return;
    }
    if (r == 2) {
        return;
    }
    sub_020da294(9);
}
