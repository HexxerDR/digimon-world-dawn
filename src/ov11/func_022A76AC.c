#include "types.h"
#include "ov11_y.h"

s32 sub_0207e360(u16 *);

void func_ov11_022A76AC(u8 *obj)
{
    u16 a[7];
    s32 r;

    a[0] = 4;
    a[1] = 0x92;
    a[2] = 100;
    a[3] = 0x21;
    a[4] = 0x30;
    a[5] = 4;
    a[6] = *(s16 *)(*(u8 **)(obj + 0x2c) + 0xc);
    r = sub_0207e360(a);
    *(s32 *)(obj + 0x40) = r;
}
