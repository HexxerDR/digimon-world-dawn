#include "types.h"
#include "ov14_z.h"

void func_ov14_022A5AC0(void)
{
    u8 *p = (u8 *)sub_0208245c();
    s32 r5 = *(s32 *)(p + 0x40);
    u8 buf[4];
    if (r5 != 0) {
        if (r5 != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r5);
        *(s32 *)(p + 0x40) = 0;
    }
    if (*(s32 *)(p + 0x3c) >= 0) {
        sub_020cf6bc();
        *(s32 *)(p + 0x3c) = -1;
    }
    if (p[0x39] != 0xff) {
        sub_0204f99c();
        p[0x39] = 0xff;
    }
    if (p[0x3a] != 0xff) {
        sub_0204f99c();
        p[0x3a] = 0xff;
    }
    if (*(s8 *)(p + 0x38) >= 0) {
        sub_0204f384();
        *(s8 *)(p + 0x38) = -1;
    }
    sub_0204e864(&buf[1], &buf[0]);
    sub_0204a984(buf[0], 0, 0, 0x20, 0x18, 0);
    g_022A7548 = 0;
}
