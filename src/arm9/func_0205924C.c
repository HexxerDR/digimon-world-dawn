#include "types.h"
#include "arm9_j.h"

u8 *sub_0205911c(u32 a);

void func_arm9_0205924C(u8 *p) {
    u8 *q = sub_0205911c(*(u32 *)(p + 0xC));
    q[0x28] = (u8)*(u16 *)(p + 0x10);
    q[0x29] = (u8)*(u16 *)(p + 0x12);
}
