#include "types.h"

extern u8 *data_021F4FF4;
extern s32 func_arm9_0201DDD4(u8 *a, u8 *b, s32 c);

s32 func_arm9_020939E0(void) {
    u8 *base;
    u8 *sb;
    u8 i;
    u8 idx7;
    u8 n;
    u8 *t;
    base = data_021F4FF4;
    idx7 = base[0xd13];
    sb = base + 0x474 + idx7 * 0xc0;
    if (base[0xd0d] >= 6) {
        return 1;
    }
    n = base[0xd12];
    for (i = 0; i < n; i++) {
        if (i == idx7) {
            continue;
        }
        t = base + i * 4;
        if (t[0x445] >= 6) {
            continue;
        }
        if (func_arm9_0201DDD4(sb, base + 0x474 + i * 0xc0, *(u16 *)(base + i * 0xc0 + 0x47a)) == 0) {
            return 2;
        }
    }
    return 1;
}
