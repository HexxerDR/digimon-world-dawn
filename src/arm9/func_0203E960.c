#include "types.h"
#include "arm9_j.h"

extern u8 data_0214B208[];

void func_arm9_0203E960(s32 a, s32 b)
{
    u8 *e;
    u32 v;
    e = data_0214B208 + a * 0x88;
    v = *(u16 *)e;
    if (v == 0) {
        return;
    }
    if (b == 0) {
        v = v & ~4;
    } else {
        v = v | 4;
    }
    *(u16 *)e = v;
    *(u16 *)(e + 0x1e) = b;
}
