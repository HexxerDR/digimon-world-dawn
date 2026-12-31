#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[8]; s32 f8; s32 fc; } E0228CFE8;
typedef struct { u8 pad0[0x48]; s32 f48; } T0228CFE8;
typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[4]; u32 f24; u8 pad28[4]; s16 f2c; s16 f2e; u8 pad30[4]; s16 f34; s16 f36; s16 f38; s16 f3a; s16 f3c; s16 f3e; u8 pad40[0x40]; T0228CFE8 *f80; } S0228CFE8;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } R0228CFE8;
typedef struct { s16 x; s16 y; } P0228CFE8;
extern s32 g_02298ae8;
extern S0228CFE8 *sub_02082478(s32);
extern void sub_020cd09c(s32, P0228CFE8 *);
extern R0228CFE8 *sub_020d1180(s32, s32);
extern void sub_020d131c(s32, s16, s16, s32);

void *func_ov06_0228CFE8(s32 n)
{
    R0228CFE8 *r;
    P0228CFE8 pt;
    s32 x;
    s32 y;
    void *ret;
    S0228CFE8 *o;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (n < 0 || n >= o->f80->f48) {
        sub_020cd09c(o->f1c, &pt);
        x = pt.x;
        y = pt.y;
        ret = 0;
    } else {
        r = sub_020d1180((o->f24 & 1) == 0, *(s32 *)((u8 *)o->f80 + n * 8 + 8));
        x = r->f2;
        y = r->f6;
        ret = (u8 *)o->f80 + 8 + n * 8;
    }
    o->f34 = x;
    o->f36 = y;
    o->f38 = o->f34;
    o->f3a = o->f36;
    o->f3c = o->f34 - 0x80;
    o->f3e = o->f36 - 0x60;
    if (o->f3c > o->f2c) {
        o->f3c = o->f2c;
    } else if (o->f3c < 0) {
        o->f3c = 0;
    }
    if (o->f3e > o->f2e) {
        o->f3e = o->f2e;
    } else if (o->f3e < 0) {
        o->f3e = 0;
    }
    sub_020d131c((o->f24 & 1) == 0, o->f3c, o->f3e, -1);
    return ret;
}
