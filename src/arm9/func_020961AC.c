#include "types.h"

s32 sub_02093bb0(s32);
s32 sub_0209b004(void);
s32 sub_02093ac4(s32);
s32 sub_0209afec(void);
void sub_0209b0c8(void);

s32 func_arm9_020961AC(u8 *p)
{
    u8 *q;
    u8 *z;
    s32 r5;
    s32 t;

    q = (u8 *)sub_02093bb0(1);
    r5 = sub_0209b004();
    if (r5 != 0)
    {
        t = sub_02093ac4(p[0xd0d]);
        if (q[0x15] == t)
        {
            *(s32 *)(q + 0x10) = sub_0209afec();
        }
        sub_0209b0c8();
        if (r5 == 0xb)
        {
            return 0xf;
        }
        z = p + (p[0xd13] << 2);
        z[0x444] = 1;
        return 0xb;
    }
    return 0xe;
}
