#include "types.h"

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

void sub_0200ae30(u8 *);
s32 sub_0200aae0(u8 *, s32);
s32 sub_020c6d68(s32, u32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
s32 sub_0200a95c(u8 *, s32, s32);
void sub_020807cc(void);
void sub_020c6d28(s32, void *);
void sub_0200aa98(u8 *);

s32 func_arm9_02081D00(s32 o)
{
    u8 buf[0x48];
    s32 obj;
    s32 d;
    s32 ret;
    u32 v;

    obj = 0;
    sub_0200ae30(buf);
    if (sub_0200aae0(buf, o) != 0) {
    d =*(s32 *)(buf + 0x28) - *(s32 *)(buf + 0x24);
    obj = sub_020c6d68(g_arm9_0218EA0C[0], d, 4);
    if (obj != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_arm9_0218EA10[0]) {
            v = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = v;
    }
    ret = sub_0200a95c(buf, obj, d);
    if (d != ret) {
        if (obj != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)obj);
        obj = 0;
    }
    sub_0200aa98(buf);
    }
    return obj;
}
