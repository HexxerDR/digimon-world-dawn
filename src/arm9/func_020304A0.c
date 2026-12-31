#include "types.h"
#include "arm9_ca.h"
extern u8 *sub_0203d720(s16);
void func_arm9_020304A0(u8 *o)
{
    u32 k;
    u8 *a;
    u8 *b;
    b = sub_0203d720(*(s32 *)(o + 4));
    a = o + 8;
    k = 9;
    do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k);
    *(s16 *)(o + 0x18) = -1;
}
