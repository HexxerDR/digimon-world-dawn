#include "types.h"

/* Thumb. Copies the 0xE8-byte table at 0x022526A8 to dst (passed through in r0) and returns 1. */
extern u8 data_022526A8[];
extern void func_0201A0E8(void *dst, void *src, u32 size);

s32 func_ov03_0222B2D8(void *dst) {
    func_0201A0E8(dst, data_022526A8, 0xE8);
    return 1;
}
