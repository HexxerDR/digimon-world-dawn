#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[9]; u8 f31; u8 pad32[2]; s32 f34; u8 pad38[4]; s32 f3c; } Obj02295E64;
typedef struct { u16 a; u16 b; } H2;
extern H2 g_02297ed0;
extern void sub_020cfd94(s32, s32);
extern void sub_0207f064(s32, s32, void *, s32, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);

void func_ov06_02295E64(Obj02295E64 *o)
{
    H2 t;
    s32 i;
    t = g_02297ed0;
    sub_020cfd94(o->f34, 9);
    sub_0207f064(0x12, 0xc, &t, 2, 0x3c, 0x81, 9);
    for (i = 0; i < o->f24; i++) {
        if (i != o->f3c) {
            sub_020cfe24(o->f34, i, 0x114, 3);
        }
    }
    sub_0204fc2c(o->f31, 0, -0x28, 0, 1);
}
