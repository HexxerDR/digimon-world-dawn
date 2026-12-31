#include "types.h"
#include "ov14_z.h"
#include "ov14_p.h"

extern s32 g_022A73C0;

void func_ov14_022A4F78(void)
{
    u8 *p = (u8 *)sub_0208245c();
    P_S5 s;
    s32 *q;
    s32 r;
    switch (*(s32 *)(p + 0x1c)) {
    case 0:
        sub_020d2ee8(8, 0, 0);
        func_022861D4(0, 7, 0, 0, *(s32 *)(p + 0x20));
        s.w0 = 0x7f;
        s.w4 = 0;
        s.h8 = 0;
        s.hA = 0;
        s.hC = 0;
        s.hE = 0;
        s.w10 = 0;
        sub_020e8fec(s, 7, 0, 0x20);
        sub_020e9330(1);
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
        sub_020e9330(2);
        *(s32 *)(p + 0x1c) = 0x14;
        break;
    case 0x14:
        q = sub_020e9400();
        if (q == 0) {
            sub_02286834(0);
            *(s32 *)(p + 0x24) = 0;
        } else {
            sub_02286834(*q);
            *(s32 *)(p + 0x24) = *q;
        }
        sub_022a51fc(p);
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        if (r == 1) {
            g_022A73C0 = 1;
        } else if (r == 2) {
            g_022A73C0 = 0;
        }
        sub_020e9330(1);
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
        func_022867B8();
        sub_020e92e4();
        sub_020d2f58();
        *(s32 *)(p + 0x1c) = 0x28;
        break;
    case 0x28:
        if (sub_020e9304() == 0) {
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


