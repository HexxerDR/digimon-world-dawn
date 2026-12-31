#include "types.h"
#include "arm9_j.h"

extern u8 *sub_0203e7b4(u8);
extern s32 sub_02049800(u8 *);

void func_arm9_02043DA8(u8 *p)
{
    s32 idx;
    s32 v;
    u8 *t;
    idx = sub_02049800(p);
    v = sub_02049800(p);
    t = sub_0203e7b4(p[4]);
    if (t != 0) {
        ((u16 *)(t + 0x5c))[idx] = v;
    }
}
