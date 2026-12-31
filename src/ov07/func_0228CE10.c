#include "types.h"
#include "ov07_i.h"

void func_0203D174(s32);

void func_ov07_0228CE10(u8 *p)
{
    u8 *q;
    q = *(u8 **)(p + 0x1c);
    if (*(s32 *)(q + 0x124) == -1) {
        return;
    }
    func_0203D174(*(s32 *)(q + 0x124));
    q = *(u8 **)(p + 0x1c);
    *(s32 *)(q + 0x124) = -1;
}
