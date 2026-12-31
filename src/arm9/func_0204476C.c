#include "types.h"

extern u8 *sub_0207c2f4(s32);
extern u8 *sub_0207c338(s32);
extern void func_arm9_0203EC50(void *);

void func_arm9_0204476C(u8 *p)
{
    u8 *r;
    if (*(u16 *)(p + 0x20) != 0xffff) {
        r = sub_0207c2f4(*(u16 *)(p + 0x20));
    } else if (*(u16 *)(p + 0x22) == 0xffff) {
        r = 0;
    } else {
        r = sub_0207c338(*(u16 *)(p + 0x22));
    }
    if (r != 0 && *(s16 *)(r + 0x34) != -1) {
        if (*(s16 *)(r + 0x34) > *(s16 *)(r + 0x36)) {
            *(s32 *)(p + 0x18) -= 2;
            func_arm9_0203EC50(p);
        }
    }
}
