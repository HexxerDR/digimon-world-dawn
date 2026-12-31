#include "types.h"
#include "ov14_z.h"

void func_ov14_022A6E0C(void)
{
    u8 *p = (u8 *)sub_0208245c();
    if (*(s32 *)(p + 0x34) >= 0) {
        sub_020cf6bc();
        *(s32 *)(p + 0x34) = -1;
    }
    if (p[0x32] != 0xff) {
        sub_0204f99c();
        p[0x32] = 0xff;
    }
    if (p[0x31] != 0xff) {
        sub_0204f99c();
        p[0x31] = 0xff;
    }
    if (*(s8 *)(p + 0x30) >= 0) {
        sub_0204f384();
        *(s8 *)(p + 0x30) = -1;
    }
    sub_0204f25c(2);
    sub_0204f25c(6);
    g_022A7550 = 0;
}
