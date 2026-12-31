#include "types.h"
#include "ov14_z.h"

void func_ov14_022A4EE8(void)
{
    u8 *p = (u8 *)sub_0208245c();
    if (p[0x2c] != 0xff) {
        sub_0204f99c();
        p[0x2c] = 0xff;
    }
    if (*(s32 *)(p + 0x28) >= 0) {
        sub_0207ac54();
        *(s32 *)(p + 0x28) = -1;
    }
    sub_0204f25c(5);
    sub_0204f25c(4);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f208(5);
    sub_0204f208(4);
    sub_0204f208(1);
    sub_0204f208(2);
    g_022A7540 = 0;
}
