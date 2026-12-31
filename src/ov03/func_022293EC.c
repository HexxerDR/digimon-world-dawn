#include "types.h"

extern void func_ov03_02228010(void *a, void *b, s32 c);
extern u16 func_ov03_02227E34(void);
extern u16 func_ov03_02227F14(u16 x);

// Thumb; copies blocks of 6 bytes, then fixes the halfword at +6 of each 8-byte record.
void func_ov03_022293EC(s32 n, u8 *dst, void *src)
{
    s32 i;
    for (i = 0; i < n; i++) {
        func_ov03_02228010(dst, src, 6);
        *(u16 *)(dst + 6) = func_ov03_02227E34();
        *(u16 *)(dst + 6) = func_ov03_02227F14(*(u16 *)(dst + 6));
        dst += 8;
    }
}
