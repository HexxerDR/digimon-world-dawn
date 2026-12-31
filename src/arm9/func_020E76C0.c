#include "types.h"
typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
} O020E76C0;
extern s32 sub_020cdd2c(void);
extern void sub_020d3a8c(s32, s32, s32);
extern void sub_020d3aa4(s32);
extern void sub_020e7518(void *);
extern void func_arm9_0204BECC_r(s32);
extern u16 g_arm9_0212FCF8[];
void func_arm9_020E76C0(O020E76C0 *o)
{
    s32 r;
    o->w20 = 0;
    r = (sub_020cdd2c() != 0);
    o->w1c = r;
    if (r == 1) g_arm9_0212FCF8[8] = 0x53; else g_arm9_0212FCF8[8] = 0x52;
    sub_020d3a8c(1, 3, 0xb);
    sub_020d3aa4(0);
    sub_020e7518(o);
    func_arm9_0204BECC_r(0x1c);
}
