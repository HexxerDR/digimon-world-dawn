#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_02181C38[];
extern void sub_02032220_r(s32, s32);
extern s32 *sub_02032B4C(s32);
extern void sub_02068ecc(s32, s32);
extern void sub_02068f00(s32, s32, s32, s32, s32, s32);
extern void sub_0206a030(s32, s32);

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u8 pad20[0x10];
    s32 w30;
} O02078D18;

void func_arm9_02078D18(O02078D18 *o)
{
    s32 *p;

    sub_02032220_r(o->w1c + 0x18, o->w30);
    p = sub_02032B4C(sub_02030c64(o->w30));
    g_arm9_02181C38[3] = p[0];
    sub_020075bc((u8 *)(o->w1c + 0x18), p, 0x164);
    p[0] = g_arm9_02181C38[3];
    sub_020330b8(o->w30);
    sub_02068ecc(0, o->w1c + 0x18);
    sub_02068f00(0, 0, 0, 0, 0, 0);
    sub_0206a030(0, o->w1c + 0x18);
}

