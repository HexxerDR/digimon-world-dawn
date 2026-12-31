#include "types.h"
#include "ov14_p.h"

void func_ov14_022A68AC(void)
{
    u8 *p = (u8 *)sub_0208245c();
    s32 r;

    switch (*(s32 *)(p + 0x1c)) {
    case 0:
        sub_020d2ee8(8, 0, 0);
        func_0228A2D4(1, 0, 0);
        *(s32 *)(p + 0x20) = 0;
        func_0228A3CC(4, g_021391FC_P[*(s32 *)(p + 0x20)], &g_02135A50_P, &g_021393DC_P);
        sub_022a6b1c(7, 7);
        sub_022a6c08(1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        *(s32 *)(p + 0x1c) = 10;
        break;
    case 10:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_022a6c08(2);
        *(s32 *)(p + 0x1c) = 20;
        break;
    case 20:
        r = sub_022a6c70();
        if (r >= 0 && sub_020cccd4(5) == 0) {
            if (r != *(s32 *)(p + 0x20)) {
                func_0228A3CC(4, g_021391FC_P[r], &g_02135A50_P, &g_021393DC_P);
            }
            *(s32 *)(p + 0x20) = r;
        }
        r = sub_022a6bf0();
        if (r != 0) {
            if (r == 1) {
                g_022A74C8 = 1;
            } else if (r == 2) {
                g_022A74C8 = 0;
            } else {
                g_022A74C8 = 1;
            }
            sub_022a6c08(1);
            sub_020cca80(1, 0, 4);
            sub_020cca80(0, 0, 4);
            *(s32 *)(p + 0x1c) = 30;
        }
        break;
    case 30:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_022a6bb4();
        func_0228A3A0(1, 0);
        sub_020d2f58();
        *(s32 *)(p + 0x1c) = 40;
        break;
    case 40:
        if (sub_020d2f78() != 0) {
            if (func_0228A384() == 0) {
                return;
            }
            if (sub_022a6bd4() != 0) {
                sub_0208245c();
                sub_020823d8();
            }
        }
        break;
    }
}
