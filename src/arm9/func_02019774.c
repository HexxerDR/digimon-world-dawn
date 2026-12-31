#include "types.h"

void sub_020075bc(u8 *, void *, s32);
void sub_02005cc8(s32, s32);

s32 func_arm9_02019774(u8 *p)
{
    volatile u16 buf[4];

    if (p == 0) {
        return 0;
    }
    if (*(u16 *)(p + 0x3c) == 0) {
        return 0;
    }
    sub_020075bc(p + 0x50, (void *)buf, 8);
    sub_02005cc8((s32)buf, 8);
    if (*(s32 *)(p + 0x44) == 0) {
        if (buf[0] == 0x2348 || buf[0] == 0xbd8a) {
            if (buf[3] == 4) {
                return 1;
            }
        }
    }
    return 0;
}
