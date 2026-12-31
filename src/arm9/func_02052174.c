#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_0204f324(s32);
extern u8 *sub_0204f2c8(s32);

void func_arm9_02052174(u8 *p, s32 idx)
{
    u8 *e;

    if (*(u32 *)p & 1) {
        e = sub_0204f324(idx);
    } else {
        e = sub_0204f2c8(idx);
    }
    *(s16 *)(p + 0xc) = idx;
    *(s16 *)(p + 6) = *(s16 *)(e + 0xa);
    *(s16 *)(p + 0xe) = *(s16 *)(e + 0xc);
    *(u16 *)(p + 0x10) = *(u16 *)(e + 0xe);
}
