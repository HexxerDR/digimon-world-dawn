#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227BF4[];
extern u8 DAT_0218EA0C[];

void sub_020807cc(void);
void sub_020c6d28(u32, u32);
void sub_0207d850(s32);

void func_ov01_021FF020(void)
{
    u32 v;
    *(u32 *)(DAT_02227BF4 + 0x1C) = 0xFFFFFFFF;
    *(u32 *)(DAT_02227BF4 + 0x18) = 0;
    v = *(u32 *)(DAT_02227BF4 + 0x10);
    if (v != 0) {
        if (v != 0) {
            sub_020807cc();
        }
        sub_020c6d28(*(u32 *)DAT_0218EA0C, v);
        *(u32 *)(DAT_02227BF4 + 0x10) = 0;
    }
    sub_0207d850(8);
}
