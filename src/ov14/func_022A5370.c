#include "types.h"
#include "ov14_z.h"
#include "ov14_p.h"

extern s32 g_022A73C4;

void func_ov14_022A5370(void)
{
    u8 *p = (u8 *)sub_0208245c();
    s32 s;
    s32 r;
    switch (*(s32 *)(p + 0x1c)) {
    case 0:
        sub_020d2ee8(8, 0, 0);
        func_02290058(0, 7, 0, 0);
        sub_022a560c(7, 0);
        sub_022a56ec(1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0xa;
        break;
    case 0xa:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_022a56ec(2);
        s = sub_022a57a4();
        func_02290138(s);
        *(s32 *)(p + 0x20) = s;
        *(s32 *)(p + 0x1c) = 0x14;
        break;
    case 0x14:
        s = sub_022a57a4();
        if (sub_020cccd4(7) == 0) {
            if (*(s32 *)(p + 0x20) != s) {
                func_02290138(s);
            }
            *(s32 *)(p + 0x20) = s;
        }
        r = sub_022a56dc();
        if (r == 0) {
            return;
        }
        if (r == 1) {
            g_022A73C4 = 1;
        } else if (r == 2) {
            g_022A73C4 = 0;
        }
        sub_022a56ec(1);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0x1e;
        break;
    case 0x1e:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_022900EC();
        sub_022a56a0();
        sub_020d2f58();
        *(s32 *)(p + 0x1c) = 0x28;
        break;
    case 0x28:
        if (func_0229010C() == 0) {
            return;
        }
        if (sub_022a56c0() == 0) {
            return;
        }
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_0208245c();
        sub_020823d8();
        break;
    }
}
