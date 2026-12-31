#include "types.h"
#include "nitro_hwreg.h"
typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    u8 pad28[4];
    s32 w2c;
} O020D14D8;
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202eb88(s32);
extern void sub_0204edbc(s32, s32, s8);
extern s32 sub_0204ef08(s32, s32, s32);
void func_arm9_020D14D8(O020D14D8 *o)
{
    o->w1c = 0;
    o->w20 = 0;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(4);
    sub_0202eb88(5);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(2, -1, 0xf);
    o->w24 = 0;
    o->w2c = 0;
}
