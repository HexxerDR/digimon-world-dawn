#include "types.h"

typedef struct {
    u32 x;
    u32 mul;
    u32 add;
} Ov03Rand;

extern s32 data_02251528[];
extern Ov03Rand data_02251540;
extern s32 func_0200E6A0(void *p);
extern void func_ov03_02228004(u8 *dst, s32 val, s32 extra);

// Thumb; linear congruential generator. Seeds from a 12-byte clock read on first use; returns a 16-bit value.
u16 func_ov03_02227E34(void)
{
    s32 buf[4];

    if (data_02251528[0] == 0) {
        u32 seed = 0;

        func_ov03_02228004((u8 *)buf, 0, 0xc);
        if (func_0200E6A0(buf) == 0) {
            seed += buf[0] << 10;
            seed += buf[1] << 3;
            seed += buf[2];
        }
        data_02251540.x = seed;
        data_02251540.mul = 0x5d588b65;
        data_02251540.add = 0x269ec3;
        data_02251528[0] = 1;
    }
    data_02251540.x = data_02251540.add + data_02251540.mul * data_02251540.x;
    return (u16)(((data_02251540.x >> 16) * 0x7fff) >> 16);
}
