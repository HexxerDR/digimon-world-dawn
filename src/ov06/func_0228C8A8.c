#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x20]; s32 f20; u32 f24; u8 pad28[8]; u8 f30; u8 f31; u8 pad32[2]; s16 f34; s16 f36; s16 f38; s16 f3a; s16 f3c; s16 f3e; s32 f40; } S0228C8A8;
extern s32 g_02298ae8;
extern S0228C8A8 *sub_02082478(s32);
extern s32 sub_020cc8e4(s32);
extern void sub_0228cb8c(void);
extern s32 sub_020d0f38(s32, u16, s32, s32, u16, s32);
extern void sub_020d10c4(s32, s32, s32);

s32 func_ov06_0228C8A8(s32 id, s32 x, s32 y)
{
    S0228C8A8 *o;
    s32 dx;
    s32 dy;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (sub_020cc8e4(o->f24 & 1) == 0) {
        return 0;
    }
    if (o->f30 == 2) {
        sub_0228cb8c();
    }
    if (x < 0 && y < 0) {
        o->f34 = o->f3c + 0x80;
        o->f36 = o->f3e + 0x60;
    } else {
        o->f34 = x;
        o->f36 = y;
    }
    dx = (s16)(o->f34 - o->f3c);
    dy = (s16)(o->f36 - o->f3e);
    if (o->f40 == -1) {
        o->f40 = sub_020d0f38((o->f24 & 1) == 0, id < 0 ? 0xea : id, dx, dy, o->f20, 0);
        sub_020d10c4((o->f24 & 1) == 0, o->f40, 0);
    }
    o->f30 = 1;
    o->f38 = o->f34;
    o->f3a = o->f36;
    o->f31 = 1;
    return 1;
}
