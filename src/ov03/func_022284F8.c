#include "types.h"

extern u8 data_02251538[];
extern u8 data_0225154C[];

s32 func_02228004(void *p, s32 v, s32 n);
s32 func_02227F14(u16 v);
s32 func_02227F2C(s32 w);
s32 func_02227F84(void *d, void *a, void *b, s32 z, void *buf, s32 n);

s32 func_ov03_022284F8(void *a, void *b, s32 c, void *d)
{
    u8 buf[8];

    func_02228004(buf, 0, 8);
    buf[1] = 2;
    *(u16 *)(buf + 2) = (u16)func_02227F14(0x5790);
    *(s32 *)(buf + 4) = func_02227F2C(*(s32 *)(data_0225154C + 0x10));
    if (c == 0xff || (s8)data_0225154C[0x18] == 0) {
        *(s32 *)(buf + 4) = -1;
    }
    return func_02227F84(d, a, b, 0, buf, 8);
}
