#include "types.h"
#include "arm9_ca.h"

extern void sub_0203e7d4(u8);

void func_arm9_0203F308(u8 *p)
{
    if (*(s16 *)(p + 0x24) != -1) {
        *(s32 *)(p + 0x18) = *(s32 *)(p + 0x18) - 2;
    } else {
        s32 i = func_arm9_02049800((s32)p);
        u8 *q = p + 5;
        if (q[i] != 0xff) {
            sub_0203e7d4(q[i]);
            q[i] = 0xff;
        }
    }
    func_arm9_0203EC50(p);
}
