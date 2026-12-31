#include "types.h"
#include "arm9_j.h"

extern s32 sub_02049800(u8 *);
extern s32 sub_0206550c(u16);

void func_arm9_02040E4C(u8 *p)
{
    s32 r;
    u16 v;
    v = sub_02049800(p);
    r = sub_0206550c(v);
    if (r != 0) {
        return;
    }
    *(s32 *)(p + 0x18) -= 4;
    func_arm9_0203EC50((s32)p);
}
