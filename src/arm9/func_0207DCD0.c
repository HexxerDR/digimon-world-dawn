#include "types.h"
#include "arm9_cb.h"

extern void sub_0200ae30(u8 *);
extern s32 sub_0200aae0(u8 *, s32);
extern void sub_0200a95c(u8 *, s32, s32);
extern void sub_0200aa98(u8 *);

s32 func_arm9_0207DCD0(s32 a, s32 b)
{
    u8 buf[0x48];
    s32 n;
    sub_0200ae30(buf);
    n = 0;
    if (sub_0200aae0(buf, a) != 0) {
        n = *(s32 *)(buf + 0x28) - *(s32 *)(buf + 0x24);
        sub_0200a95c(buf, b, n);
        sub_0200aa98(buf);
    }
    return n;
}
