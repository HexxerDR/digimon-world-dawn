#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

typedef unsigned long long u64;

extern void sub_0204b62c_r(s32, s16, s16);
extern void sub_0204b64c_r(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0204edbc(s32, s32, s8);
extern void sub_0202eb88(s32);
extern u8 g_arm9_021357E8[];
extern u64 sub_020dc9f8_r(u8 *);

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u64 d20;
} O020D57C8;

void func_arm9_020D57C8(O020D57C8 *o)
{
    s32 i;
    s16 a;
    s16 b;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(11);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    i = 0;
    a = 0;
    b = 0;
    for (; i < 4; i++) {
        sub_0204b62c_r(i, a, a);
        sub_0204b64c_r(i, b, b);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204edbc(2, -1, 0xf);
    o->d20 = sub_020dc9f8_r(g_arm9_021357E8);
    o->w1c = 0;
}

