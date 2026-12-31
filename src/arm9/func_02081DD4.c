#include "types.h"

extern s32 g_arm9_0218EA0C[];

void sub_0200ae30(u8 *);
s32 sub_0200aae0(u8 *, s32);
s16 *sub_0204a05c(u32);
s32 sub_0200a95c(u8 *, s32, s32);
void sub_020807cc(void);
void sub_020c6d28(s32, void *);
void sub_0200aa98(u8 *);

s32 func_arm9_02081DD4(s32 a)
{
    u32 buf[18];
    s16 *r4;
    s32 len;

    r4 = 0;
    sub_0200ae30((u8 *)buf);
    if (sub_0200aae0((u8 *)buf, a) != 0) {
        len = buf[10] - buf[9];
        r4 = sub_0204a05c(len);
        if (sub_0200a95c((u8 *)buf, (s32)r4, len) != len) {
            if (r4 != 0) {
                sub_020807cc();
            }
            sub_020c6d28(g_arm9_0218EA0C[0], r4);
            r4 = 0;
        }
        sub_0200aa98((u8 *)buf);
    }
    return (s32)r4;
}
