#include "types.h"
#include "arm9_j.h"

void func_arm9_020425D0(u8 *p)
{
    s32 idx;
    u8 *q;
    idx = func_arm9_02049800(p);
    q = p + idx;
    if (q[5] == 0xff) {
        return;
    }
    *(s32 *)(p + 0x18) -= 4;
    func_arm9_0203EC50(p);
}
