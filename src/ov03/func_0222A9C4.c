#include "types.h"

extern void func_02007444(s32 a, void *b, s32 n);
extern void func_020075BC(void *a, void *b, s32 c);

// Thumb; clears a 0x20-byte block of the output record, then copies a length-prefixed field from the input.
void func_ov03_0222A9C4(u8 *p, u8 *out)
{
    volatile u16 z;


    z = 0;
    func_02007444(z, out + 0xc, 0x20);
    *(u16 *)(out + 0xa) = *(u32 *)p;
    func_020075BC(p + 4, out + 0xc, *(u16 *)(out + 0xa));
}
