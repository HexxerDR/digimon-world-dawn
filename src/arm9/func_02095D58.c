#include "types.h"

s32 sub_02093bb0(s32);

s32 func_arm9_02095D58(s32 a) {
    u8 *q = (u8 *)sub_02093bb0(0x10) + 0xd00;
    u16 h = *(u16 *)(q + 0x16);
    u8 i;
    u8 n;
    if (h == 0) {
        return -1;
    }
    n = i = 0;
    for (; i < 0xd; i++) {
        if (h & (1 << i)) {
            if (n == a) {
                return (s8)i;
            }
            n = n + 1;
        }
    }
    return -1;
}
